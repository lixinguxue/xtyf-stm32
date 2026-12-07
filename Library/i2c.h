#ifndef __I2C_H
#define __I2C_H

#include "main.h"

#define I2C_SCL_Port GPIOB
#define I2C_SCL_Pin  GPIO_PIN_8
#define I2C_SDA_Port GPIOB
#define I2C_SDA_Pin  GPIO_PIN_9

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2c_SendBtye(uint8_t Byte);
uint8_t I2C_ReceiveBtye(void);
void I2c_SendACK(uint8_t ACK);
uint8_t I2C_ReceiveACK(void);


#endif
