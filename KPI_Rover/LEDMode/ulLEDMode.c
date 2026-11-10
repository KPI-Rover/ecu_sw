#include "ulLEDMode.h"
#include "main.h"

void ulLEDMode_Start(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIOB->MODER |= 0x55000000;

	for ( ; ; )
	{
		GPIOB->ODR |= 0xF000;
		GPIOB->ODR &= ~(~GPIOE->IDR & 0xF000);

		for (volatile int i = 10000; i > 0; i--)
			asm("nop");
	}
}
