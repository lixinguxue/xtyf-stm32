#include "LM75A.h"

#define LM_address 0x90
#define LM_Mem_address 0x00

void Temp_R(uint8_t *Data)
{
    HAL_I2C_Mem_Read(&hi2c1,LM_address,LM_Mem_address,I2C_MEMADD_SIZE_8BIT,Data,2,HAL_MAX_DELAY);
    Data[1] = (Data[1] >> 7);
}

