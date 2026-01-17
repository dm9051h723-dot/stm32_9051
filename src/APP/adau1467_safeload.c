
#include "stm32h7xx_hal.h"
#include "stm32h7xx.h"
#include <string.h>
#include <math.h>
#include "adau1467_safeload.h"
#include "CiAmplifierPOCv02_20250902_IC_1.h"
#include "CiAmplifierPOCv02_20250902_IC_1_PARAM.h"

#include "Delay/Delay.h"
#include "UART/UART.h"

#include "NeonRTOS.h"

#define DSP_ADDR  0x00

SPI_HandleTypeDef hspi2;

/* DSP Init 進度追蹤 */
static uint32_t g_dsp_init_step = 0;
static uint32_t g_dsp_total_bytes = 0;

// Example SPI handle and SS pin

#define DSP_SS_GPIO_Port   DSP_SPI_CS_GPIO_Port
#define DSP_SS_Pin         DSP_SPI_CS_Pin

/* SPI2 init function */
void MX_SPI2_Init(void)
{
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_1LINE;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi2.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 0x0;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  hspi2.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
  hspi2.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
  hspi2.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi2.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi2.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
  hspi2.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
  hspi2.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
  hspi2.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
  hspi2.Init.IOSwap = SPI_IO_SWAP_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
      while(1);
  }
  /* USER CODE BEGIN SPI2_Init 2 */
  /* USER CODE END SPI2_Init 2 */

}

void DSP_Init(void)
{
#ifdef DSP_SKIP_INIT
    UART_Printf("[DSP] Init skipped (DSP_SKIP_INIT defined)\n");
#else
    UART_Printf("[DSP] Init starting...\n");
    UART_Printf("[DSP] Step 1/2: SPI2 Init\n");
    MX_SPI2_Init();
    UART_Printf("[DSP] Step 2/2: Downloading firmware to ADAU1467...\n");
    g_dsp_init_step = 0;
    g_dsp_total_bytes = 0;
	default_download_IC_1();
    UART_Printf("[DSP] Init complete, total %lu bytes transferred\n", g_dsp_total_bytes);
#endif
}

void DSP_Select(void) {
    HAL_GPIO_WritePin(DSP_SS_GPIO_Port, DSP_SS_Pin, GPIO_PIN_RESET);
}

void DSP_Deselect(void) {
    HAL_GPIO_WritePin(DSP_SS_GPIO_Port, DSP_SS_Pin, GPIO_PIN_SET);
}

void DSP_WriteBlockC8(uint8_t devaddr, uint16_t address, uint8_t *data, uint32_t len)
{
	uint8_t tx[3];
	uint32_t len_tmp=0;
	uint8_t* pdata_tmp;
	uint16_t cur_i=0;

	/* 追蹤大塊資料傳輸進度 */
	g_dsp_init_step++;
	g_dsp_total_bytes += len;
	if (len > 1000) {
		UART_Printf("[DSP] Writing %lu bytes to 0x%04X (step %lu)...\n", len, address, g_dsp_init_step);
	}

	tx[0] = devaddr;
    tx[1] = (address >> 8) & 0xFF;
    tx[2] = address & 0xFF;
    DSP_Select();
    HAL_SPI_Transmit(&hspi2, tx, 3, HAL_MAX_DELAY);
	//weichih note: Require consider SPI_CR2 size limit!!!!
	if(len>UINT16_MAX)
	{
		len_tmp=len;
		pdata_tmp=data;
		cur_i=0;
		do
		{
			if(len_tmp>UINT16_MAX)
			{
				HAL_SPI_Transmit(&hspi2, pdata_tmp+cur_i, UINT16_MAX, HAL_MAX_DELAY);
				len_tmp-=UINT16_MAX;
				cur_i+=UINT16_MAX;
			}	
			else
			{
				HAL_SPI_Transmit(&hspi2, pdata_tmp+cur_i, len_tmp, HAL_MAX_DELAY);
				len_tmp=0;
				//cur_i+=U16_MAX;
			}	
			
			
			
		}while(len_tmp>0);	
	}	
	else
	{
		HAL_SPI_Transmit(&hspi2, data, len, HAL_MAX_DELAY);
	}
    DSP_Deselect();
}

void DSP_WriteBytes(uint8_t devaddr,uint16_t address, uint8_t *data, size_t len) 
{
    uint8_t tx[len + 3];
	tx[0] = devaddr; 
    tx[1] = (address >> 8) & 0xFF;
    tx[2] = address & 0xFF;
    memcpy(&tx[3], data, len);
    DSP_Select();
    HAL_SPI_Transmit(&hspi2, tx, len + 3, HAL_MAX_DELAY);
    DSP_Deselect();
}

void DSP_WriteDelay(uint8_t devAddress, int unused, int length, uint8_t pData[])
{
    int delay_length = 0;    // Initialize delay length variable
    for (int i = length; i > 0; i--)
	{
        // Unpack pData to calculate the delay length as an integer
        delay_length = (delay_length << 8) + pData[i];
    }
    UART_Printf("[DSP] Delay %d ms\n", delay_length);
    NeonRTOS_Sleep(delay_length);
}


// ---- float -> 8.24 fixed point ----
inline uint32_t float_to_8p24(float x)
{
    if (x > 127.999999f) x = 127.999999f;
    if (x < -128.0f)     x = -128.0f;
    int64_t v = (int64_t)(x * (1u<<24));
    return (uint32_t)v;
}

// 浮點數轉 8.24 定點數
int32_t float_to_8_24(float value) {
    return (int32_t)(value * 16777216.0f + 0.5f);
}

// Converts float to ADAU fixed-point 5.23 format
static void FloatToFixedBytes(float value, uint8_t *bytes_out) {
    int32_t fixed = (int32_t)(value * (1 << 23));
    bytes_out[0] = (fixed >> 24) & 0xFF;
    bytes_out[1] = (fixed >> 16) & 0xFF;
    bytes_out[2] = (fixed >> 8) & 0xFF;
    bytes_out[3] = fixed & 0xFF;
}

inline void be32(uint32_t v, uint8_t out[4])
{
    out[0] = (uint8_t)((v >> 24) & 0xFF);
    out[1] = (uint8_t)((v >> 16) & 0xFF);
    out[2] = (uint8_t)((v >>  8) & 0xFF);
    out[3] = (uint8_t)( v        & 0xFF);
}


int DSP_SafeloadWrite(uint16_t target_addr, uint32_t *words_be32, uint8_t word_count)
{
    if (word_count == 0 || word_count > 5) return -1;

    Delay_uS(25);

    for (uint8_t i = 0; i < word_count; ++i) 
	{
        uint8_t buf[4];
        be32(words_be32[i], buf);
        DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_DATA_SAFELOAD0_ADDR+i, buf, 4);
    }

    {
        uint8_t addr_be[4];
        be32((uint32_t)target_addr, addr_be);
        DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_ADDRESS_SAFELOAD_ADDR, addr_be, 4);
    }

    {
        uint8_t zero[4] = {0,0,0,0};
        uint8_t cnt [4]; 

		be32((uint32_t)word_count, cnt);

    	if (target_addr >= 0x8000)
    	{
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_LOWER_ADDR, zero, 4);
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_UPPER_ADDR, cnt , 4);
        } 
		else 
		{
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_UPPER_ADDR, zero, 4);
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_LOWER_ADDR, cnt , 4);
        }
    }

    Delay_uS(25);
    return 0;
}


// Safeload write: sends 5 coefficients to target address
void DSP_SafeloadWriteBiquad(float *coeffs, uint32_t targetAddress) {
    uint8_t data[5][4];

    // Convert each coefficient
    for (int i = 0; i < 5; ++i) {
        float coeff = coeffs[i];

        // Invert a1 and a2 for SigmaStudio format
        if (i >= 3) coeff = -coeff;

        FloatToFixedBytes(coeff, data[i]);
    }

    // 1. Write safeload data to 0x6000�?x6004
    for (int i = 0; i < 5; ++i)
        DSP_WriteBytes(DSP_ADDR,0x6000 + i, data[i], 4);

    // 2. Write target address to 0x6005 (4 bytes)
    uint8_t addrBytes[4] = {
        (targetAddress >> 24) & 0xFF,
        (targetAddress >> 16) & 0xFF,
        (targetAddress >> 8) & 0xFF,
        targetAddress & 0xFF
    };
    DSP_WriteBytes(DSP_ADDR,0x6005, addrBytes, 4);

    // 3. Write number of words (5) to 0x6006
    uint8_t wordsBytes[4] = {0x00, 0x00, 0x00, 0x05};
    DSP_WriteBytes(DSP_ADDR,0x6006, wordsBytes, 4);

    // 4. Write 4 bytes of 0s to 0x6007 (upper page)
    uint8_t zero[4] = {0, 0, 0, 0};
    DSP_WriteBytes(DSP_ADDR,0x6007, zero, 4);
}
