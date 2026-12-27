#include "ulLEDMode.h"
#include "main.h"
#include "cmsis_os2.h"



static void ulLEDMode_Task(void *arg)
{
	(void) arg;

	register int current_light = 0;

	for ( ; ; )
	{
		current_light++;
		current_light &= 0x3;

		GPIOB->ODR = 0xF000 & ~(0x1000 << current_light);

		osDelay(200);
	}
}

void ulLEDMode_Start(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIOB->MODER |= 0x55000000;

	osThreadNew(ulLEDMode_Task, (void *) 0, NULL);
}
