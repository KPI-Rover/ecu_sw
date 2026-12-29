#include "ulServos.h"
#include "PCA9685.h"

void ulServos_Init(void)
{
	// init PCA9685 to reset it's channel's outputs
	PCA9685_Init(PCA9685_ADDR_2);
}
