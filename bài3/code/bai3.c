#include "stm32f10x.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_pwr.h"
#include "stm32f10x_bkp.h"
#include "stm32f10x_rtc.h"
#include "misc.h"
#include <stdio.h>

/* ------------ Function prototypes ------------ */
void UART1_Init(uint32_t baudrate);
void UART1_SendString(char* str);
void RCC_Config(void);
void RTC_Config(void);
void RTC_Set_Alarm(uint8_t sec_delay);
void Enter_Standby_Mode(void);

/* ==================== MAIN ==================== */
int main(void)
{
    RCC_Config();
    UART1_Init(115200);
    PWR_BackupAccessCmd(ENABLE);

    if (PWR_GetFlagStatus(PWR_FLAG_SB) != RESET) // Neu vua thuc day tu Standby
    {
        PWR_ClearFlag(PWR_FLAG_SB);
        UART1_SendString("MCU vua thuc day tu che do Standby\r\n");
    }
    else
    {
        RTC_Config();
        UART1_SendString("MCU khoi dong lan dau, RTC da cau hinh\r\n");
    }

    while (1)
    {
        // --------- ACTIVE (10 giay) ---------
        UART1_SendString("Trang thai: DANG ACTIVE trong 10 giay\r\n");

        uint32_t start = RTC_GetCounter();
        while ((RTC_GetCounter() - start) < 10)
        {
            // Co the thuc hien tac vu khac o day (VD: gui du lieu UART)
        }

        // --------- STANDBY (10 giay) ---------
        UART1_SendString("Trang thai: DANG STANDBY trong 10 giay\r\n");

        RTC_Set_Alarm(10);     // Bao thuc sau 10 giay
        Enter_Standby_Mode();  // Di vao Standby

        // Khi thuc day, chuong trinh chay lai tu dau main()
    }
}

/* ==================== UART ==================== */
void UART1_Init(uint32_t baudrate)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    // TX = PA9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // RX = PA10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
}

void UART1_SendString(char* str)
{
    while (*str)
    {
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
        USART_SendData(USART1, *str++);
    }
}

/* ==================== RCC ==================== */
void RCC_Config(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);
}

/* ==================== RTC ==================== */
void RTC_Config(void)
{
    PWR_BackupAccessCmd(ENABLE);
    BKP_DeInit();

    // Bat LSI (~40kHz)
    RCC_LSICmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);

    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
    RCC_RTCCLKCmd(ENABLE);

    RTC_WaitForSynchro();
    RTC_SetPrescaler(40000 - 1); // tick moi giay
    RTC_WaitForLastTask();

    RTC_SetCounter(0);
    RTC_WaitForLastTask();
}

void RTC_Set_Alarm(uint8_t sec_delay)
{
    uint32_t current = RTC_GetCounter();
    RTC_SetAlarm(current + sec_delay);
    RTC_WaitForLastTask();

    RTC_ClearFlag(RTC_FLAG_ALR);
    RTC_ITConfig(RTC_IT_ALR, ENABLE);
    RTC_WaitForLastTask();

    // Cau hinh dau ra RTC Alarm de danh thuc Standby
    BKP_TamperPinCmd(DISABLE);
    BKP_RTCOutputConfig(BKP_RTCOutputSource_Alarm);

    // Xoa co danh thuc
    PWR_ClearFlag(PWR_FLAG_WU);
}

/* ==================== STANDBY ==================== */
void Enter_Standby_Mode(void)
{
    RTC_ClearFlag(RTC_FLAG_ALR);
    PWR_ClearFlag(PWR_FLAG_WU);
    PWR_EnterSTANDBYMode(); // MCU vao Standby
}
