/*
 * SHURIKEN Mk.I (rev 1.0) - board pin map
 * hwdojo.com - designed by Seedon D'Souza (@seedon198)
 *
 * Generated from the routed PCB netlist (EasyEDA Pro project SHURIKEN-MkI_rework, 2026-12-11).
 * The PCB is the source of truth; the EasyEDA schematic is OUT OF SYNC with it.
 *
 * MCU: ESP32-S3-MINI-1-N8 (8 MB flash, NO PSRAM). Module pin -> GPIO per Espressif datasheet Table 3-1.
 */
#pragma once

/* ---------------------------------------------------------------- ESP32-S3 GPIOs */

/* Buttons wired directly to the ESP32 (active LOW) */
#define PIN_BTN_BACK        0   /* module pin 4. Strapping pin: hold BACK + tap RESET = download mode. 10k pull-up R18 */

/* IR */
#define PIN_IR_RX           1   /* TSOP75438 output, active LOW, 38 kHz demodulated */
#define PIN_IR_TX           2   /* gate of Q4 (AO3400A) -> IR LED VSMB2943 (940 nm). HIGH = LED on. Use RMT w/ 38 kHz carrier */

/* I/O expander interrupt */
#define PIN_EXP_INT         3   /* TCA9555 INT, open-drain, active LOW, 10k pull-up R21 (IO3 is a strapping pin; harmless high) */

/* Shared RF SPI bus (all on the switched 3V3_RF rail - see EXP_RF_EN) */
#define PIN_RF_SCK          15
#define PIN_RF_MOSI         16
#define PIN_RF_MISO         17
#define PIN_CC_CS           5   /* CC1101 (sub-GHz) CSn */
#define PIN_CC_GDO0         4   /* CC1101 GDO0 */
/* CC1101 GDO2 goes to the expander (EXP_CC_GDO2) - status only, too slow for timing */
#define PIN_SX_CS           6   /* SX1262 (Seeed Wio-SX1262, LoRa) NSS */
#define PIN_SX_BUSY         7
#define PIN_SX_DIO1         8
/* SX1262 NRESET is on the expander (EXP_SX_NRST) */
#define PIN_LORA_RFSW       48  /* Wio-SX1262 module pin 1 "RF switch" control - check Seeed datasheet for polarity */
#define PIN_ST25_CS         18  /* ST25R3916 (NFC) BSS / chip select. NOTE: ST25R3916 uses SPI MODE 1 */
#define PIN_ST25_IRQ        9   /* ST25R3916 IRQ, active HIGH */
#define PIN_NRF_CS          21  /* E01-ML01SP2 (nRF24L01+) CSN */
#define PIN_NRF_CE          26  /* nRF24 CE. nRF24 IRQ is NOT connected */

/* Display: ER-TFT1.54-2, 1.54" IPS 240x240, ST7789V, own SPI bus (write-only, no MISO) */
#define PIN_LCD_SCK         12
#define PIN_LCD_MOSI        11
#define PIN_LCD_CS          10
#define PIN_LCD_DC          13
#define PIN_LCD_BL          14  /* gate of Q1, low-side backlight switch. HIGH = on. PWM via LEDC (see note on current) */
/* LCD reset is on the expander (EXP_LCD_RST) */

/* microSD (SDMMC 1-bit mode; D1..D3 only have 10k pull-ups, not routed to the ESP32) */
#define PIN_SD_CLK          33
#define PIN_SD_CMD          34
#define PIN_SD_D0           35
/* card-detect is on the expander (EXP_SD_CD) */

/* I2C (4.7k pull-ups R19/R20 to 3V3) */
#define PIN_I2C_SDA         36
#define PIN_I2C_SCL         37
#define I2C_ADDR_TCA9555    0x20  /* A0/A1/A2 all tied to GND */
#define I2C_ADDR_MAX17048   0x36  /* fuel gauge */

/* Misc outputs */
#define PIN_WS2812          38  /* 3x WS2812B-2020 (V6) chain, powered from VSYS (up to ~4.4 V) */
#define PIN_BUZZER          39  /* gate of Q2 -> passive magnetic buzzer MLT-5020, resonant ~4 kHz. Drive with LEDC PWM */

/* User GPIO header pads (each through 47R series + USBLC6 ESD to 3V3) */
#define PIN_GPIO_H1         40  /* pad TP18 (HDR_1) */
#define PIN_GPIO_H2         41  /* pad TP19 (HDR_2) */
#define PIN_GPIO_H3         42  /* pad TP20 (HDR_3) */
#define PIN_GPIO_H4         47  /* pad TP21 (HDR_4) */

/* UART0 / USB */
#define PIN_UART0_TX        43  /* pad TP12 */
#define PIN_UART0_RX        44  /* pad TP13 */
#define PIN_USB_DN          19  /* native USB (USB-Serial-JTAG / TinyUSB) on USB-C J1 */
#define PIN_USB_DP          20
/* GPIO45, GPIO46 unconnected. EN = RESET button SW5 (pad TP14). */

/* ---------------------------------------------------------------- TCA9555 @0x20 (bit numbers) */
/* Port 0 */
#define EXP_BTN_UP          0   /* P00 in, active LOW (5-way SW2) - rely on TCA9555 internal 100k pull-ups */
#define EXP_BTN_DOWN        1   /* P01 in */
#define EXP_BTN_LEFT        2   /* P02 in */
#define EXP_BTN_RIGHT       3   /* P03 in */
#define EXP_BTN_CENTER      4   /* P04 in */
#define EXP_BTN_OK          5   /* P05 in, SW4 "OK" */
#define EXP_SD_CD           6   /* P06 in, microSD card detect (switch to GND; verify polarity with/without card) */
#define EXP_SX_NRST         7   /* P07 out, SX1262 reset, active LOW */
/* Port 1 */
#define EXP_LCD_RST         8   /* P10 out, ST7789 reset, active LOW */
#define EXP_VIB_EN          9   /* P11 out, vibration motor (Q3). HIGH = on. 10k pull-down */
#define EXP_CC_BAND0        10  /* P12 out, CTRL of both PE4259 RF switches: selects CC1101 433 MHz vs 868/915 MHz filter path */
#define EXP_CC_GDO2         11  /* P13 in, CC1101 GDO2 */
#define EXP_RF_EN           12  /* P14 out, TPS22918 load switch -> 3V3_RF (CC1101, SX1262, ST25R3916, nRF24, PE4259s). HIGH = on. 10k pull-down */
#define EXP_5V_EN           13  /* P15 out, TPS61023 boost -> 5V_GPIO (pad TP10). HIGH = on. 10k pull-down */
#define EXP_CHG_N           14  /* P16 in, BQ24074 CHG, LOW = charging (also drives red LED1) */
#define EXP_PGOOD_N         15  /* P17 in, BQ24074 PGOOD, LOW = USB power present */
