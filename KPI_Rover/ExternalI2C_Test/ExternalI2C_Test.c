#include "ExternalI2C_Test.h"
#include "cmsis_os2.h"
#include "arbI2C.h"

static const osThreadAttr_t task_attrs = {
	.stack_size = 256
};

static void ExternalI2C_Test_Task(void *arg)
{
	(void) arg;

	for ( ; ; )
	{
		(void) arbI2C_I2C1_Write(0x55 << 1, 0xAA, 0xEC);
		osDelay(500);
	}
}

void ExternalI2C_Test_Init(void)
{
	osThreadNew(ExternalI2C_Test_Task, (void *) 0, &task_attrs);
}
