#include "main.h"

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

void HAL_TIM_Encoder_MspInit(TIM_HandleTypeDef* tim_encoderHandle);
void HAL_TIM_Encoder_MspDeInit(TIM_HandleTypeDef* tim_encoderHandle);
void HW_TIM_Init(void);
