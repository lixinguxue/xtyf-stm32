#include "i2c.h"

void I2C_SCL_W(uint8_t Bit)
{
    HAL_GPIO_WritePin(I2C_SCL_Port,I2C_SCL_Pin,(GPIO_PinState)Bit);
}

void I2C_SDA_W(uint8_t Bit)
{
    HAL_GPIO_WritePin(I2C_SDA_Port,I2C_SDA_Pin,(GPIO_PinState)Bit);
}

uint8_t I2C_SDA_R(void)
{
    uint8_t Bit = HAL_GPIO_ReadPin(I2C_SDA_Port,I2C_SDA_Pin);
    return Bit;
}

void I2C_Init(void)
{
  I2C_SCL_W(1);
  I2C_SDA_W(1);
}

void I2C_Start(void)
{ 
    I2C_SDA_W(1);
    I2C_SCL_W(1);
   
    I2C_SDA_W(0);
    I2C_SCL_W(0);
}

void I2C_Stop(void)
{
    I2C_SDA_W(0);
    I2C_SCL_W(1);
    I2C_SDA_W(1);
}

void I2c_SendBtye(uint8_t Byte)
{
    for (uint8_t i = 0;i<8;i++)
    {
        I2C_SDA_W(Byte & (0x80 >> i));
        I2C_SCL_W(1);
        I2C_SCL_W(0);
    }
}

uint8_t I2C_ReceiveBtye(void)
{
    uint8_t Byte = 0x00;
    I2C_SDA_W(1);
    
    for (uint8_t i = 0;i<8;i++)
    {
        I2C_SCL_W(1);
        if (I2C_SDA_R() == 1)
        {
        Byte |= (0x80 >> i);
        }
        I2C_SCL_W(0);
    }
    return Byte;
}

void I2c_SendACK(uint8_t ACK)
{
        I2C_SDA_W(ACK);
        I2C_SCL_W(1);
        I2C_SCL_W(0);
}

uint8_t I2C_ReceiveACK(void)
{
    uint8_t ACKByte = 0x00;
    I2C_SDA_W(1);
    I2C_SCL_W(1);
    ACKByte = I2C_SDA_R();
    I2C_SCL_W(0);
    return ACKByte;
}
