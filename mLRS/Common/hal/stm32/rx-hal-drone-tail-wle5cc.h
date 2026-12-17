//*******************************************************
// Copyright (c) MLRS project
// GPL3
// https://www.gnu.org/licenses/gpl-3.0.de.html
// OlliW @ www.olliw.eu
//*******************************************************
// hal
//*******************************************************

//-------------------------------------------------------
// RX "drone tail" = TDRONE power_board_f2 U26 tail radio, STM32WL55CCU6 (run as WLE5CC on its CM4)
// pairs with "gcs tail"; "drone head" (U25) pairs with "gcs head"
// based on rx-hal-E77-MBLKit-wle5cc.h
//-------------------------------------------------------
// serial to the flight controller: PA2/PA3 = UART2 -> H753 UART7 (PB3 RX / PB4 TX), ArduPilot SERIAL2
// TCXO Y3 ECS-TXO-20CSMV 32 MHz on OSC_IN, powered by PB0-VDD_TCXO (1.7-3.465 V) -> SX126x default 1.8 V
// RF: RFO_HP + RFI_P/N through IC7 BGS12PN10 SPDT, CTRL = PC13 via R190 (R191 33k pull-down):
//     CTRL 0 = RF1 = TX (RFO_SW), CTRL 1 = RF2 = RX (RFI_SW)  (BGS12PN10 datasheet Table 5)
// no LEDs, no buttons, no 32.768 kHz crystal, no SWD pins brought out (PA13/PA14 open)
// reset/BOOT0 of U25/U26 are driven by the BMS (U3 PCAL6408A P0/P1)

#define DEVICE_HAS_NO_DEBUG

//-- Timers, Timing, EEPROM, and such stuff

#define DELAY_USE_DWT

#define EE_START_PAGE             120 // 256 kB flash, 2 kB page

#define MICROS_TIMx               TIM16

#define CLOCK_TIMx                TIM2
#define CLOCK_IRQn                TIM2_IRQn
#define CLOCK_IRQHandler          TIM2_IRQHandler
//#define CLOCK_IRQ_PRIORITY        10


//-- UARTS
// UARTB = serial port
// UART = output port, SBus or whatever
// UARTF = debug port

#define UARTB_USE_UART2_PA2PA3 // serial // PA2,PA3
#define UARTB_BAUD                RX_SERIAL_BAUDRATE
#define UARTB_USE_TX
#define UARTB_TXBUFSIZE           RX_SERIAL_TXBUFSIZE
#define UARTB_USE_TX_ISR
#define UARTB_USE_RX
#define UARTB_RXBUFSIZE           RX_SERIAL_RXBUFSIZE


//-- SX12xx & SPI

#define SPI_USE_SUBGHZSPI
#define SPI_USE_CLOCKSPEED_12MHZ

#define SX_BUSY                   0 // busy is provided by subghz, we need to define a dummy to fool sx126x_driver lib
#define SX_HAS_NO_RESET           // SubGHz has no reset, reset is done by spi_init()

#define SX_RF_SW_CTRL             IO_PC13 // IC7 BGS12PN10 CTRL: 0 = TX, 1 = RX

#define SX_DIO_EXTI_IRQn          SUBGHZ_Radio_IRQn
#define SX_DIO_EXTI_IRQHandler    SUBGHZ_Radio_IRQHandler
//#define SX_DIO_EXTI_IRQ_PRIORITY    11

void sx_init_gpio(void)
{
    gpio_init(SX_RF_SW_CTRL, IO_MODE_OUTPUT_PP_HIGH, IO_SPEED_VERYFAST); // start on the RX path
}

bool sx_busy_read(void)
{
    return subghz_is_busy();
}

void sx_amp_transmit(void)
{
    gpio_low(SX_RF_SW_CTRL);
}

void sx_amp_receive(void)
{
    gpio_high(SX_RF_SW_CTRL);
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


//-- Button (none on this board)

void button_init(void) {}
bool button_pressed(void) { return false; }


//-- LEDs (none on this board)

void leds_init(void) {}
void led_green_off(void) {}
void led_green_on(void) {}
void led_green_toggle(void) {}
void led_red_off(void) {}
void led_red_on(void) {}
void led_red_toggle(void) {}


//-- POWER

#define POWER_PA_NONE_SX126X
#include "../hal-power-pa.h"


//-- TEST

uint32_t porta[] = {
    LL_GPIO_PIN_2, LL_GPIO_PIN_3,
};

uint32_t portb[] = {
};

uint32_t portc[] = {
    LL_GPIO_PIN_13,
};
