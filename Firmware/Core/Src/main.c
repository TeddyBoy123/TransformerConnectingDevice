/* USER CODE BEGIN Header */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
uint16_t analogRead(void);
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim14;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

int Trig_Delay = 100; // initial value
int Trig_Time  = 200;

#define btnRIGHT  0
#define btnUP     1
#define btnDOWN   2
#define btnLEFT   3
#define btnSELECT 4
#define btnNONE   5
#define btnRS	  6



typedef enum {
    STANDBY = 0,
	SELECTION,
	ARMED,
	PROBLEM
} SystemState;


//Flags
volatile SystemState system_state = STANDBY;
SystemState last_state = PROBLEM;   // invalid initial value
int lcd_key     = 0;
int adc_key_in  = 0;

volatile uint32_t rst_last_tick = 0;
volatile int signal_detected = 0;
volatile int delay_done = 0;
volatile int time_done = 0;
volatile int delay_timer_started = 0;
volatile int time_timer_started = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM14_Init(void);
/* USER CODE BEGIN PFP */
int read_LCD_buttons(void);
void LCD_Standby_Transition(void);
void LCD_Selection_Transition(void);
void LCD_Armed_Transition(void);
void Trigger_Transition(void);
void Trigger(void);
void selectState(void);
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
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */

  system_state = STANDBY;
  initLCD();
  LCD_Standby_Transition();




  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while(1){

	  while(1)
	  {
	      if(system_state != last_state)
	      {
	          switch(system_state)
	          {
	              case STANDBY:
	                  LCD_Standby_Transition();
	                  break;

	              case SELECTION:
	                  LCD_Selection_Transition();
	                  break;

	              case ARMED:
	                  LCD_Armed_Transition();
	                  break;
	          }

	          last_state = system_state;


	      }

	      switch(system_state)
	      {
	          case SELECTION:
	              selectState();
	              break;

	          case ARMED:
	        	  Trigger();
	              break;

	          default:
	              break;
	      }

	  }

  }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.LowPowerAutoPowerOff = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.SamplingTimeCommon1 = ADC_SAMPLETIME_1CYCLE_5;
  hadc1.Init.SamplingTimeCommon2 = ADC_SAMPLETIME_1CYCLE_5;
  hadc1.Init.OversamplingMode = DISABLE;
  hadc1.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_10;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 159;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */
  	HAL_NVIC_SetPriority(TIM3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);


  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM14 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM14_Init(void)
{

  /* USER CODE BEGIN TIM14_Init 0 */

  /* USER CODE END TIM14_Init 0 */

  /* USER CODE BEGIN TIM14_Init 1 */

  /* USER CODE END TIM14_Init 1 */
  htim14.Instance = TIM14;
  htim14.Init.Prescaler = 159;
  htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim14.Init.Period = 65535;
  htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM14_Init 2 */
	HAL_NVIC_SetPriority(TIM14_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM14_IRQn);

  /* USER CODE END TIM14_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */
  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */
  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_7B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */
  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, D4_Pin|D5_Pin|EN_Pin|RK_Pin
                          |D6_Pin|D7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Trigg_Output_GPIO_Port, Trigg_Output_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : RST_Pin */
  GPIO_InitStruct.Pin = RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(RST_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : T_NRST_Pin */
  GPIO_InitStruct.Pin = T_NRST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(T_NRST_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : D4_Pin D5_Pin EN_Pin RK_Pin
                           D6_Pin D7_Pin */
  GPIO_InitStruct.Pin = D4_Pin|D5_Pin|EN_Pin|RK_Pin
                          |D6_Pin|D7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : Trigg_Input_Pin */
  GPIO_InitStruct.Pin = Trigg_Input_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(Trigg_Input_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD3_Pin */
  GPIO_InitStruct.Pin = LD3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD3_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Trigg_Output_Pin */
  GPIO_InitStruct.Pin = Trigg_Output_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Trigg_Output_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void LCD_Select_Update(void)
{
    static int last_delay = -1;
    static int last_time  = -1;

    if(last_delay == Trig_Delay && last_time == Trig_Time && (system_state != last_state))
        return; // nothing changed → no update

    last_delay = Trig_Delay;
    last_time  = Trig_Time;

    char line1[16];
    char line2[16];

    int delay_int = Trig_Delay / 10;
    int delay_dec = Trig_Delay % 10;

    int time_int  = Trig_Time / 10;
    int time_dec  = Trig_Time % 10;

    snprintf(line1, sizeof(line1),
             "Delay:%d.%1d ms",
             delay_int, delay_dec);

    snprintf(line2, sizeof(line2),
             "Time :%d.%1d ms",
             time_int, time_dec);


    setCursor(0,0);
    writeLCD(line1);

    setCursor(0,1);
    writeLCD(line2);
}


void LCD_Standby_Transition(void){
	clearLCD();
	setCursor(0,0);
	writeLCD("Transformer Connector");
	setCursor(0,1);
	writeLCD("Press RST to Select");
	HAL_Delay(1000);
}


void LCD_Selection_Transition(void){
	clearLCD();
	setCursor(0,0);
	writeLCD("Press UP/DOWN for Delay");
	setCursor(0,1);
	writeLCD("Press LEFT/RIGHT for Time");
	HAL_Delay(1000);
	clearLCD();
	LCD_Select_Update();

}


void LCD_Armed_Transition(void)
{
    char line1[17];
    char line2[17];

    snprintf(line1, sizeof(line1), "Connector Armed");

    snprintf(line2, sizeof(line2),
             "D:%1d.%02dms T:%1d.%02dms",
             Trig_Delay / 10,
             (Trig_Delay % 10),
             Trig_Time / 10,
             (Trig_Time % 10));

    setCursor(0,0);
    writeLCD(line1);

    setCursor(0,1);
    writeLCD(line2);
}


void Trigger_Transition(void){
	clearLCD();
	setCursor(0,0);
	writeLCD("Fired");
	setCursor(0,1);
	writeLCD("Press RST again to connect");
	HAL_Delay(1000);
}


void selectState(void){

lcd_key = read_LCD_buttons();  // read the buttons

	  setCursor(0,1);

	     switch (lcd_key)               // depending on which button was pushed, we perform an action
	     {
	       case btnRIGHT:
	         {
	        Trig_Delay += 1;
	         break;
	         }
	       case btnLEFT:
	         {
	        Trig_Delay -= 1;
	         break;
	         }
	       case btnUP:
	         {
	        Trig_Time += 10;
	         break;
	         }
	       case btnDOWN:
	         {
	        Trig_Time -= 10;
	         break;
	         }
	       case btnSELECT:
	         {
	       system_state = ARMED;
	       LCD_Armed_Transition();

	         break;
	         }
	         case btnNONE:
	         {
	         }
	     }
	     // Optional limits
	     if(Trig_Delay < 1) Trig_Delay = 1;
	     if(Trig_Time < 1) Trig_Time = 1;
	     if(Trig_Delay > 200) Trig_Delay = 200;
	     if(Trig_Time > 2000) Trig_Time = 2000;


	     LCD_Select_Update();

  }

uint16_t analogRead(void)
{
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

    return HAL_ADC_GetValue(&hadc1);   // 0..1023
}
// read the buttons

int read_LCD_buttons()
{

 adc_key_in = analogRead();      // read the value from the sensor
 // my buttons when read are centered at these valies: 0, 144, 329, 504, 741
 // we add approx 50 to those values and check to see if we are close
 // For V1.1 us this threshold
 if (adc_key_in > 4000) return btnNONE;
 if (adc_key_in < 150)   return btnRIGHT;
 if (adc_key_in < 1000)  return btnUP;
 if (adc_key_in < 1800)  return btnDOWN;
 if (adc_key_in < 2650)  return btnLEFT;
 if (adc_key_in < 3500)  return btnSELECT;
 return btnNONE;  // when all others fail, return this...
}


void Trigger(void){

	  if(!signal_detected) return;


	  if(signal_detected && !delay_done & !delay_timer_started){
		  delay_timer_started = 1;


		  __HAL_TIM_DISABLE(&htim3);
		  __HAL_TIM_SET_COUNTER(&htim3, 0);
		  __HAL_TIM_SET_AUTORELOAD(&htim3, Trig_Delay - 1);
		  __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);

		  HAL_TIM_Base_Start_IT(&htim3);
	  }

	  if(!delay_done) return;

	  if(delay_done && !time_done & !time_timer_started){
		  time_timer_started = 1;
		  HAL_TIM_Base_Stop(&htim3);


		  __HAL_TIM_DISABLE(&htim14);
		  __HAL_TIM_SET_COUNTER(&htim14, 0);
		  __HAL_TIM_SET_AUTORELOAD(&htim14, Trig_Time - 1);
		  __HAL_TIM_CLEAR_FLAG(&htim14, TIM_FLAG_UPDATE);

		  HAL_TIM_Base_Start_IT(&htim14);



		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, SET);
		  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, SET);
	  }

	 if(!time_done) return;

	 HAL_TIM_Base_Stop(&htim14);
	 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, RESET);
	 HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, RESET);

	  //turn off the clocks
	  signal_detected = 0;
	  delay_done = 0;
	  time_done = 0;
	  delay_timer_started = 0;
	  time_timer_started = 0;
	  system_state = STANDBY;
	  Trigger_Transition();
	return;
}


void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == RST_Pin)
    {
        uint32_t now = HAL_GetTick();

        // Ignore edges within 50 ms
        if(now - rst_last_tick < 50)
            return;

        rst_last_tick = now;

        if(system_state == STANDBY)
        {
            system_state = SELECTION;
            return;
        }

        if(system_state == SELECTION)
        {
            system_state = STANDBY;
            return;
        }

        if(system_state == ARMED)
        {
            system_state = STANDBY;
            return;
        }
    }

    if(GPIO_Pin == Trigg_Input_Pin)
    {
        signal_detected = 1;
    }
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
	if (htim == &htim3)
	{
	    delay_done = 1;
	}

	if (htim == &htim14)
	{
	    time_done = 1;
	}

}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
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
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
