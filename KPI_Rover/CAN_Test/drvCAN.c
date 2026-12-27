#include "main.h"
#include "drvCAN.h"
#include "hwCAN.h"

bool drvCAN_Init(void)
{
	hwCAN_Init();

	return true;
}
