/*
 * ECU 2.0 timer test for the ECU 2.1 pin plan.
 *
 * Runs on an assembled ECU 2.0 board (STM32F407VGT6, 8 MHz HSE) and checks
 * that the timer resources planned for ECU 2.1 work together:
 *
 *   - 8 PWM channels at 20 kHz on pins that are NOT connected on ECU 2.0:
 *       TIM8 CH1..CH3  PC6 PC7 PC8   (AF3)
 *       TIM2 CH1       PA15          (AF1)
 *       TIM9 CH1..CH2  PE5 PE6       (AF3)
 *       TIM2 CH3..CH4  PA2 PA3       (AF1)
 *     Each channel gets its own duty (10 %, 20 %, ... 80 %). The firmware reads
 *     the pins back through GPIO IDR (valid in alternate-function mode) and
 *     reports frequency and duty, so no probe is needed for a first check.
 *   - 4 encoders at the same time: TIM1 (PE9/PE11), TIM5 (PA0/PA1, encoder 2
 *     moved from TIM2), TIM3 (PA6/PA7), TIM4 (PD12/PD13).
 *   - Ultrasonic ECHO by timer input capture: TIM10_CH1 (PB8), TIM11_CH1 (PB9);
 *     TRIG stays a GPIO pulse on PC2/PC3.
 *
 * Output: text report once a second on USART2 (J5) and USART3 (J6),
 * 115200 8N1, TX only. Status LEDs D1, D4, D5, D6 (PB12..PB15, active low):
 *   D1 heartbeat, D4 all PWM checks pass, D5 a PWM check failed,
 *   D6 toggles when an encoder count changed.
 *   Fast blinking of all four LEDs: the 8 MHz crystal did not start.
 *
 * Bare CMSIS register code, no HAL, no RTOS, no interrupts. The PCA9685
 * chips, SERVO_PWR and all other board signals are left untouched.
 */
#include <stdint.h>
#include "stm32f4xx.h"

#define SYSCLK_HZ    168000000u
#define APB1_HZ       42000000u
#define APB1_TIM_HZ   84000000u
#define APB2_TIM_HZ  168000000u
#define PWM_HZ           20000u
#define BAUD            115200u

#define PWM_WINDOW_MS       20u   /* pin readback window per report */
#define PWM_FREQ_TOL_HZ    400u   /* +-2 % */
#define PWM_DUTY_TOL_TENTHS 15u   /* +-1.5 percentage points */

/* ------------------------------------------------------------------ */
/* Timing: DWT cycle counter                                           */
/* ------------------------------------------------------------------ */

static void dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static inline uint32_t cycles(void) { return DWT->CYCCNT; }

static void delay_us(uint32_t us)
{
    const uint32_t start = cycles();
    const uint32_t n = us * (SYSCLK_HZ / 1000000u);
    while ((uint32_t)(cycles() - start) < n) {
    }
}

/* ------------------------------------------------------------------ */
/* GPIO helpers                                                        */
/* ------------------------------------------------------------------ */

enum { MODE_IN = 0, MODE_OUT = 1, MODE_AF = 2, MODE_AN = 3 };
enum { PULL_NONE = 0, PULL_UP = 1, PULL_DOWN = 2 };

static void gpio_mode(GPIO_TypeDef *g, uint32_t pin, uint32_t mode)
{
    g->MODER = (g->MODER & ~(3u << (pin * 2u))) | (mode << (pin * 2u));
}

static void gpio_pull(GPIO_TypeDef *g, uint32_t pin, uint32_t pull)
{
    g->PUPDR = (g->PUPDR & ~(3u << (pin * 2u))) | (pull << (pin * 2u));
}

static void gpio_speed(GPIO_TypeDef *g, uint32_t pin, uint32_t speed)
{
    g->OSPEEDR = (g->OSPEEDR & ~(3u << (pin * 2u))) | (speed << (pin * 2u));
}

/* Select the alternate function first, then switch the pin to AF mode. */
static void gpio_af(GPIO_TypeDef *g, uint32_t pin, uint32_t af)
{
    const uint32_t shift = (pin & 7u) * 4u;
    g->AFR[pin >> 3] = (g->AFR[pin >> 3] & ~(0xFu << shift)) | (af << shift);
    gpio_mode(g, pin, MODE_AF);
}

/* ------------------------------------------------------------------ */
/* Status LEDs PB12..PB15: cathode to MCU, anode to +5 V via 360 Ohm.  */
/* Open-drain: low = on, Hi-Z = off (never drive 3.3 V against 5 V).   */
/* ------------------------------------------------------------------ */

static void leds_init(void)
{
    for (uint32_t pin = 12; pin <= 15; pin++) {
        GPIOB->BSRR = 1u << pin;          /* Hi-Z = off */
        GPIOB->OTYPER |= 1u << pin;       /* open drain */
        gpio_mode(GPIOB, pin, MODE_OUT);
    }
}

static void led(uint32_t n, int on)       /* n = 1..4 -> D1, D4, D5, D6 */
{
    const uint32_t pin = 11u + n;
    GPIOB->BSRR = on ? (1u << (pin + 16u)) : (1u << pin);
}

static void led_toggle(uint32_t n)
{
    const uint32_t pin = 11u + n;
    led(n, (GPIOB->ODR & (1u << pin)) != 0u);
}

/* ------------------------------------------------------------------ */
/* Clock: HSE 8 MHz -> PLL -> 168 MHz, APB1 42 MHz, APB2 84 MHz        */
/* (same settings as ecu_sw branch 56)                                 */
/* ------------------------------------------------------------------ */

static int clock_init(void)
{
    RCC->CR |= RCC_CR_HSEON;
    for (uint32_t t = 0; (RCC->CR & RCC_CR_HSERDY) == 0u; t++) {
        if (t > 2000000u) {
            return 0;
        }
    }

    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR |= PWR_CR_VOS;                /* voltage scale 1 */

    FLASH->ACR = FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN |
                 FLASH_ACR_ICEN | FLASH_ACR_DCEN;

    RCC->PLLCFGR = (4u << RCC_PLLCFGR_PLLM_Pos) |
                   (168u << RCC_PLLCFGR_PLLN_Pos) |
                   (0u << RCC_PLLCFGR_PLLP_Pos) |   /* PLLP = 2 */
                   RCC_PLLCFGR_PLLSRC_HSE |
                   (7u << RCC_PLLCFGR_PLLQ_Pos);    /* 48 MHz for USB */
    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0u) {
    }

    RCC->CFGR = RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
    }

    SystemCoreClockUpdate();
    return 1;
}

/* ------------------------------------------------------------------ */
/* UART output on USART2 (PD5, J5) and USART3 (PC10, J6)               */
/* ------------------------------------------------------------------ */

static void uart_init(void)
{
    gpio_af(GPIOD, 5, 7);                 /* USART2_TX */
    gpio_af(GPIOC, 10, 7);                /* USART3_TX */
    USART2->BRR = (APB1_HZ + BAUD / 2u) / BAUD;
    USART3->BRR = (APB1_HZ + BAUD / 2u) / BAUD;
    USART2->CR1 = USART_CR1_TE | USART_CR1_UE;
    USART3->CR1 = USART_CR1_TE | USART_CR1_UE;
}

static void out_c(char c)
{
    while ((USART2->SR & USART_SR_TXE) == 0u) {
    }
    USART2->DR = (uint8_t)c;
    while ((USART3->SR & USART_SR_TXE) == 0u) {
    }
    USART3->DR = (uint8_t)c;
}

static void out_s(const char *s)
{
    while (*s != '\0') {
        if (*s == '\n') {
            out_c('\r');
        }
        out_c(*s++);
    }
}

/* Unsigned number, right-aligned in `width` characters. */
static void out_u(uint32_t v, int width)
{
    char buf[11];
    int n = 0;
    do {
        buf[n++] = (char)('0' + v % 10u);
        v /= 10u;
    } while (v != 0u);
    for (int i = n; i < width; i++) {
        out_c(' ');
    }
    while (n > 0) {
        out_c(buf[--n]);
    }
}

static void out_i(int32_t v, int width)
{
    char buf[12];
    int n = 0;
    uint32_t u = (v < 0) ? (uint32_t)(-(v + 1)) + 1u : (uint32_t)v;
    do {
        buf[n++] = (char)('0' + u % 10u);
        u /= 10u;
    } while (u != 0u);
    if (v < 0) {
        buf[n++] = '-';
    }
    for (int i = n; i < width; i++) {
        out_c(' ');
    }
    while (n > 0) {
        out_c(buf[--n]);
    }
}

/* Value in tenths printed as "12.3", right-aligned. */
static void out_tenths(uint32_t tenths, int width)
{
    out_u(tenths / 10u, width - 2);
    out_c('.');
    out_c((char)('0' + tenths % 10u));
}

/* ------------------------------------------------------------------ */
/* PWM: TIM8, TIM9, TIM2 at 20 kHz                                     */
/* ------------------------------------------------------------------ */

typedef struct {
    const char *name;   /* motor connector pin as in the ECU 2.1 plan */
    const char *pin;
    const char *timer;
    uint32_t duty_pct;
} pwm_ch_t;

/* Order matters: it matches the bit order of pwm_sample(). */
static const pwm_ch_t pwm_ch[8] = {
    { "M1.1", "PC6 ", "TIM8_CH1", 10 },
    { "M1.2", "PC7 ", "TIM8_CH2", 20 },
    { "M2.1", "PC8 ", "TIM8_CH3", 30 },
    { "M2.2", "PA15", "TIM2_CH1", 40 },
    { "M3.1", "PE5 ", "TIM9_CH1", 50 },
    { "M3.2", "PE6 ", "TIM9_CH2", 60 },
    { "M4.1", "PA2 ", "TIM2_CH3", 70 },
    { "M4.2", "PA3 ", "TIM2_CH4", 80 },
};

#define OCM_PWM1 6u

static void pwm_init(void)
{
    const uint32_t arr8 = APB2_TIM_HZ / PWM_HZ;   /* 8400 ticks, TIM8 and TIM9 */
    const uint32_t arr2 = APB1_TIM_HZ / PWM_HZ;   /* 4200 ticks, TIM2 */

    /* PA15 is JTDI after reset; SWD keeps working on PA13/PA14. */
    static const struct { GPIO_TypeDef *g; uint8_t pin, af; } pins[8] = {
        { GPIOC, 6, 3 }, { GPIOC, 7, 3 }, { GPIOC, 8, 3 }, { GPIOA, 15, 1 },
        { GPIOE, 5, 3 }, { GPIOE, 6, 3 }, { GPIOA, 2, 1 }, { GPIOA, 3, 1 },
    };
    for (int i = 0; i < 8; i++) {
        gpio_pull(pins[i].g, pins[i].pin, PULL_NONE);
        gpio_speed(pins[i].g, pins[i].pin, 1u);   /* medium */
        gpio_af(pins[i].g, pins[i].pin, pins[i].af);
    }

    /* TIM8 (advanced): CH1..CH3, needs MOE in BDTR */
    TIM8->PSC = 0;
    TIM8->ARR = arr8 - 1u;
    TIM8->CCMR1 = (OCM_PWM1 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE |
                  (OCM_PWM1 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;
    TIM8->CCMR2 = (OCM_PWM1 << TIM_CCMR2_OC3M_Pos) | TIM_CCMR2_OC3PE;
    TIM8->CCR1 = arr8 * pwm_ch[0].duty_pct / 100u;
    TIM8->CCR2 = arr8 * pwm_ch[1].duty_pct / 100u;
    TIM8->CCR3 = arr8 * pwm_ch[2].duty_pct / 100u;
    TIM8->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E;
    TIM8->BDTR = TIM_BDTR_MOE;            /* break input stays disabled */
    TIM8->CR1 = TIM_CR1_ARPE;
    TIM8->EGR = TIM_EGR_UG;
    TIM8->CR1 |= TIM_CR1_CEN;

    /* TIM9: CH1..CH2 */
    TIM9->PSC = 0;
    TIM9->ARR = arr8 - 1u;
    TIM9->CCMR1 = (OCM_PWM1 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE |
                  (OCM_PWM1 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;
    TIM9->CCR1 = arr8 * pwm_ch[4].duty_pct / 100u;
    TIM9->CCR2 = arr8 * pwm_ch[5].duty_pct / 100u;
    TIM9->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM9->CR1 = TIM_CR1_ARPE;
    TIM9->EGR = TIM_EGR_UG;
    TIM9->CR1 |= TIM_CR1_CEN;

    /* TIM2: CH1, CH3, CH4 (CH2 has no free pin: PA1 is encoder 2) */
    TIM2->PSC = 0;
    TIM2->ARR = arr2 - 1u;
    TIM2->CCMR1 = (OCM_PWM1 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE;
    TIM2->CCMR2 = (OCM_PWM1 << TIM_CCMR2_OC3M_Pos) | TIM_CCMR2_OC3PE |
                  (OCM_PWM1 << TIM_CCMR2_OC4M_Pos) | TIM_CCMR2_OC4PE;
    TIM2->CCR1 = arr2 * pwm_ch[3].duty_pct / 100u;
    TIM2->CCR3 = arr2 * pwm_ch[6].duty_pct / 100u;
    TIM2->CCR4 = arr2 * pwm_ch[7].duty_pct / 100u;
    TIM2->CCER = TIM_CCER_CC1E | TIM_CCER_CC3E | TIM_CCER_CC4E;
    TIM2->CR1 = TIM_CR1_ARPE;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 |= TIM_CR1_CEN;
}

/* One sample of all 8 PWM pins, bit i = pwm_ch[i]. */
static inline uint32_t pwm_sample(void)
{
    const uint32_t a = GPIOA->IDR;
    const uint32_t c = GPIOC->IDR;
    const uint32_t e = GPIOE->IDR;
    return ((c >> 6) & 7u) |              /* PC6, PC7, PC8 -> bits 0..2 */
           (((a >> 15) & 1u) << 3) |      /* PA15 -> bit 3 */
           (((e >> 5) & 3u) << 4) |       /* PE5, PE6 -> bits 4..5 */
           (((a >> 2) & 3u) << 6);        /* PA2, PA3 -> bits 6..7 */
}

typedef struct {
    uint32_t freq_hz;
    uint32_t duty_tenths;
    int pass;
} pwm_result_t;

/* Sample the pins for a fixed window; count high samples and rising edges. */
static int pwm_check(pwm_result_t res[8], uint32_t *samples_out)
{
    uint32_t high[8] = { 0 };
    uint32_t rises[8] = { 0 };
    uint32_t n = 0;
    const uint32_t window = PWM_WINDOW_MS * (SYSCLK_HZ / 1000u);
    uint32_t prev = pwm_sample();
    const uint32_t t0 = cycles();
    uint32_t elapsed;

    do {
        const uint32_t s = pwm_sample();
        const uint32_t rise = s & ~prev;
        prev = s;
        for (int i = 0; i < 8; i++) {
            high[i] += (s >> i) & 1u;
            rises[i] += (rise >> i) & 1u;
        }
        n++;
        elapsed = cycles() - t0;
    } while (elapsed < window);

    int all_pass = 1;
    for (int i = 0; i < 8; i++) {
        const uint32_t f = (uint32_t)(((uint64_t)rises[i] * SYSCLK_HZ) / elapsed);
        const uint32_t d = (uint32_t)(((uint64_t)high[i] * 1000u) / n);
        const uint32_t d_exp = pwm_ch[i].duty_pct * 10u;
        const uint32_t df = (f > PWM_HZ) ? f - PWM_HZ : PWM_HZ - f;
        const uint32_t dd = (d > d_exp) ? d - d_exp : d_exp - d;
        res[i].freq_hz = f;
        res[i].duty_tenths = d;
        res[i].pass = (df <= PWM_FREQ_TOL_HZ) && (dd <= PWM_DUTY_TOL_TENTHS);
        all_pass &= res[i].pass;
    }
    *samples_out = n;
    return all_pass;
}

/* ------------------------------------------------------------------ */
/* Encoders: TIM1, TIM5 (encoder 2), TIM3, TIM4                         */
/* ------------------------------------------------------------------ */

static void enc_timer_init(TIM_TypeDef *t, uint32_t arr)
{
    t->PSC = 0;
    t->ARR = arr;
    t->CCMR1 = (1u << TIM_CCMR1_CC1S_Pos) | (6u << TIM_CCMR1_IC1F_Pos) |
               (1u << TIM_CCMR1_CC2S_Pos) | (6u << TIM_CCMR1_IC2F_Pos);
    t->CCER = 0;                          /* both inputs non-inverted */
    t->SMCR = 3u << TIM_SMCR_SMS_Pos;     /* encoder mode 3: x4 */
    t->CNT = 0;
    t->CR1 = TIM_CR1_CEN;
}

static void enc_init(void)
{
    static const struct { GPIO_TypeDef *g; uint8_t pin, af; } pins[8] = {
        { GPIOE, 9, 1 },  { GPIOE, 11, 1 },   /* ENC1: TIM1 */
        { GPIOA, 0, 2 },  { GPIOA, 1, 2 },    /* ENC2: TIM5 (AF2, not TIM2 AF1) */
        { GPIOA, 6, 2 },  { GPIOA, 7, 2 },    /* ENC3: TIM3 */
        { GPIOD, 12, 2 }, { GPIOD, 13, 2 },   /* ENC4: TIM4 */
    };
    for (int i = 0; i < 8; i++) {
        gpio_pull(pins[i].g, pins[i].pin, PULL_UP);
        gpio_af(pins[i].g, pins[i].pin, pins[i].af);
    }
    enc_timer_init(TIM1, 0xFFFFu);
    enc_timer_init(TIM5, 0xFFFFFFFFu);    /* TIM5 is 32-bit */
    enc_timer_init(TIM3, 0xFFFFu);
    enc_timer_init(TIM4, 0xFFFFu);
}

static void enc_read(int32_t cnt[4])
{
    cnt[0] = (int16_t)TIM1->CNT;
    cnt[1] = (int32_t)TIM5->CNT;
    cnt[2] = (int16_t)TIM3->CNT;
    cnt[3] = (int16_t)TIM4->CNT;
}

/* ------------------------------------------------------------------ */
/* Ultrasonic: TRIG GPIO PC2/PC3, ECHO capture TIM10_CH1 PB8,          */
/* TIM11_CH1 PB9, 1 us tick                                             */
/* ------------------------------------------------------------------ */

static void uss_timer_init(TIM_TypeDef *t)
{
    t->PSC = APB2_TIM_HZ / 1000000u - 1u; /* 1 MHz */
    t->ARR = 0xFFFFu;
    t->CCMR1 = (1u << TIM_CCMR1_CC1S_Pos) | (3u << TIM_CCMR1_IC1F_Pos);
    t->CCER = TIM_CCER_CC1E;
    t->CR1 = TIM_CR1_CEN;
}

static void uss_init(void)
{
    GPIOC->BSRR = (1u << (2u + 16u)) | (1u << (3u + 16u));   /* TRIG low */
    gpio_mode(GPIOC, 2, MODE_OUT);
    gpio_mode(GPIOC, 3, MODE_OUT);
    gpio_af(GPIOB, 8, 3);                 /* TIM10_CH1 */
    gpio_af(GPIOB, 9, 3);                 /* TIM11_CH1 */
    uss_timer_init(TIM10);
    uss_timer_init(TIM11);
}

#define USS_NO_SENSOR   (-1)
#define USS_NO_FALL     (-2)

/* Returns the echo pulse length in us, or a negative error code.
 * Both edges are captured (CC1P|CC1NP); ECHO idles low (R44 pull-down),
 * so the first capture is the rising edge. The capture flag is polled
 * during the TRIG pulse too: with a TRIG-ECHO jumper on J14/J15 the
 * whole "echo" is the 12 us TRIG pulse itself, which checks TIM10/TIM11
 * input capture without an HC-SR04.                                    */
static int32_t uss_measure(TIM_TypeDef *t, uint32_t trig_pin)
{
    const uint32_t ms = SYSCLK_HZ / 1000u;
    const uint32_t us = SYSCLK_HZ / 1000000u;
    int have_rise = 0;
    uint16_t rise = 0u;

    t->CCER = TIM_CCER_CC1E | TIM_CCER_CC1P | TIM_CCER_CC1NP;
    (void)t->CCR1;
    t->SR = ~(uint32_t)(TIM_SR_CC1IF | TIM_SR_CC1OF);

    GPIOC->BSRR = 1u << trig_pin;
    uint32_t t0 = cycles();
    while ((uint32_t)(cycles() - t0) < 12u * us) {
        if (!have_rise && (t->SR & TIM_SR_CC1IF) != 0u) {
            rise = (uint16_t)t->CCR1;     /* reading CCR1 clears CC1IF */
            have_rise = 1;
        }
    }
    GPIOC->BSRR = 1u << (trig_pin + 16u);

    if (!have_rise) {
        t0 = cycles();
        while ((t->SR & TIM_SR_CC1IF) == 0u) {
            if ((uint32_t)(cycles() - t0) > 30u * ms) {
                return USS_NO_SENSOR;
            }
        }
        rise = (uint16_t)t->CCR1;
    }

    t0 = cycles();
    while ((t->SR & TIM_SR_CC1IF) == 0u) {
        if ((uint32_t)(cycles() - t0) > 60u * ms) {
            return USS_NO_FALL;
        }
    }
    const uint16_t fall = (uint16_t)t->CCR1;
    return (uint16_t)(fall - rise);
}

static void out_uss(const char *label, int32_t us)
{
    out_s(label);
    if (us == USS_NO_SENSOR) {
        out_s("  no echo (sensor not connected?)");
    } else if (us < 30) {
        out_s("  pulse ");
        out_u((uint32_t)us, 0);
        out_s(" us (TRIG-ECHO jumper, expected 12)");
    } else if (us == USS_NO_FALL) {
        out_s("  echo stuck high");
    } else if (us >= 30000) {
        out_s("  out of range (");
        out_u((uint32_t)us, 0);
        out_s(" us)");
    } else {
        out_tenths((uint32_t)us * 10u / 58u, 7);   /* cm = us / 58 */
        out_s(" cm (");
        out_u((uint32_t)us, 0);
        out_s(" us)");
    }
    out_s("\n");
}

/* ------------------------------------------------------------------ */

static void hse_fail_forever(void)
{
    /* Running on HSI 16 MHz: no UART at a known baud rate, blink instead. */
    for (;;) {
        for (uint32_t n = 1; n <= 4; n++) {
            led_toggle(n);
        }
        for (volatile uint32_t i = 0; i < 400000u; i++) {
        }
    }
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN |
                    RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIODEN |
                    RCC_AHB1ENR_GPIOEEN;
    __DSB();
    leds_init();

    if (!clock_init()) {
        hse_fail_forever();
    }
    dwt_init();

    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN |
                    RCC_APB1ENR_TIM4EN | RCC_APB1ENR_TIM5EN |
                    RCC_APB1ENR_USART2EN | RCC_APB1ENR_USART3EN;
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN | RCC_APB2ENR_TIM8EN |
                    RCC_APB2ENR_TIM9EN | RCC_APB2ENR_TIM10EN |
                    RCC_APB2ENR_TIM11EN;
    __DSB();

    uart_init();
    pwm_init();
    enc_init();
    uss_init();

    out_s("\n\nKPI Rover ECU 2.0 - timer test for the ECU 2.1 pin plan\n");
    out_s("SYSCLK ");
    out_u(SystemCoreClock / 1000000u, 0);
    out_s(" MHz. PWM 20 kHz: TIM8 CH1-3, TIM9 CH1-2, TIM2 CH1/3/4.\n");
    out_s("Encoders: TIM1, TIM5, TIM3, TIM4. Ultrasonic ECHO: TIM10, TIM11.\n");

    int32_t enc_prev[4] = { 0, 0, 0, 0 };
    uint32_t pass_count = 0;

    for (uint32_t round = 1;; round++) {
        const uint32_t t_round = cycles();

        pwm_result_t res[8];
        uint32_t samples;
        const int all_pass = pwm_check(res, &samples);
        if (all_pass) {
            pass_count++;
        }

        out_s("\n=== round ");
        out_u(round, 0);
        out_s(" ===\nPWM pin readback (");
        out_u(PWM_WINDOW_MS, 0);
        out_s(" ms, ");
        out_u(samples, 0);
        out_s(" samples), expected 20000 Hz:\n");
        uint32_t n_pass = 0;
        for (int i = 0; i < 8; i++) {
            out_s("  ");
            out_s(pwm_ch[i].name);
            out_s("  ");
            out_s(pwm_ch[i].pin);
            out_s("  ");
            out_s(pwm_ch[i].timer);
            out_s("  f=");
            out_u(res[i].freq_hz, 6);
            out_s(" Hz  duty=");
            out_tenths(res[i].duty_tenths, 5);
            out_s("% (exp ");
            out_u(pwm_ch[i].duty_pct, 2);
            out_s("%)  ");
            out_s(res[i].pass ? "PASS\n" : "FAIL\n");
            n_pass += (uint32_t)res[i].pass;
        }
        out_s("PWM: ");
        out_u(n_pass, 0);
        out_s("/8 PASS, rounds with all PASS: ");
        out_u(pass_count, 0);
        out_s("/");
        out_u(round, 0);
        out_s("\n");

        int32_t enc[4];
        enc_read(enc);
        out_s("ENC  E1 TIM1 PE9/PE11:");
        out_i(enc[0], 7);
        out_s("   E2 TIM5 PA0/PA1:");
        out_i(enc[1], 7);
        out_s("   E3 TIM3 PA6/PA7:");
        out_i(enc[2], 7);
        out_s("   E4 TIM4 PD12/PD13:");
        out_i(enc[3], 7);
        out_s("\n");

        out_uss("USS1 TIM10 PB8 (J14):", uss_measure(TIM10, 2));
        delay_us(10000);                  /* let the first echo die out */
        out_uss("USS2 TIM11 PB9 (J15):", uss_measure(TIM11, 3));

        led_toggle(1);
        led(2, all_pass);
        led(3, !all_pass);
        for (int i = 0; i < 4; i++) {
            if (enc[i] != enc_prev[i]) {
                led_toggle(4);
                break;
            }
        }
        for (int i = 0; i < 4; i++) {
            enc_prev[i] = enc[i];
        }

        /* one round per second */
        while ((uint32_t)(cycles() - t_round) < SYSCLK_HZ) {
        }
    }
}
