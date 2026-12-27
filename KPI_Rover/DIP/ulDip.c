#include "ulDip.h"
#include "drvDip.h"

bool ulDip_Init(void)
{
	drvDip_Init();

	return true;
}

bool ulDip_Read(bool * const target)
{
	unsigned char v = drvDip_read();

	for (int i = 0; i < 4; i++)
	{
		target[i] = !(v & 1);
		v >>= 1;
	}

	return true;
}
