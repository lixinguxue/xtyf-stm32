#ifndef __OLED_H
#define __OLED_H

#include "main.h"
#include "stdio.h"

#define I2C_SCL_Port SCL_GPIO_Port
#define I2C_SCL_Pin  SCL_Pin
#define I2C_SDA_Port SDA_GPIO_Port
#define I2C_SDA_Pin  SDA_Pin

static void I2C_Init(void);
static void I2C_Start(void);
static void I2C_Stop(void);
static void I2c_SendBtye(uint8_t Byte);
static uint8_t I2C_ReceiveBtye(void);
static void I2c_SendACK(uint8_t ACK);
static uint8_t I2C_ReceiveACK(void);



void OLED_Init(void);
void OLED_WriteCommand(uint8_t Command);
void OLED_WriteData(uint8_t *Data,uint8_t Coumt);
void OLED_SetCursor(uint8_t x,uint8_t Page);
void OLED_Clear(void);
void OLED_Showchar(uint8_t x,uint8_t y,char Char,uint8_t Fontsize);
void OLED_ShowString(uint8_t x,uint8_t y,char *String,uint8_t Fontsize);
void OLED_ShowNum(uint8_t x,uint8_t y,uint16_t Num,uint8_t Fontsize);
void OLED_ShowImage(uint8_t x,uint8_t y,uint8_t Width,uint8_t Height,const uint8_t *Image);
void OLED_ShowVideo(uint8_t x,uint8_t y,uint8_t Width,uint8_t Height,const uint8_t video[][1024],uint16_t length);
void OLED_Update(void);

#endif
