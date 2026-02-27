#ifndef __PROJECT_H__
#define __PROJECT_H__

#include "stm32g4xx.h"                  // Device header
#include "gpio.h"
#include "usart.h"
#include "dma.h"
#include  "lcd.h"
#include "stdio.h"
#include "string.h"
#include "stdint.h"
#include "math.h"

extern uint8_t receive_buf[100];

void main_program(void);


#endif
