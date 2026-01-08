#include "main.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx.h"
#include <string.h>
#include <math.h>
#include "adau1467_safeload.h"
#include "delay.h"
#include "CiAmplifierPOCv02_20250902_IC_1.h"
#include "CiAmplifierPOCv02_20250902_IC_1_PARAM.h"

#define DSP_ADDR  0x00

// Example SPI handle and SS pin
extern SPI_HandleTypeDef hspi2;
#define DSP_SS_GPIO_Port   DSP_SPI_CS_GPIO_Port
#define DSP_SS_Pin         DSP_SPI_CS_Pin

void DSP_Init(void)
{
	default_download_IC_1();
}

void DSP_Select(void) {
    HAL_GPIO_WritePin(DSP_SS_GPIO_Port, DSP_SS_Pin, GPIO_PIN_RESET);
}

void DSP_Deselect(void) {
    HAL_GPIO_WritePin(DSP_SS_GPIO_Port, DSP_SS_Pin, GPIO_PIN_SET);
}

void DSP_WriteBlockC8(u8 devaddr, u16 address, u8 *data, u32 len)
{
	uint8_t tx[3];
	u32 len_tmp=0;
	u8* pdata_tmp;
	u16 cur_i=0;
	
	tx[0] = devaddr; 
    tx[1] = (address >> 8) & 0xFF;
    tx[2] = address & 0xFF;
    DSP_Select();
    HAL_SPI_Transmit(&hspi2, tx, 3, HAL_MAX_DELAY);
	//weichih note: Require consider SPI_CR2 size limit!!!!
	if(len>U16_MAX)
	{
		len_tmp=len;
		pdata_tmp=data;
		cur_i=0;
		do
		{
			if(len_tmp>U16_MAX)
			{
				HAL_SPI_Transmit(&hspi2, pdata_tmp+cur_i, U16_MAX, HAL_MAX_DELAY);
				len_tmp-=U16_MAX;
				cur_i+=U16_MAX;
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

void DSP_WriteDelay(u8 devAddress, int unused, int length, u8 pData[]) 
{
    int delay_length = 0;    // Initialize delay length variable
    for (int i = length; i > 0; i--) 
	{
        // Unpack pData to calculate the delay length as an integer
        delay_length = (delay_length << 8) + pData[i];
    }
    Delay_Ms(delay_length);    // Delay this processor (not the DSP) by the appropriate time
}


// ---- float -> 8.24 fixed point ----
inline uint32_t float_to_8p24(float x)
{
    if (x > 127.999999f) x = 127.999999f;
    if (x < -128.0f)     x = -128.0f;
    int64_t v = (int64_t)(x * (1u<<24));
    return (uint32_t)v;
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

    // 1) 48KHZ 需延遲>20.83us
    Delay_us(25);

    // 2)將DATA個別寫入指定的DATA ADDRESS
    for (uint8_t i = 0; i < word_count; ++i) 
	{
        uint8_t buf[4];
        be32(words_be32[i], buf);
        DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_DATA_SAFELOAD0_ADDR+i, buf, 4);
    }

    // 3) 將目標address寫入指定的SAFELOAD ADDRESS
    {
        uint8_t addr_be[4];
        be32((uint32_t)target_addr, addr_be);
        DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_ADDRESS_SAFELOAD_ADDR, addr_be, 4);
    }

    // 4) 瑙哥櫦锛堝 Lower 鎴?Upper锛屽彟涓�鍊嬪 0锛?
    {
        uint8_t zero[4] = {0,0,0,0};
        uint8_t cnt [4]; 

		be32((uint32_t)word_count, cnt);

        //if (target_on_upper_page) {
        // 判斷目標地址所在的記憶體頁面
    	// 如果 target_addr 大於等於 0x8000，則為 Page 2 (上半部記憶體)
    	if (target_addr >= 0x8000)
    	{
    		// 寫入上半部，將 LOWER 設為 0，UPPER 設為字數
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_LOWER_ADDR, zero, 4);
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_UPPER_ADDR, cnt , 4);
        } 
		else 
		{
			// 寫入下半部，將 LOWER 設為字數，UPPER 設為 0
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_UPPER_ADDR, zero, 4);
            DSP_WriteBytes(DEVICE_ADDR_IC_1,MOD_SAFELOADMODULE_NUM_SAFELOAD_LOWER_ADDR, cnt , 4);
        }
    }

    // 5) 48KHZ 需延遲>20.83us
    Delay_us(25);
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

    // 1. Write safeload data to 0x6000鈥?x6004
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
