/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32F446 + HX711 CALIBRATION WITH USER ENTERED WEIGHT
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ================= UART ================= */
UART_HandleTypeDef huart2;

/* ================= HX711 PINS ================= */
#define HX711_DT_PORT GPIOB
#define HX711_DT_PIN  GPIO_PIN_6

#define HX711_SCK_PORT GPIOA
#define HX711_SCK_PIN  GPIO_PIN_1

/* ================= PARAMETERS ================= */
#define WARMUP_MS 30000
#define DEAD_ZONE 80

/* ================= GLOBALS ================= */
long raw_zero = 0;
long hx711_offset = 0;
long cal_factor_int = 1;   // counts per gram
uint8_t calibrated = 0;

/* ================= FUNCTION PROTOTYPES ================= */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

/* ================= MICROSECOND DELAY ================= */
void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (HAL_RCC_GetHCLKFreq() / 1000000);
    while ((DWT->CYCCNT - start) < ticks);
}

/* ================= HX711 RAW READ ================= */
long HX711_ReadRaw(void)
{
    long data = 0;

    while (HAL_GPIO_ReadPin(HX711_DT_PORT, HX711_DT_PIN));

    for (int i = 0; i < 24; i++)
    {
        HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_SET);
        delay_us(5);
        data <<= 1;
        HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
        delay_us(5);

        if (HAL_GPIO_ReadPin(HX711_DT_PORT, HX711_DT_PIN))
            data++;
    }

    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_SET);
    delay_us(5);
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
    delay_us(5);

    if (data & 0x800000)
        data |= 0xFF000000;

    return data;
}

/* ================= AVERAGE READ ================= */
long HX711_ReadAverage(uint8_t samples)
{
    long sum = 0;
    for (int i = 0; i < samples; i++)
    {
        sum += HX711_ReadRaw();
        HAL_Delay(10);
    }
    return sum / samples;
}

/* ================= UART PRINTF ================= */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

/* ================= READ INTEGER FROM SERIAL ================= */
long readIntFromSerial(void)
{
    char buf[20];
    uint8_t c;
    int idx = 0;

    memset(buf, 0, sizeof(buf));

    while (1)
    {
        HAL_UART_Receive(&huart2, &c, 1, HAL_MAX_DELAY);
        HAL_UART_Transmit(&huart2, &c, 1, HAL_MAX_DELAY); // echo

        if (c == '\r' || c == '\n')
        {
            if (idx == 0) continue;
            buf[idx] = '\0';
            return atol(buf);
        }

        if (c >= '0' && c <= '9')
        {
            if (idx < sizeof(buf) - 1)
                buf[idx++] = c;
        }
    }
}

/* ================= MAIN ================= */
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART2_UART_Init();

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    printf("\r\nHX711 STM32 CALIBRATION MODE (ENTER WEIGHT)\r\n");
    printf("Warming up... wait 30 seconds\r\n");

    HAL_Delay(WARMUP_MS);

    printf("Send 'z' for ZERO (no load)\r\n");
    printf("Send 'w' to calibrate with known weight\r\n");

    while (1)
    {
        uint8_t cmd;

        if (HAL_UART_Receive(&huart2, &cmd, 1, 10) == HAL_OK)
        {
            if (cmd == 'z')
            {
                raw_zero = HX711_ReadAverage(50);
                hx711_offset = raw_zero;
                printf("\r\nZERO captured: %ld\r\n", raw_zero);
            }

            if (cmd == 'w')
            {
                printf("\r\nEnter known weight in grams (eg: 1600): ");
                long known_weight_g = readIntFromSerial();

                long raw_load = HX711_ReadAverage(50);
                cal_factor_int = (raw_load - raw_zero) / known_weight_g;
                calibrated = 1;

                printf("\r\nKnown weight: %ld g\r\n", known_weight_g);
                printf("LOAD raw: %ld\r\n", raw_load);
                printf("Calibration DONE ✔\r\n");
            }
        }

        long raw = HX711_ReadAverage(20);
        long net = raw - hx711_offset;

        if (net > -DEAD_ZONE && net < DEAD_ZONE)
            net = 0;

        long weight_g = calibrated ? (net / cal_factor_int) : 0;
        if (weight_g < 0) weight_g = 0;

        printf("Raw:%ld Net:%ld Weight:%ld g\r\n",
               raw, net, weight_g);

        HAL_Delay(500);
    }
}

/* ================= CLOCK ================= */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                               | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}

/* ================= UART ================= */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);
}

/* ================= GPIO ================= */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* ================= ERROR ================= */
void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}

