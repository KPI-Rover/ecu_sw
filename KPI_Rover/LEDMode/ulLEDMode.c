#include "ulLEDMode.h"
#include "main.h"
#include "cmsis_os2.h"



static void ulLEDMode_Task(void *arg)
{
	(void) arg;

	for ( ; ; )
	{
		GPIOB->ODR |= 0xF000;
		GPIOB->ODR &= ~(~GPIOE->IDR & 0xF000);

		osDelay(10);
	}
}

void ulLEDMode_Start(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIOB->MODER |= 0x55000000;

	osThreadNew(ulLEDMode_Task, (void *) 0, NULL);
}
