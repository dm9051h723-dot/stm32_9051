
#ifndef SPI_MASTER_PIN_H
#define SPI_MASTER_PIN_H

#include "GPIO/GPIO.h"

#ifdef DEVICE_RTL8710AF
#define SPI0_MASTER_CS0_PIN	                   hwGPIO_Pin_C0
#define SPI0_MASTER_CS_PIN	                   SPI0_MASTER_CS0_PIN
#define SPI0_MASTER_MOSI_PIN	               hwGPIO_Pin_C2
#define SPI0_MASTER_MISO_PIN	               hwGPIO_Pin_C3
#define SPI0_MASTER_SCLK_PIN	               hwGPIO_Pin_C1

const hwGPIO_Pin SPI_CS_Pins[] = {SPI0_MASTER_CS_PIN};
const hwGPIO_Pin SPI_MOSI_Pins[] = {SPI0_MASTER_MOSI_PIN};
const hwGPIO_Pin SPI_MISO_Pins[] = {SPI0_MASTER_MISO_PIN};
const hwGPIO_Pin SPI_SCLK_Pins[] = {SPI0_MASTER_SCLK_PIN};
#endif //DEVICE_RTL8710AF

#ifdef DEVICE_RTL8195AM
#define SPI0_MASTER_CS0_PIN		               hwGPIO_Pin_C0
#define SPI0_MASTER_CS1_PIN		               hwGPIO_Pin_C4
#define SPI0_MASTER_CS2_PIN		               hwGPIO_Pin_C5
#define SPI0_MASTER_CS_PIN	                   SPI0_MASTER_CS0_PIN
#define SPI0_MASTER_MOSI_PIN	               hwGPIO_Pin_C2
#define SPI0_MASTER_MISO_PIN	               hwGPIO_Pin_C3
#define SPI0_MASTER_SCLK_PIN	               hwGPIO_Pin_C1

#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_A4
#define SPI1_MASTER_MOSI_PIN	               hwGPIO_Pin_A1
#define SPI1_MASTER_MISO_PIN	               hwGPIO_Pin_A0
#define SPI1_MASTER_SCLK_PIN	               hwGPIO_Pin_A2

const hwGPIO_Pin SPI_CS_Pins[] = {SPI0_MASTER_CS_PIN, SPI1_MASTER_CS_PIN};
const hwGPIO_Pin SPI_MOSI_Pins[] = {SPI0_MASTER_MOSI_PIN, SPI1_MASTER_MOSI_PIN};
const hwGPIO_Pin SPI_MISO_Pins[] = {SPI0_MASTER_MISO_PIN, SPI1_MASTER_MISO_PIN};
const hwGPIO_Pin SPI_SCLK_Pins[] = {SPI0_MASTER_SCLK_PIN, SPI1_MASTER_SCLK_PIN};
#endif //DEVICE_RTL8195AM

#ifdef STM32F207xx
#ifndef CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_A7
#else //CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_B5
#endif //CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_MISO_PIN_ALT
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_A6
#else //CONFIG_SPI0_MASTER_MISO_PIN_ALT
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_B4
#endif //CONFIG_SPI0_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_A5
#else //CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_B3
#endif //CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_CS_PIN_ALT
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_A4
#else //CONFIG_SPI0_MASTER_CS_PIN_ALT
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_A15
#endif //CONFIG_SPI0_MASTER_CS_PIN_ALT

#ifndef CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_B15
#else //CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_C3
#endif //CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_MISO_PIN_ALT
#define SPI1_MASTER_MISO_PIN		           hwGPIO_Pin_B14
#else //CONFIG_SPI1_MASTER_MISO_PIN_ALT
#define SPI1_MASTER_MISO_PIN		           hwGPIO_Pin_C2
#endif //CONFIG_SPI1_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B10
#else //CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B13
#endif //CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_CS_PIN_ALT
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B9
#else //CONFIG_SPI1_MASTER_CS_PIN_ALT
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B12
#endif //CONFIG_SPI1_MASTER_CS_PIN_ALT

#ifndef CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_B5
#else //CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_C12
#endif //CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_MISO_PIN_ALT
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_B4
#else //CONFIG_SPI2_MASTER_MISO_PIN_ALT
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_C11
#endif //CONFIG_SPI2_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_B3
#else //CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_C10
#endif //CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_CS_PIN_ALT
#define SPI2_MASTER_CS_PIN		               hwGPIO_Pin_A4
#else //CONFIG_SPI2_MASTER_CS_PIN_ALT
#define SPI2_MASTER_CS_PIN		               hwGPIO_Pin_A15
#endif //CONFIG_SPI2_MASTER_CS_PIN_ALT

const hwGPIO_Pin SPI_CS_Pins[]   = {SPI0_MASTER_CS_PIN, SPI1_MASTER_CS_PIN, SPI2_MASTER_CS_PIN};
const hwGPIO_Pin SPI_MOSI_Pins[] = {SPI0_MASTER_MOSI_PIN, SPI1_MASTER_MOSI_PIN, SPI2_MASTER_MOSI_PIN};
const hwGPIO_Pin SPI_MISO_Pins[] = {SPI0_MASTER_MISO_PIN, SPI1_MASTER_MISO_PIN, SPI2_MASTER_MISO_PIN};
const hwGPIO_Pin SPI_SCLK_Pins[] = {SPI0_MASTER_SCLK_PIN, SPI1_MASTER_SCLK_PIN, SPI2_MASTER_CS_PIN};
#endif //STM32F207xx

#ifdef STM32F767xx
#ifndef CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_A7
#else //CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_B5
#endif //CONFIG_SPI0_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_MISO_PIN_ALT
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_A6
#else //CONFIG_SPI0_MASTER_MISO_PIN_ALT
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_B4
#endif //CONFIG_SPI0_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_A5
#else //CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_B3
#endif //CONFIG_SPI0_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI0_MASTER_CS_PIN_ALT
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_A4
#else //CONFIG_SPI0_MASTER_CS_PIN_ALT
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_A15
#endif //CONFIG_SPI0_MASTER_CS_PIN_ALT

#ifndef CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_B15
#else //CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_C3
#endif //CONFIG_SPI1_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_MISO_PIN_ALT
#define SPI1_MASTER_MISO_PIN		           hwGPIO_Pin_B14
#else //CONFIG_SPI1_MASTER_MISO_PIN_ALT
#define SPI1_MASTER_MISO_PIN		           hwGPIO_Pin_C2
#endif //CONFIG_SPI1_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B10
#else //CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B13
#endif //CONFIG_SPI1_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI1_MASTER_CS_PIN_ALT
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B9
#else //CONFIG_SPI1_MASTER_CS_PIN_ALT
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B12
#endif //CONFIG_SPI1_MASTER_CS_PIN_ALT

#ifndef CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_B5
#else //CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_C12
#endif //CONFIG_SPI2_MASTER_MOSI_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_MISO_PIN_ALT
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_B4
#else //CONFIG_SPI2_MASTER_MISO_PIN_ALT
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_C11
#endif //CONFIG_SPI2_MASTER_MISO_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_B3
#else //CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_C10
#endif //CONFIG_SPI2_MASTER_SCLK_PIN_ALT
#ifndef CONFIG_SPI2_MASTER_CS_PIN_ALT
#define SPI2_MASTER_CS_PIN		               hwGPIO_Pin_A4
#else //CONFIG_SPI2_MASTER_CS_PIN_ALT
#define SPI2_MASTER_CS_PIN		               hwGPIO_Pin_A15
#endif //CONFIG_SPI2_MASTER_CS_PIN_ALT

const hwGPIO_Pin SPI_CS_Pins[]   = {SPI0_MASTER_CS_PIN, SPI1_MASTER_CS_PIN, SPI2_MASTER_CS_PIN};
const hwGPIO_Pin SPI_MOSI_Pins[] = {SPI0_MASTER_MOSI_PIN, SPI1_MASTER_MOSI_PIN, SPI2_MASTER_MOSI_PIN};
const hwGPIO_Pin SPI_MISO_Pins[] = {SPI0_MASTER_MISO_PIN, SPI1_MASTER_MISO_PIN, SPI2_MASTER_MISO_PIN};
const hwGPIO_Pin SPI_SCLK_Pins[] = {SPI0_MASTER_SCLK_PIN, SPI1_MASTER_SCLK_PIN, SPI2_MASTER_CS_PIN};
#endif //STM32F767xx

#ifdef STM32H7xx

#if defined(CONFIG_SPI0_MASTER_MOSI_PIN_ALT0)
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_B5
#elif defined(CONFIG_SPI0_MASTER_MOSI_PIN_ALT1)
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_D7
#else
#define SPI0_MASTER_MOSI_PIN		           hwGPIO_Pin_A7
#endif
#if defined(CONFIG_SPI0_MASTER_MISO_PIN_ALT0)
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_B4
#elif defined(CONFIG_SPI0_MASTER_MISO_PIN_ALT1)
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_G9
#else
#define SPI0_MASTER_MISO_PIN		           hwGPIO_Pin_A6
#endif
#if defined(CONFIG_SPI0_MASTER_SCLK_PIN_ALT0)
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_B3
#elif defined(CONFIG_SPI0_MASTER_SCLK_PIN_ALT1)
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_G11
#else
#define SPI0_MASTER_SCLK_PIN		           hwGPIO_Pin_A5
#endif
#if defined(CONFIG_SPI0_MASTER_CS_PIN_ALT0)
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_A15
#elif defined(CONFIG_SPI0_MASTER_CS_PIN_ALT1)
#define SPI0_MASTER_CS_PIN		               hwGPIO_Pin_G10
#else
#define SPI0_MASTER_CS_PIN   		           hwGPIO_Pin_A4
#endif

#if defined(CONFIG_SPI1_MASTER_MOSI_PIN_ALT)
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_C1
#else
#define SPI1_MASTER_MOSI_PIN		           hwGPIO_Pin_B15
#endif
#define SPI1_MASTER_MISO_PIN		           hwGPIO_Pin_B14
#if defined(CONFIG_SPI1_MASTER_SCLK_PIN_ALT0)
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_A9
#elif defined(CONFIG_SPI1_MASTER_SCLK_PIN_ALT1)
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_A12
#elif defined(CONFIG_SPI1_MASTER_SCLK_PIN_ALT2)
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B10
#elif defined(CONFIG_SPI1_MASTER_SCLK_PIN_ALT3)
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_D3
#else
#define SPI1_MASTER_SCLK_PIN		           hwGPIO_Pin_B13
#endif
#if defined(CONFIG_SPI1_MASTER_CS_PIN_ALT0)
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_A11
#elif defined(CONFIG_SPI1_MASTER_CS_PIN_ALT1)
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B4
#elif defined(CONFIG_SPI1_MASTER_CS_PIN_ALT2)
#define SPI1_MASTER_CS_PIN		               hwGPIO_Pin_B9
#else
#define SPI1_MASTER_CS_PIN   		           hwGPIO_Pin_B12 
#endif

#if defined(CONFIG_SPI2_MASTER_MOSI_PIN_ALT0)
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_B2
#elif defined(CONFIG_SPI2_MASTER_SCLK_PIN_ALT1)
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_B5 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI2_MASTER_SCLK_PIN_ALT2)
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_D6
#else
#define SPI2_MASTER_MOSI_PIN		           hwGPIO_Pin_C12
#endif
#if defined(CONFIG_SPI2_MASTER_MISO_PIN_ALT)
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_B4 | hwGPIO_Pin_Alt_0
#else
#define SPI2_MASTER_MISO_PIN		           hwGPIO_Pin_C11
#endif
#if defined(CONFIG_SPI2_MASTER_SCLK_PIN_ALT)
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_B3 | hwGPIO_Pin_Alt_0
#else
#define SPI2_MASTER_SCLK_PIN		           hwGPIO_Pin_C10
#endif
#if defined(CONFIG_SPI2_MASTER_CS_PIN_ALT)
#define SPI2_MASTER_CS_PIN		               hwGPIO_Pin_A15 | hwGPIO_Pin_Alt_0
#else
#define SPI2_MASTER_CS_PIN   		           hwGPIO_Pin_A4 | hwGPIO_Pin_Alt_0
#endif

#if defined(CONFIG_SPI3_MASTER_MOSI_PIN_ALT)
#define SPI3_MASTER_MOSI_PIN		           hwGPIO_Pin_E6
#else
#define SPI3_MASTER_MOSI_PIN		           hwGPIO_Pin_E14
#endif
#if defined(CONFIG_SPI3_MASTER_MISO_PIN_ALT)
#define SPI3_MASTER_MISO_PIN		           hwGPIO_Pin_E15
#else
#define SPI3_MASTER_MISO_PIN		           hwGPIO_Pin_E13
#endif
#if defined(CONFIG_SPI3_MASTER_SCLK_PIN_ALT)
#define SPI3_MASTER_SCLK_PIN		           hwGPIO_Pin_E2
#else
#define SPI3_MASTER_SCLK_PIN		           hwGPIO_Pin_E12
#endif
#if defined(CONFIG_SPI3_MASTER_CS_PIN_ALT)
#define SPI3_MASTER_CS_PIN   		           hwGPIO_Pin_E4
#else
#define SPI3_MASTER_CS_PIN		               hwGPIO_Pin_E11
#endif

#if defined(CONFIG_SPI4_MASTER_MOSI_PIN_ALT0)
#define SPI4_MASTER_MOSI_PIN		           hwGPIO_Pin_F11
#else
#define SPI4_MASTER_MOSI_PIN		           hwGPIO_Pin_F9
#endif
#define SPI4_MASTER_MISO_PIN		           hwGPIO_Pin_F8
#define SPI4_MASTER_SCLK_PIN		           hwGPIO_Pin_F7
#define SPI4_MASTER_CS_PIN		               hwGPIO_Pin_F6

#if defined(CONFIG_SPI5_MASTER_MOSI_PIN_ALT0)
#define SPI5_MASTER_MOSI_PIN		           hwGPIO_Pin_A7 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_MOSI_PIN_ALT1)
#define SPI5_MASTER_MOSI_PIN		           hwGPIO_Pin_B5 | hwGPIO_Pin_Alt_0
#else
#define SPI5_MASTER_MOSI_PIN		           hwGPIO_Pin_G14
#endif
#if defined(CONFIG_SPI5_MASTER_MISO_PIN_ALT0)
#define SPI5_MASTER_MISO_PIN		           hwGPIO_Pin_A6 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_MOSI_PIN_ALT1)
#define SPI5_MASTER_MISO_PIN		           hwGPIO_Pin_B4 | hwGPIO_Pin_Alt_0
#else
#define SPI5_MASTER_MISO_PIN		           hwGPIO_Pin_G12
#endif
#if defined(CONFIG_SPI5_MASTER_SCLK_PIN_ALT0)
#define SPI5_MASTER_SCLK_PIN		           hwGPIO_Pin_A5 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_SCLK_PIN_ALT1)
#define SPI5_MASTER_SCLK_PIN		           hwGPIO_Pin_B3 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_SCLK_PIN_ALT2)
#define SPI5_MASTER_SCLK_PIN		           hwGPIO_Pin_C12
#else
#define SPI5_MASTER_SCLK_PIN		           hwGPIO_Pin_G13
#endif
#if defined(CONFIG_SPI5_MASTER_CS_PIN_ALT0)
#define SPI5_MASTER_CS_PIN   		           hwGPIO_Pin_A4 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_CS_PIN_ALT1)
#define SPI5_MASTER_CS_PIN   		           hwGPIO_Pin_A15 | hwGPIO_Pin_Alt_0
#elif defined(CONFIG_SPI5_MASTER_CS_PIN_ALT2)
#define SPI5_MASTER_CS_PIN   		           hwGPIO_Pin_A0
#else
#define SPI5_MASTER_CS_PIN		               hwGPIO_Pin_G8
#endif

const hwGPIO_Pin SPI_CS_Pins[]   = {SPI0_MASTER_CS_PIN, SPI1_MASTER_CS_PIN, SPI2_MASTER_CS_PIN, SPI3_MASTER_CS_PIN, SPI4_MASTER_CS_PIN, SPI5_MASTER_CS_PIN};
const hwGPIO_Pin SPI_MOSI_Pins[] = {SPI0_MASTER_MOSI_PIN, SPI1_MASTER_MOSI_PIN, SPI2_MASTER_MOSI_PIN, SPI3_MASTER_MOSI_PIN, SPI4_MASTER_MOSI_PIN, SPI5_MASTER_MOSI_PIN};
const hwGPIO_Pin SPI_MISO_Pins[] = {SPI0_MASTER_MISO_PIN, SPI1_MASTER_MISO_PIN, SPI2_MASTER_MISO_PIN, SPI3_MASTER_MISO_PIN, SPI4_MASTER_MISO_PIN, SPI5_MASTER_MISO_PIN};
const hwGPIO_Pin SPI_SCLK_Pins[] = {SPI0_MASTER_SCLK_PIN, SPI1_MASTER_SCLK_PIN, SPI2_MASTER_CS_PIN, SPI3_MASTER_SCLK_PIN, SPI4_MASTER_SCLK_PIN, SPI5_MASTER_CS_PIN};
#endif //STM32H7xx

//*** SPI ***

#endif //SPI_MASTER_PIN_H