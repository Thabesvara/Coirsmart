#include "main.h"
#include <stdio.h>
#include <string.h>

/* ================= HANDLES ================= */
UART_HandleTypeDef huart2;
I2C_HandleTypeDef hi2c1;

/* ================= HX711 ================= */
#define HX711_DT_PORT GPIOB
#define HX711_DT_PIN  GPIO_PIN_6
#define HX711_SCK_PORT GPIOA
#define HX711_SCK_PIN  GPIO_PIN_1

#define HX711_OFFSET   28314
#define CAL_FACTOR     18.492f
#define DEAD_ZONE      80

/* ================= BUTTON ================= */
#define BTN_PORT GPIOC
#define BTN_PIN  GPIO_PIN_13

/* ================= LCD ================= */
#define LCD_ADDR (0x27 << 1)

/* ================= ENCODER ================= */
#define ENCODER_PPR        360
#define EFFECTIVE_PPR      (ENCODER_PPR * 4)
#define ROLLER_DIAMETER_MM 50.0f
#define PI 3.1416f

/* ================= GLOBAL ================= */
float saved_weight_g = 0;
char uart_buffer[100];
char temp_buffer[20];

volatile int32_t encoder_count = 0;
uint8_t lastA = 0, lastB = 0;

/* 🔥 THICKNESS */
float thickness_cm = 0.8f;
uint8_t thickness_dir = 1;

/* ================= PROTOTYPES ================= */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);

void UART_SendString(char *str);
void UART_SendFloat(float value);
void LCD_PrintFloat(float value, uint8_t decimals);

/* ================= DELAY ================= */
void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (HAL_RCC_GetHCLKFreq() / 1000000);
    while ((DWT->CYCCNT - start) < ticks);
}

/* ================= HX711 ================= */
long HX711_ReadRaw(void)
{
    long data = 0;
    int timeout = 0;

    while (HAL_GPIO_ReadPin(HX711_DT_PORT, HX711_DT_PIN))
    {
        HAL_Delay(1);
        if (timeout++ > 100) return 0;
    }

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

    if (data & 0x800000)
        data |= 0xFF000000;

    return data;
}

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

/* ================= ENCODER ================= */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint8_t A = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6);
    uint8_t B = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);

    uint8_t last_state = (lastA << 1) | lastB;
    uint8_t cur_state  = (A << 1) | B;

    if ((last_state == 0b00 && cur_state == 0b01) ||
        (last_state == 0b01 && cur_state == 0b11) ||
        (last_state == 0b11 && cur_state == 0b10) ||
        (last_state == 0b10 && cur_state == 0b00))
        encoder_count++;
    else
        encoder_count--;

    lastA = A;
    lastB = B;
}

/* ================= UART ================= */
void UART_SendString(char *str)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), HAL_MAX_DELAY);
}

void UART_SendFloat(float value)
{
    int32_t i = (int32_t)value;
    int32_t d = (int32_t)((value - i) * 100);
    if (d < 0) d = -d;

    sprintf(temp_buffer, "%ld.%02ld", i, d);
    UART_SendString(temp_buffer);
}

/* ================= LCD ================= */
void LCD_Send(uint8_t data, uint8_t rs)
{
    uint8_t buf[4];
    uint8_t high = data & 0xF0;
    uint8_t low  = (data << 4) & 0xF0;

    buf[0] = high | rs | 0x08 | 0x04;
    buf[1] = high | rs | 0x08;
    buf[2] = low  | rs | 0x08 | 0x04;
    buf[3] = low  | rs | 0x08;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, buf, 4, HAL_MAX_DELAY);
}

void LCD_Command(uint8_t cmd){ LCD_Send(cmd,0); HAL_Delay(2);}
void LCD_Data(uint8_t data){ LCD_Send(data,1);}

void LCD_Init(void)
{
    HAL_Delay(50);
    LCD_Command(0x30); LCD_Command(0x30); LCD_Command(0x30);
    LCD_Command(0x20); LCD_Command(0x28);
    LCD_Command(0x0C); LCD_Command(0x06);
    LCD_Command(0x01);
}

void LCD_SetCursor(uint8_t r, uint8_t c)
{
    LCD_Command((r == 0 ? 0x80 : 0xC0) + c);
}

void LCD_Print(char *s)
{
    while (*s) LCD_Data(*s++);
}

void LCD_PrintFloat(float value, uint8_t decimals)
{
    int32_t i = (int32_t)value;
    int32_t d = (int32_t)((value - i) * 10);

    if (d < 0) d = -d;

    sprintf(temp_buffer, "%ld.%01ld", i, d);
    LCD_Print(temp_buffer);
}

/* ================= MAIN ================= */
int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_USART2_UART_Init();
    MX_I2C1_Init();

    UART_SendString("SYSTEM START\r\n");

    LCD_Init();

    lastA = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6);
    lastB = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);

    uint8_t last_btn = 1;

    while (1)
    {
        /* ===== THICKNESS SIMULATION ===== */
        if (thickness_dir)
        {
            thickness_cm += 0.02f;
            if (thickness_cm >= 1.2f) thickness_dir = 0;
        }
        else
        {
            thickness_cm -= 0.02f;
            if (thickness_cm <= 0.8f) thickness_dir = 1;
        }

        long raw = HX711_ReadAverage(10);
        long net = raw - HX711_OFFSET;

        if (net > -DEAD_ZONE && net < DEAD_ZONE) net = 0;

        float weight_g = net / CAL_FACTOR;
        if (weight_g < 0) weight_g = 0;

        uint8_t btn = HAL_GPIO_ReadPin(BTN_PORT, BTN_PIN);
        if (last_btn == 1 && btn == 0)
            saved_weight_g = weight_g;
        last_btn = btn;

        float length_mm = (encoder_count / (float)EFFECTIVE_PPR) *
                          (PI * ROLLER_DIAMETER_MM);

        /* UART */
        UART_SendString("W:");
        UART_SendFloat(weight_g);
        UART_SendString(" L:");
        UART_SendFloat(length_mm);
        UART_SendString(" T:");
        UART_SendFloat(thickness_cm);
        UART_SendString("\r\n");

        /* LCD */
        LCD_SetCursor(0,0);
        LCD_Print("W:");
        LCD_PrintFloat(weight_g,1);
        LCD_Print(" S:");
        LCD_PrintFloat(saved_weight_g,1);

        LCD_SetCursor(1,0);
        LCD_Print("L:");
        LCD_PrintFloat(length_mm,1);
        LCD_Print(" T:");
        LCD_PrintFloat(thickness_cm,1);

        HAL_Delay(500);
    }
}
/* ================= GPIO ================= */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    g.Pin = HX711_SCK_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(HX711_SCK_PORT, &g);

    g.Pin = HX711_DT_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(HX711_DT_PORT, &g);

    g.Pin = BTN_PIN;
    g.Mode = GPIO_MODE_INPUT;
    HAL_GPIO_Init(BTN_PORT, &g);

    g.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    g.Mode = GPIO_MODE_IT_RISING_FALLING;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &g);

    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/* ================= UART ================= */
static void MX_USART2_UART_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    g.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &g);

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

/* ================= I2C ================= */
static void MX_I2C1_Init(void)
{
    __HAL_RCC_I2C1_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    g.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    g.Mode = GPIO_MODE_AF_OD;
    g.Pull = GPIO_PULLUP;
    g.Alternate = GPIO_AF4_I2C1;
    HAL_GPIO_Init(GPIOB, &g);

    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 100000;
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;

    HAL_I2C_Init(&hi2c1);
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

    c.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    c.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;

    HAL_RCC_ClockConfig(&c, FLASH_LATENCY_0);
}

/* ================= IRQ ================= */
void EXTI9_5_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_6);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}
