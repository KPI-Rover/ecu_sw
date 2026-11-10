#include "main.h"
#include "hwDIP.h"

void drvDip_Init(void)
{
	HW_DIP_Init();
}

unsigned char drvDip_read(void)
{
	return (unsigned char) (GPIOE->IDR >> 12);
}
