#ifndef ADAU1467_SAFELOAD_H
#define ADAU1467_SAFELOAD_H

#include "main.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx.h"



#ifdef _ADAU1467_C_
	#define ADAU_EXEC
#else
    #define ADAU_EXEC extern
#endif

// Public API
ADAU_EXEC void DSP_Init(void);
ADAU_EXEC int DSP_SafeloadWrite(uint16_t target_addr, uint32_t *words_be32, uint8_t word_count);
ADAU_EXEC void DSP_SafeloadWriteBiquad(float *coeffs, uint32_t targetAddress);
ADAU_EXEC void DSP_WriteBlockC8(u8 devaddr, u16 address, /*const*/ u8 *data, u32 len);
ADAU_EXEC void DSP_WriteBytes(uint8_t devaddr,uint16_t address, uint8_t *data, size_t len);
ADAU_EXEC void DSP_WriteDelay(u8 devAddress, int unused, int length, u8 pData[]) ;
ADAU_EXEC inline void be32(uint32_t v, uint8_t out[4]);
ADAU_EXEC inline uint32_t float_to_8p24(float x);

#endif // ADAU1467_SAFELOAD_H
