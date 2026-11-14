
#ifndef __ARB_DRV_I2C
#define __ARB_DRV_I2C

#include <stdint.h>
#include <stdbool.h>

bool arbI2C_Init(void);
bool arbI2C_I2C1_Write(uint8_t dev, uint8_t reg, uint8_t data);
bool arbI2C_I2C2_Write(uint8_t dev, uint8_t reg, uint8_t data);
bool arbI2C_I2C1_Write_Array(uint8_t dev, uint8_t reg, uint8_t *data_array, uint8_t size);
bool arbI2C_I2C2_Write_Array(uint8_t dev, uint8_t reg, uint8_t *data_array, uint8_t size);

#endif /* __ARB_DRV_I2C */
