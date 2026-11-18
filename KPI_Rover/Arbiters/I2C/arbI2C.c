#include "arbI2C.h"
#include "hwI2C.h"
#include "cmsis_os2.h"
#include "main.h"
#include "mutex.h"

extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;

static bool initialized;

static osMutexId_t mutex1, mutex2;

static void arbI2C_Init_HW(void)
{
	HW_I2C1_Init();
	HW_I2C2_Init();
}

bool arbI2C_Init(void)
{
	if (initialized)
	{
		return true;
	}

	arbI2C_Init_HW();

	if (!(mutex1 = osMutexNew(NULL)))
	{
		return initialized = false;
	}

	if (!(mutex2 = osMutexNew(NULL)))
	{
		osMutexDelete(mutex1);
		return initialized = false;
	}

	return initialized = true;
}

static bool arbI2C_write(I2C_HandleTypeDef *hi2c, const uint16_t dev_addr, const uint16_t mem_addr, uint8_t data)
{
	return HAL_I2C_Mem_Write(hi2c,
				 dev_addr,
				 mem_addr,
				 I2C_MEMADD_SIZE_8BIT,
				 &data,
				 1,
				 50) == HAL_OK;
}

static bool arbI2C_write_array(I2C_HandleTypeDef *hi2c, const uint16_t dev_addr, const uint16_t mem_addr, uint8_t * data_array, const uint8_t size)
{
	return HAL_I2C_Mem_Write(hi2c,
				 dev_addr,
				 mem_addr,
				 I2C_MEMADD_SIZE_8BIT,
				 data_array,
				 size,
				 10) == HAL_OK;
}

bool arbI2C_I2C1_Write(uint8_t dev, uint8_t reg, uint8_t data)
{
	if (!initialized)
	{
		return false;
	}

	OS_ACQUIRE(mutex1, osWaitForever);

	bool res = arbI2C_write(&hi2c1, dev, reg, data);

	OS_RELEASE(mutex1);

	return res;
}

bool arbI2C_I2C2_Write(uint8_t dev, uint8_t reg, uint8_t data)
{
	if (!initialized)
	{
		return false;
	}

	OS_ACQUIRE(mutex2, osWaitForever);

	bool res = arbI2C_write(&hi2c2, dev, reg, data);

	OS_RELEASE(mutex2);

	return res;
}

bool arbI2C_I2C1_Write_Array(uint8_t dev, uint8_t reg, uint8_t *data_array, uint8_t size)
{
	if (!initialized)
	{
		return false;
	}

	OS_ACQUIRE(mutex1, osWaitForever);

	bool res = arbI2C_write_array(&hi2c1, dev, reg, data_array, size);

	OS_RELEASE(mutex1);

	return res;
}

bool arbI2C_I2C2_Write_Array(uint8_t dev, uint8_t reg, uint8_t *data_array, uint8_t size)
{
	if (!initialized)
	{
		return false;
	}

	OS_ACQUIRE(mutex2, osWaitForever);

	bool res = arbI2C_write_array(&hi2c2, dev, reg, data_array, size);

	OS_RELEASE(mutex2);

	return res;
}
