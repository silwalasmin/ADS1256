/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "spi.h"
#include "usb_host.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "math.h"
#include "ads.h"
#include "st7735.h"
#include "fonts.h"
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
ADS1256_t adc1;
void blink(uint8_t ledNum) {
  GPIO_TypeDef* port = NULL;
  uint16_t pin = 0;

  // Map LED number to port and pin
  switch(ledNum) {
  case 1:
    port = LD6_GPIO_Port;
    pin = LD6_Pin;
    break;
  case 2:
    port = LD5_GPIO_Port;
    pin = LD5_Pin;
    break;
  case 3:
    port = LD3_GPIO_Port;
    pin = LD3_Pin;
    break;
  case 4:
    port = LD4_GPIO_Port;
    pin = LD4_Pin;
    break;
  default:
    return; // Invalid LED number
  }

  // Blink the LED
  for(int i = 0; i < 2; i++) {
    HAL_GPIO_TogglePin(port, pin);
    HAL_Delay(50);
  }
}


void displayADCValue(float voltage) {
  char buffer[32];
  char voltageStr[20];

  // Clear the display area
  ST7735_FillRectangle(10, 50, 110, 40, ST7735_BLACK);

  // Conversion of Voltage to String with upto 4 decimal places
  sprintf(voltageStr, "%.4f V", voltage);

  // Display the voltage
  ST7735_WriteString(10, 50, "Voltage:", Font_11x18, ST7735_GREEN, ST7735_BLACK);
  ST7735_WriteString(10, 70, voltageStr, Font_11x18, ST7735_YELLOW, ST7735_BLACK);

  int32_t rawValue = (int32_t)((voltage / 2.5) * 8388607);  // 2.5 is voltage reference of ADS1256
  sprintf(buffer, "Raw: %ld", rawValue);
  ST7735_WriteString(10, 95, buffer, Font_7x10, ST7735_CYAN, ST7735_BLACK);

  // Display the channel info (hardcoded for now ;)
  ST7735_WriteString(10, 110, "Channel: 1", Font_7x10, ST7735_WHITE, ST7735_BLACK);
}

void initializeLCD() {
  // Initialize the LCD
  ST7735_Init();

  ST7735_FillScreen(ST7735_BLACK);

  // Display title
  ST7735_WriteString(10, 10, "ADC MONITOR", Font_11x18, ST7735_WHITE, ST7735_BLACK);
  ST7735_WriteString(10, 30, "ADS1256", Font_7x10, ST7735_BLUE, ST7735_BLACK);

  // Draw a border/frame (optional)
  // Top line
  ST7735_FillRectangle(5, 5, 118, 2, ST7735_RED);
  // Bottom line
  ST7735_FillRectangle(5, 153, 118, 2, ST7735_RED);
  // Left line
  ST7735_FillRectangle(5, 5, 2, 150, ST7735_RED);
  // Right line
  ST7735_FillRectangle(121, 5, 2, 150, ST7735_RED);
}

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int8_t counter;
volatile float geoX;
uint32_t lastUpdateTime = 0;
const uint32_t UPDATE_INTERVAL = 100; //100ms
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_USB_HOST_Process(void);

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
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_USB_HOST_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */
  // Initialize LCD
  initializeLCD();
  HAL_Delay(100);

  // Initialize ADS1256
  adc1.csPort = ADS_CS_GPIO_Port;
  adc1.csPin  = ADS_CS_Pin;
  adc1.drdyPort = ADS_DRDY_GPIO_Port;
  adc1.drdyPin  = ADS_DRDY_Pin;
  adc1.vref = 2.5f;
  adc1.oscFreq = ADS1256_OSC_FREQ;
  ADS1256_Init(&adc1, &hspi1, ADS1256_DRATE_100SPS, ADS1256_PGA1, 0);

  // Display initialization message
  ST7735_WriteString(10, 130, "System Ready", Font_7x10, ST7735_GREEN, ST7735_BLACK);
  HAL_Delay(1000);
  ST7735_FillRectangle(10, 130, 110, 10, ST7735_BLACK); // Clear the ready message
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    ADS1256_Channel_Set(&adc1, 1);
    geoX = ADS1256_ADC_ReadVolt(&adc1);
    blink(1);
    // if display is not updated in constant interval, it might cause some flickering
    uint32_t currentTime = HAL_GetTick();
    if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) {
      displayADCValue(geoX);
      lastUpdateTime = currentTime;

      // let's blink
    }

    // Small delay
    HAL_Delay(10);
    /* USER CODE END WHILE */
    MX_USB_HOST_Process();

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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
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
#ifdef USE_FULL_ASSERT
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
