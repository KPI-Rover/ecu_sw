#include "PCA9685_Test.h"
#include "PCA9685.h"

bool PCA9685_Test_Init(void)
{
	if (PCA9685_Init(PCA9685_ADDR_1))
	{
		for (int i = 0; i < 16; i++)
		{
			PCA9685_SetPWM(PCA9685_ADDR_1, 0, 0, 0x3FF * ((i % 3) + 1));
		}
	}

	if (PCA9685_Init(PCA9685_ADDR_2))
	{
		for (int i = 0; i < 16; i++)
		{
			PCA9685_SetPWM(PCA9685_ADDR_2, 0, 0, 0x3FF * ((i % 3) + 1));
		}
	}

	return true;
}
