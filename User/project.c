#include "project.h"

void led_set(uint8_t led,uint8_t mode)
{
	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
	if(mode)
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_SET);
	}
	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
}

uint8_t num=0;
void key1(void)
{
	uint8_t state =0;static uint8_t last_state = 1;
	state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0);
	if(state==0&&last_state==1)
	{
		num++;
	}
	char text[20];
	sprintf(text,"s:%d  ls:%d ",state,last_state);
	LCD_DisplayStringLine(Line7,(uint8_t *)text);
	last_state=state;
}

// void key2(void)
// {
// 	uint8_t state;static uint8_t last_state;
// 	state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
// 	if(state==0&&last_state==1)
// 	{
//
// 	}
// 	last_state=state;
// }
//
// void key3(void)
// {
// 	uint8_t state;static uint8_t last_state3=1;
// 	state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2);
//
// 	if(state==0&&last_state3==1)
// 	{
// 		if(url==0&&start_state==0){
// 			index_key3_flag=1;index_key_2s=0;
// 		}
// 	}
// 	else if(state==1&&last_state3==0)
// 	{
//
// 		if(index_key_2s>=20)
// 		{
// 			index_key_2s=0;
// 			TS=0;TT=0;
// 		}
// 		else if(url==1)
// 		{
// 			url2++;url2%=2;
// 		}
// 		index_key3_flag=0;
// 	}
// 	last_state3=state;
// }
//
// void key4(void)
// {
// 	uint8_t state;static uint8_t last_state4=1;
// 	state=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0);
//
// 	if(state==0&&last_state4==1)
// 	{
// 		if(url==0&&start_state==0){
// 			index_key4_flag=1;index_key_2s=0;
// 		}
// 	}
// 	else if(state==1&&last_state4==0)
// 	{
// 		if(index_key_2s>=20)
// 		{
// 			index_key_2s=0;
// 			TS=0;TT=0;
// 		}
// 		else
// 		{
// 			if(url==1)
// 			{
// 				if(url2==0){
// 					R+=0.1;if(R>=2.05)R=1.0;
// 				}
// 				else if(url2==1)
// 				{
// 					B+=10;if(B>=105)B=10;
// 				}
// 			}
// 		}
// 		index_key4_flag=0;
// 	}
// 	last_state4=state;
// }


char text2[40];
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart->Instance==USART1) {
		HAL_UART_Transmit_DMA(&huart1,receive_buf,Size);
		
	}
	 HAL_UARTEx_ReceiveToIdle_DMA(&huart1,receive_buf,sizeof(receive_buf));
	__HAL_DMA_DISABLE_IT(&hdma_usart1_rx,DMA_IT_HT);
}

char text[20];
void lcd_show3(void)
{
	sprintf(text,"        RECD        ");
	LCD_DisplayStringLine(Line1,(uint8_t *)text);
	// sprintf(text,"     TS=%.1f        ",TS);
	// LCD_DisplayStringLine(Line3,(uint8_t *)text);
	// sprintf(text,"     TT=%d          ",(int)TT);
	// LCD_DisplayStringLine(Line4,(uint8_t *)text);
	sprintf(text,"                    ");
	LCD_DisplayStringLine(Line5,(uint8_t *)text);
	sprintf(text,"                     ");
	LCD_DisplayStringLine(Line6,(uint8_t *)text);
	sprintf(text,"                     ");
	LCD_DisplayStringLine(Line7,(uint8_t *)text);
}

void key_scan(void)
{
	// uint32_t tick;static uint32_t last_tick;
	// tick=HAL_GetTick();
	// if(tick-last_tick<20)return;
	// last_tick=tick;
	key1();
	// key2();
	// key3();
	// key4();
}

void led_show()
{

}

void main_program(void) {
	key_scan();
	lcd_show3();
	sprintf(text,"        RECD:%d        ",num);
	LCD_DisplayStringLine(Line4,(uint8_t *)text);
}















