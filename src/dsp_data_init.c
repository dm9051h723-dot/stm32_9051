/**
 * @file dsp_data_init.c
 * @brief DSP 資料初始化 - 從 Flash 複製到 DTCMRAM
 *
 * 這個檔案提供 DSP 資料複製功能，在 main() 執行前將 big_data_section
 * 從 Flash (LMA) 複製到 DTCMRAM (VMA)。
 *
 * 記憶體配置:
 *   - big_data_section VMA: DTCMRAM (0x20000000)
 *   - big_data_section LMA: FLASH
 *   - 資料大小: ~104KB (DSP 初始化參數)
 */

#include <stdint.h>
#include <string.h>

/* Linker script 定義的符號 */
extern uint32_t _siDspData;  /* LMA: Flash 中的起始位址 */
extern uint32_t _sDspData;   /* VMA: DTCMRAM 中的起始位址 */
extern uint32_t _eDspData;   /* VMA: DTCMRAM 中的結束位址 */

/**
 * @brief 將 DSP 資料從 Flash 複製到 DTCMRAM
 *
 * 使用 constructor 屬性確保在 main() 之前執行
 * 優先順序 101 確保在標準 C 庫初始化之後執行
 */
__attribute__((constructor(101)))
void DSP_Data_Init(void)
{
    uint32_t *src = &_siDspData;
    uint32_t *dst = &_sDspData;
    uint32_t *end = &_eDspData;

    /* 從 Flash 複製到 DTCMRAM */
    while (dst < end) {
        *dst++ = *src++;
    }
}
