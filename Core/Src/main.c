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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdbool.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct
{
	GPIO_TypeDef*port;
	uint16_t pin;

} INPUT_PI;
/*typedef struct
{
	GPIO_TypeDef*port;
	uint16_t pin;

} INPUT_LIMIT_BUTTON;*/
typedef struct
{
	GPIO_TypeDef*port;
	uint16_t pin;
	
}INPUT_SENSOR;
typedef struct
{
    uint8_t out_put_sensor_pre;
    uint8_t out_put_sensor_now;
    uint8_t out_put_final;
    bool    flag_sensor_pull_down;
    uint32_t time_flag;
} SENSOR_FIX_T;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


// cho nay khai bao input tu pi
INPUT_PI in_fr_pi_gpio[3] ={
	{GPIOA,GPIO_PIN_0},
	{GPIOA,GPIO_PIN_1},
	{GPIOA,GPIO_PIN_2}
};
uint8_t in_fr_pi[3];


/*INPUT_LIMIT_BUTTON in_fr_lm_bn_gpio[4]=
{
{GPIOA,GPIO_PIN_3},
{GPIOA,GPIO_PIN_4},
{GPIOA,GPIO_PIN_5},
{GPIOA,GPIO_PIN_6},

};
uint8_t in_fr_lm_bn[4];*/

INPUT_SENSOR in_fr_sensor_gpio[2]=
{
{GPIOB,GPIO_PIN_1},
{GPIOB,GPIO_PIN_10},

};
SENSOR_FIX_T sta_sensor[2] =
{
    {.out_put_sensor_pre = 1, .out_put_sensor_now = 1, .out_put_final = 1, .flag_sensor_pull_down = false, .time_flag = 0},
    {.out_put_sensor_pre = 1, .out_put_sensor_now = 1, .out_put_final = 1, .flag_sensor_pull_down = false, .time_flag = 0}
};

uint8_t in_fr_sensor[2];
//cho nay xu li tren stm
bool object = false;
uint8_t type = 0 ;
uint8_t relay_state = 1;
uint8_t ss0;
uint8_t ss1;

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void read_input_fr_pi()
{
	for(int i=0;i<3;i++)
	{
		in_fr_pi[i]= HAL_GPIO_ReadPin(in_fr_pi_gpio[i].port,in_fr_pi_gpio[i].pin);
		
	}
}


/*void read_limit_button() // chan trc le sau
{
for(int i=0;i<4;i++)
	{
	in_fr_lm_bn[i]=HAL_GPIO_ReadPin(in_fr_lm_bn_gpio[i].port,in_fr_lm_bn_gpio[i].pin);
	}
}*/
uint8_t fix_noise_sensor(SENSOR_FIX_T *st, uint8_t sensor_sta)
{
    st->out_put_sensor_now = sensor_sta;

    // nếu có thay đổi -> bắt đầu debounce
    if(st->out_put_sensor_pre != st->out_put_sensor_now)
    {
        st->out_put_sensor_pre = st->out_put_sensor_now;
        st->flag_sensor_pull_down = true;
        st->time_flag = HAL_GetTick();
    }

    // nếu giữ ổn định đủ 100ms -> chốt output
    if(st->flag_sensor_pull_down &&
       (HAL_GetTick() - st->time_flag >= 50))
    {
        st->out_put_final = st->out_put_sensor_pre;
        st->flag_sensor_pull_down = false;
    }

    return st->out_put_final;
}


void read_sensor()
{
for(int i=0;i<2;i++)
	{
	in_fr_sensor[i]=HAL_GPIO_ReadPin(in_fr_sensor_gpio[i].port,in_fr_sensor_gpio[i].pin);
	}
	ss0=fix_noise_sensor(&sta_sensor[0], in_fr_sensor[0]);
	ss1 = fix_noise_sensor(&sta_sensor[1], in_fr_sensor[1]);
	
}
	

void servo_init()
{
	 HAL_TIM_Base_Start(&htim1);
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);

}
uint32_t ccr;
void servo_write(uint32_t channel,uint8_t pwm)

{
	ccr=(((uint32_t)pwm*1000)/180)+1000;
__HAL_TIM_SET_COMPARE(&htim1,channel,ccr);
}
bool servo1_state = false;
bool servo2_state  = false;

void servo1_active()
{ 
	/*static uint8_t step=0;

	if(step ==0)
	{
		read_limit_button();
		while(in_fr_lm_bn[1]!=1)
		{servo_write(TIM_CHANNEL_1,0);
		read_limit_button();
		}
		step=1;
	}
	if(step==1)
	{ 		read_limit_button();
		while(in_fr_lm_bn[0]!=1)
		{servo_write(TIM_CHANNEL_1,180);
		read_limit_button();}
		step =2 ;
	}
	if(step==2)
	{
	servo_write(TIM_CHANNEL_1,90);
		read_limit_button();
	servo1_state = false; 
		step=0;
	}
*/
	servo_write(TIM_CHANNEL_1,0);
	HAL_Delay(3000);
	servo_write(TIM_CHANNEL_1,180);
	HAL_Delay(3000);
	servo_write(TIM_CHANNEL_1,90);
	servo1_state = false; 
};
void servo2_active()
{ 
	/*static uint8_t step=0;
	
	read_limit_button();
	if(step ==0)
	{
		while(in_fr_lm_bn[3]!=1)
		{servo_write(TIM_CHANNEL_2,0);
		read_limit_button();}
		step=1;
	}
	
	if(step==1)
	{	
		while(in_fr_lm_bn[2]!=1)
		{servo_write(TIM_CHANNEL_2,180);
		read_limit_button();}
		step =2 ;
	}
	if(step==2)
	{		read_limit_button();
	servo_write(TIM_CHANNEL_2,90);
	servo2_state = false; 
	step=0;
	}
	*/
		servo_write(TIM_CHANNEL_2,0);
	HAL_Delay(3000);
	servo_write(TIM_CHANNEL_2,180);
	HAL_Delay(3000);
 servo_write(TIM_CHANNEL_2,90);
	servo2_state = false; 
};
void control_relay()
{	
if(relay_state==1)
HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14,1);
else
HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14,0);
}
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
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
servo_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	/*c�i n�y ch?y ngon 
	read_sensor();
		read_limit_button();
if(in_fr_sensor[0] == 0)
{
	if(!servo1_state)
	{servo1_state= true;}
}
if(servo1_state)
{servo1_active();} */

		control_relay();
		if(!object)
		{
			read_input_fr_pi();
			if(in_fr_pi[0]==0 && in_fr_pi[1]==0 && in_fr_pi[2]==0)
			{
				
				type=0;
			}
			
				else if((in_fr_pi[0]==1 && in_fr_pi[1]==0 && in_fr_pi[2]==0))
				{
					type =1;
				
				}
				else if(in_fr_pi[0]==0 && in_fr_pi[1]==1 && in_fr_pi[2]==0)
				{
					type = 2;
				}
				else if(in_fr_pi[0]==0 && in_fr_pi[1]==0 && in_fr_pi[2]==1)
				{
					type = 3;
				}
			}
		
		if(type !=0)
		{
		object=true;
		}
		read_sensor();
		if(ss0==0)
		{
			if(type==1)
			{
				relay_state=0;
				control_relay();
				
				if(!servo1_state)
				{servo1_state= true;}
				if(servo1_state)
				{servo1_active();}
				relay_state=1;
				control_relay();
				object=false;
			}
		
		}
		else if(ss1==0)
		{
			if(type==2)
			{
				relay_state=0;
				control_relay();
				
				if(!servo2_state)
				{servo2_state= true;}
				if(servo2_state)
				{servo2_active();}
				relay_state=1;
				control_relay();
				object=false;
			}
			else 
			{
				object=false;
			}
		}
		
		/*read_limit_button();
		if(in_fr_lm_bn[3]==1)
		{servo_write(TIM_CHANNEL_2,180);}
		else if(in_fr_lm_bn[3]==0)
		{servo_write(TIM_CHANNEL_2,90);}*/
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 71;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 19999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 1500;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC14 */
  GPIO_InitStruct.Pin = GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA0 PA1 PA2 PA3
                           PA4 PA5 PA6 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB1 PB10 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
