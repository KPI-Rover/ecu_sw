#include "Servos_Test.h"
#include "drvServos.h"

void Servos_Test_Init(void)
{
	(void) drvServos_Init();
	(void) drvServos_Enable();
}
