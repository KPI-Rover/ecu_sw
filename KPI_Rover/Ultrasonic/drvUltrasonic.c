#include "main.h"
#include "drvUltrasonic.h"
#include "hwUltrasonic.h"

bool drvUltrasonic_Init(void)
{
	hwUltrasonic_Init();

	return true;
}
