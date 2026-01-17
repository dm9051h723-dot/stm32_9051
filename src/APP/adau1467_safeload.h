#ifndef ADAU1467_SAFELOAD_H
#define ADAU1467_SAFELOAD_H

#include "stm32h7xx_hal.h"
#include "stm32h7xx.h"

#ifdef _ADAU1467_C_
	#define ADAU_EXEC
#else
    #define ADAU_EXEC extern
#endif

#define DSP_SPI_CS_Pin GPIO_PIN_4
#define DSP_SPI_CS_GPIO_Port GPIOA
#define DSP_SPI_SCK_Pin GPIO_PIN_13
#define DSP_SPI_SCK_GPIO_Port GPIOB
#define DSP_SPI_MISO_Pin GPIO_PIN_14
#define DSP_SPI_MISO_GPIO_Port GPIOB
#define DSP_SPI_MOSI_Pin GPIO_PIN_15
#define DSP_SPI_MOSI_GPIO_Port GPIOB

// Public API
ADAU_EXEC void DSP_Init(void);
ADAU_EXEC int DSP_SafeloadWrite(uint16_t target_addr, uint32_t *words_be32, uint8_t word_count);
ADAU_EXEC void DSP_SafeloadWriteBiquad(float *coeffs, uint32_t targetAddress);
ADAU_EXEC void DSP_WriteBlockC8(uint8_t devaddr, uint16_t address, /*const*/ uint8_t *data, uint32_t len);
ADAU_EXEC void DSP_WriteBytes(uint8_t devaddr,uint16_t address, uint8_t *data, size_t len);
ADAU_EXEC void DSP_WriteDelay(uint8_t devAddress, int unused, int length, uint8_t pData[]) ;
ADAU_EXEC inline void be32(uint32_t v, uint8_t out[4]);
ADAU_EXEC inline uint32_t float_to_8p24(float x);
ADAU_EXEC int32_t float_to_8_24(float value);

#endif // ADAU1467_SAFELOAD_H
