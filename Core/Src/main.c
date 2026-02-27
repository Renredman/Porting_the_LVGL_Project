/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "project.h"
#include "lcd.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
//#include "gui_guider.h"           // Gui Guider ���ɵĽ���Ϳؼ�������
//#include "custom.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t receive_buf[100];
//extern lv_ui  guider_ui;                     // ���� �������
// extern lv_indev_t * indev_keypad; /* from lv_port_indev.c */ - 已禁用
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
 static void myBtn_event(lv_event_t *event) {
   lv_obj_t *btn = lv_event_get_target(event);                    // ��õ�������ص������Ķ���
   if (event->code == LV_EVENT_CLICKED)
   {
     static uint8_t cnt = 0;
     cnt++;
     lv_obj_t *label = lv_obj_get_child(btn, NULL);             // ��ȡ��1���Ӷ���(���������ʱ���Ѱ��������ĵ�1���Ӷ�����һ��label����)
     lv_label_set_text_fmt(label, "Button: %d", cnt);           // ���ñ�ǩ���ı���д������printf
   }
 }
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* USER CODE END PV */

static lv_obj_t *myBtn;
static lv_obj_t *label_btn;
static lv_obj_t *myLabel;
static lv_obj_t *slider;
static lv_obj_t *slider_label;
static lv_obj_t *switch_obj;
static lv_obj_t *switch_label;
static uint32_t btn_cnt = 0;
static uint8_t edit_mode = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
//  HAL_UART_Receive_DMA(&huart1,receive_buf,2);
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1,receive_buf,sizeof(receive_buf));
	__HAL_DMA_DISABLE_IT(&hdma_usart1_rx,DMA_IT_HT);
  LCD_Init();
  LCD_Clear(Black);
  LCD_SetBackColor(Black);
  LCD_SetTextColor(White);
  HAL_Delay(10);

  /* ��ʼ�� LVGL */
  lv_init();
  lv_port_disp_init();
  lv_port_indev_init();

//  for(int i=10;i<50;i++)
//  {
//	for(int j=10;j<50;j++)
//	  {
//		LCD_DrawPixel(i,j,White);
//	  }
//  }
  

    myBtn = lv_btn_create(lv_scr_act());                               // ������ť; �����󣺵�ǰ���Ļ
    lv_obj_set_pos(myBtn, 10, 10);                                               // ��������
    lv_obj_set_size(myBtn, 120, 50);                                             // ���ô�С
    lv_obj_add_event_cb(myBtn, myBtn_event, LV_EVENT_CLICKED, NULL);
    
    // ��ť���Զ��С���Ч��
    static lv_style_t btn_style_pressed;

    // ��ť�ϵ��ı�
    label_btn = lv_label_create(myBtn);                                // �����ı���ǩ�������������btn��ť
    lv_obj_align(label_btn, LV_ALIGN_CENTER, 0, 0);                              // �����ڣ�������
    lv_label_set_text(label_btn, "Test");                                        // ���ñ�ǩ���ı�

    // �����ı�ǩ
    myLabel = lv_label_create(lv_scr_act());                           // �����ı���ǩ; �����󣺵�ǰ���Ļ
    lv_label_set_text(myLabel, "Hello world!");                                  // ���ñ�ǩ���ı�
    lv_obj_align(myLabel, LV_ALIGN_CENTER, 0, 0);                                // �����ڣ�������
    lv_obj_align_to(myBtn, myLabel, LV_ALIGN_OUT_TOP_MID, 0, -20);               // �����ڣ�ĳ����

    // ���ñ���
    slider = lv_slider_create(lv_scr_act());
    lv_obj_set_pos(slider, 10, 80); // 调整位置，移到屏幕上方
    lv_obj_set_size(slider, 200, 20); // 调整尺寸，适合屏幕
    lv_slider_set_range(slider, 0, 100);
    lv_slider_set_value(slider, 50, LV_ANIM_ON);
    
    // ���ñ���ǩ
    slider_label = lv_label_create(lv_scr_act());
    lv_label_set_text(slider_label, "Slider: 50");
    lv_obj_set_pos(slider_label, 10, 110); // 调整位置，确保可见
    
    // �����ؼ�
    switch_obj = lv_switch_create(lv_scr_act());
    lv_obj_set_pos(switch_obj, 10, 130); // 调整位置，移到屏幕上方
    
    // �����ؼ���ǩ
    switch_label = lv_label_create(lv_scr_act());
    lv_label_set_text(switch_label, "Switch: OFF");
    lv_obj_set_pos(switch_label, 60, 130); // 调整位置，确保可见
    
    // ��ӵ���ť״̬���Ч��
    // 复用之前声明的btn_style_pressed变量
    lv_style_init(&btn_style_pressed);
    // 使用LVGL 8.3.11版本支持的样式设置方法
    lv_style_set_border_width(&btn_style_pressed, 1);
    lv_style_set_border_color(&btn_style_pressed, lv_color_hex(0x0099FF));
    lv_obj_add_style(myBtn, &btn_style_pressed, LV_STATE_PRESSED);
  /* USER CODE END 2 */
	
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ��Ӧ���̰�(PB0) ��Ӧ��: �������, ���, ��ʱ���, �������� */
    static uint8_t pb0_prev = 1;
    static uint32_t pb0_press_start = 0;
    static uint32_t pb0_last_repeat = 0;
    uint8_t pb0_state = (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET) ? 1 : 0;

    if (pb0_state && !pb0_prev) {
      pb0_press_start = HAL_GetTick();
      pb0_last_repeat = pb0_press_start;
    }

    if (!pb0_state && pb0_prev) {
      uint32_t dur = HAL_GetTick() - pb0_press_start;
      if (dur < 300) {
        // ������� - �������
        btn_cnt++;
        if (label_btn) lv_label_set_text_fmt(label_btn, "Button: %d", btn_cnt);
        if (myLabel) lv_label_set_text(myLabel, "Increment counter!");
        if (myBtn) lv_event_send(myBtn, LV_EVENT_CLICKED, NULL);
      } else if (dur < 800) {
        // ������� - ��ʾ��ʾ��息
        if (myLabel) lv_label_set_text(myLabel, "Long press detected!");
      } else {
        // ��ʱ��� - ��λ��������
        btn_cnt = 0;
        pb0_last_repeat = HAL_GetTick(); // 重置连续按的时间戳
        pb0_press_start = 0; // 重置按压开始时间
        if (label_btn) lv_label_set_text_fmt(label_btn, "Button: %d", btn_cnt);
        if (myLabel) lv_label_set_text(myLabel, "Reset counter!");
      }
    }

    if (pb0_state && (HAL_GetTick() - pb0_last_repeat >= 200) && (HAL_GetTick() - pb0_press_start >= 1000)) {
      // �������� (ÿ200ms ����һ��)
      btn_cnt++;
      if (label_btn) lv_label_set_text_fmt(label_btn, "Button: %d", btn_cnt);
      pb0_last_repeat = HAL_GetTick();
    }
    pb0_prev = pb0_state;

    /* ��Ӧ���̰�(PA0) ��Ӧ��: �л���ʽ, ���¿��� */
    static uint8_t pa0_prev = 1;
    static uint32_t pa0_last_event = 0;
    uint8_t pa0_state = (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET) ? 1 : 0;
    if (pa0_state && !pa0_prev) {
      if (HAL_GetTick() - pa0_last_event > 200) {
        pa0_last_event = HAL_GetTick();
        edit_mode = !edit_mode;
        if (myLabel) {
          if (edit_mode) lv_label_set_text(myLabel, "Hello world! [EDIT]");
          else lv_label_set_text(myLabel, "Hello world!");
        }
      }
    }
    pa0_prev = pa0_state;

    /* ��Ӧ���̰�(PB1) ��Ӧ��: �������, ��С���ֵ, �ر��ؼ� */
    static uint8_t pb1_prev = 1;
    static uint32_t pb1_last_event = 0;
    uint8_t pb1_state = (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET) ? 1 : 0;
    if (pb1_state && !pb1_prev) {
      if (HAL_GetTick() - pb1_last_event > 200) {
        pb1_last_event = HAL_GetTick();
        
        // �������
        btn_cnt = (btn_cnt > 0) ? btn_cnt - 1 : 0;
        if (label_btn) lv_label_set_text_fmt(label_btn, "Button: %d", btn_cnt);
        if (myLabel) lv_label_set_text(myLabel, "Decrement counter!");
        
        // ��С���ֵ
        int32_t value = lv_slider_get_value(slider);
        value = (value > 0) ? value - 5 : 0;
        lv_slider_set_value(slider, value, LV_ANIM_ON);
        if (slider_label) lv_label_set_text_fmt(slider_label, "Slider: %d", value);
        
        // �ر��ؼ�
        lv_obj_clear_state(switch_obj, LV_STATE_CHECKED);
        if (switch_label) lv_label_set_text(switch_label, "Switch: OFF");
      }
    }
    pb1_prev = pb1_state;

    /* ��Ӧ���̰�(PB2) ��Ӧ��: �������, �����ֵ, ���ŵؼ� */
    static uint8_t pb2_prev = 1;
    static uint32_t pb2_last_event = 0;
    uint8_t pb2_state = (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == GPIO_PIN_RESET) ? 1 : 0;
    if (pb2_state && !pb2_prev) {
      if (HAL_GetTick() - pb2_last_event > 200) {
        pb2_last_event = HAL_GetTick();
        
        // �������
        btn_cnt++;
        if (label_btn) lv_label_set_text_fmt(label_btn, "Button: %d", btn_cnt);
        if (myLabel) lv_label_set_text(myLabel, "Increment counter!");
        
        // �����ֵ
        int32_t value = lv_slider_get_value(slider);
        value = (value < 100) ? value + 5 : 100;
        lv_slider_set_value(slider, value, LV_ANIM_ON);
        if (slider_label) lv_label_set_text_fmt(slider_label, "Slider: %d", value);
        
        // ���ŵؼ�
        lv_obj_add_state(switch_obj, LV_STATE_CHECKED);
        if (switch_label) lv_label_set_text(switch_label, "Switch: ON");
      }
    }
    pb2_prev = pb2_state;

    /* ���ڵ��� lv_timer_handler ���� LVGL ��ʱ��/����/���� */
    lv_timer_handler();
    HAL_Delay(5);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
