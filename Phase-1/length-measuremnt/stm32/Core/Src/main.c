#include "main.h"
#include <stdio.h>
#include <string.h>

/* ================= HANDLES ================= */
UART_HandleTypeDef huart2;
TIM_HandleTypeDef htim3;

/* ================= CONFIG ================= */
#define ENCODER_PPR        360
#define EFFECTIVE_PPR      (ENCODER_PPR * 4)
#define WHEEL_MM           154.0f

/* ================= GLOBAL ================= */
char uart_buffer[100];
int32_t total_count = 0;
int16_t last_cnt = 0;

/* ================= PROTOTYPES ================= */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM3_Init(void);

/* ================= FLOAT PRINT ================= */
void UART_PrintFloat(float val)
{
    int i = (int)val;
    int f = (int)((val - i) * 10);
    if (f < 0) f = -f;

    sprintf(uart_buffer, "%d.%d", i, f);
    HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);
}

/* ================= MAIN ================= */
int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_USART2_UART_Init();
    MX_TIM3_Init();

    /* 🔥 START ENCODER */
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);

    HAL_UART_Transmit(&huart2,
        (uint8_t*)"=== ENCODER WORKING ===\r\n",
        26, HAL_MAX_DELAY);

    while (1)
    {
        int16_t now = __HAL_TIM_GET_COUNTER(&htim3);

        int16_t diff = now - last_cnt;
        last_cnt = now;

        total_count += diff;

        if (total_count < 0)
            total_count = 0;

        float length_mm = (total_count * WHEEL_MM) / EFFECTIVE_PPR;
        float length_cm = length_mm / 10.0f;

        HAL_UART_Transmit(&huart2, (uint8_t*)"Len: ", 5, HAL_MAX_DELAY);
        UART_PrintFloat(length_cm);
        HAL_UART_Transmit(&huart2, (uint8_t*)" cm\r\n", 5, HAL_MAX_DELAY);

        HAL_Delay(200);
    }
}

/* ================= TIM3 ENCODER ================= */
static void MX_TIM3_Init(void)
{
    TIM_Encoder_InitTypeDef sConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    __HAL_RCC_TIM3_CLK_ENABLE();

    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 0;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 65535;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;


    sConfig.EncoderMode = TIM_ENCODERMODE_TI12;

    sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
    sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC1Filter = 10;

    sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
    sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC2Filter = 10;

    HAL_TIM_Encoder_Init(&htim3, &sConfig);

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig);
}

/* ================= GPIO ================= */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;   // IMPORTANT
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/* ================= UART ================= */
static void MX_USART2_UART_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Mode = UART_MODE_TX_RX;

    HAL_UART_Init(&huart2);
}

/* ================= CLOCK ================= */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef o = {0};
    RCC_ClkInitTypeDef c = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    o.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    o.HSIState = RCC_HSI_ON;
    HAL_RCC_OscConfig(&o);

    c.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK;
    c.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;

    HAL_RCC_ClockConfig(&c, FLASH_LATENCY_0);
}
