//*******************************************************
// Copyright (c) MLRS project
// GPL3
// https://www.gnu.org/licenses/gpl-3.0.de.html
// OlliW @ www.olliw.eu
//*******************************************************
// hal
//*******************************************************

//-------------------------------------------------------
// TX "gcs tail" on ST NUCLEO-WL55JC1 (MB1389, high band 865-928 MHz), STM32WL55JC run as WLE5JC on its CM4
// pairs with "drone tail" (power_board U26), based on tx-hal-WioE5-Mini-wle5jc.h
//-------------------------------------------------------
// serial (MAVLink to the GCS): PA2/PA3 = ST-LINK V3 virtual COM port (UART2 AF7 on the same pins as LPUART1)
// RF switch (ST BSP stm32wlxx_nucleo_radio.c): CTRL3 PC3, CTRL1 PC4, CTRL2 PC5
//   RX = C3 1, C1 1, C2 0 ; TX HP = C3 1, C1 0, C2 1 ; off = all 0
// TCXO on the Nucleo, powered from PB0-VDD_TCXO -> SX126x default 1.8 V
// LEDs (BSP): LED1 blue PB15, LED2 green PB9, LED3 red PB11, active high; button B1 PA0 to GND

#define DEVICE_HAS_COM_ON_SERIAL // serial (MAVLink) or com (CLI) on the VCP, com = hold B1 during power up
#define DEVICE_HAS_NO_DEBUG


//-- Timers, Timing, EEPROM, and such stuff

#define DELAY_USE_DWT

#define EE_START_PAGE             120 // 256 kB flash, 2 kB page

#define MICROS_TIMx               TIM16
#define MICROS_TIM_NAMEPREFIX     TIM16_


//-- UARTS
// UARTB = serial port
// com (CLI) shares UARTB, selected at power up

#define UARTB_USE_UART2_PA2PA3 // serial, = ST-LINK VCP
#define UARTB_BAUD                TX_SERIAL_BAUDRATE
#define UARTB_USE_TX
#define UARTB_TXBUFSIZE           TX_SERIAL_TXBUFSIZE
#define UARTB_USE_TX_ISR
#define UARTB_USE_RX
#define UARTB_RXBUFSIZE           TX_SERIAL_RXBUFSIZE


//-- SX12xx & SPI

#define SPI_USE_SUBGHZSPI
#define SPI_USE_CLOCKSPEED_12MHZ

#define SX_BUSY                   0 // busy is provided by subghz, we need to define a dummy to fool sx126x_driver lib
#define SX_HAS_NO_RESET           // SubGHz has no reset, reset is done by spi_init()

#define SX_RF_CTRL1               IO_PC4
#define SX_RF_CTRL2               IO_PC5
#define SX_RF_CTRL3               IO_PC3

#define SX_DIO_EXTI_IRQn          SUBGHZ_Radio_IRQn
#define SX_DIO_EXTI_IRQHandler    SUBGHZ_Radio_IRQHandler
//#define SX_DIO_EXTI_IRQ_PRIORITY    11

void sx_init_gpio(void)
{
    gpio_init(SX_RF_CTRL1, IO_MODE_OUTPUT_PP_LOW, IO_SPEED_VERYFAST);
    gpio_init(SX_RF_CTRL2, IO_MODE_OUTPUT_PP_LOW, IO_SPEED_VERYFAST);
    gpio_init(SX_RF_CTRL3, IO_MODE_OUTPUT_PP_LOW, IO_SPEED_VERYFAST);
}

bool sx_busy_read(void)
{
    return subghz_is_busy();
}

void sx_amp_transmit(void)
{
    gpio_high(SX_RF_CTRL3);
    gpio_low(SX_RF_CTRL1);
    gpio_high(SX_RF_CTRL2);
}

void sx_amp_receive(void)
{
    gpio_high(SX_RF_CTRL3);
    gpio_low(SX_RF_CTRL2);
    gpio_high(SX_RF_CTRL1);
}

void sx_dio_init_exti_isroff(void)
{
    // there is no EXTI_LINE_44 interrupt flag

    NVIC_SetPriority(SX_DIO_EXTI_IRQn, SX_DIO_EXTI_IRQ_PRIORITY);
    //NVIC_EnableIRQ(SX_DIO_EXTI_IRQn);
}

void sx_dio_enable_exti_isr(void)
{
    // there is no EXTI_LINE_44 interrupt flag

    NVIC_EnableIRQ(SX_DIO_EXTI_IRQn);
}

void sx_dio_exti_isr_clearflag(void)
{
    // there is no EXTI_LINE_44 interrupt flag
}


//-- Button

#define BUTTON                    IO_PA0

void button_init(void)
{
    gpio_init(BUTTON, IO_MODE_INPUT_PU, IO_SPEED_DEFAULT);
}

bool button_pressed(void)
{
    return gpio_read_activelow(BUTTON);
}


//-- Serial or Com Switch
// use com if BUTTON (B1) is pressed during power up, else use serial
// BUTTON becomes bind button later on

bool ser_or_com_init(void) // return true if is_serial
{
    gpio_init(BUTTON, IO_MODE_INPUT_PU, IO_SPEED_DEFAULT);
    uint8_t cnt = 0;
    for (uint8_t i = 0; i < 16; i++) {
        if (gpio_read_activelow(BUTTON)) cnt++;
    }
    return !(cnt > 8);
}


//-- LEDs

#define LED_GREEN                 IO_PB9
#define LED_RED                   IO_PB11

void leds_init(void)
{
    gpio_init(LED_GREEN, IO_MODE_OUTPUT_PP_LOW, IO_SPEED_DEFAULT);
    gpio_init(LED_RED, IO_MODE_OUTPUT_PP_LOW, IO_SPEED_DEFAULT);
}

void led_green_off(void) { gpio_low(LED_GREEN); }
void led_green_on(void) { gpio_high(LED_GREEN); }
void led_green_toggle(void) { gpio_toggle(LED_GREEN); }

void led_red_off(void) { gpio_low(LED_RED); }
void led_red_on(void) { gpio_high(LED_RED); }
void led_red_toggle(void) { gpio_toggle(LED_RED); }


//-- POWER

#define POWER_PA_NONE_SX126X
#include "../hal-power-pa.h"


//-- TEST

uint32_t porta[] = {
    LL_GPIO_PIN_0, LL_GPIO_PIN_2, LL_GPIO_PIN_3,
};

uint32_t portb[] = {
    LL_GPIO_PIN_9, LL_GPIO_PIN_11,
};

uint32_t portc[] = {
    LL_GPIO_PIN_3, LL_GPIO_PIN_4, LL_GPIO_PIN_5,
};
