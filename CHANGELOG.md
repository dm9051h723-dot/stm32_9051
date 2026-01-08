# Changelog

## [2026-01-09] - 記憶體配置優化

### 變更摘要
依照客戶需求重新配置 STM32H723 記憶體，將 DSP 資料放置於 DTCMRAM。

### 客戶需求
```
MEMORY {
  ITCMRAM (xrw) : ORIGIN = 0x00000000, LENGTH = 64K
  DTCMRAM (xrw) : ORIGIN = 0x20000000, LENGTH = 128K   (放置 DSP)
  FLASH    (rx) : ORIGIN = 0x08000000, LENGTH = 1024K  (1/8 已縮小)
  RAM_D1  (xrw) : ORIGIN = 0x24000000, LENGTH = 320K   (放置 Web)
  RAM_D2  (xrw) : ORIGIN = 0x30000000, LENGTH = 32K
  RAM_D3  (xrw) : ORIGIN = 0x38000000, LENGTH = 16K
}
```

### 新增檔案

#### STM32H723ZGT_CUSTOM.ld
自訂 Linker Script，主要變更：
- FLASH 長度設為 896K (1024K - 128K)，保留 Sector 7 (128K) 作為設定儲存區
- 新增 `.big_data_section` 區段，VMA 在 DTCMRAM，LMA 在 FLASH
- 定義 `_siDspData`, `_sDspData`, `_eDspData` 符號供初始化使用

#### src/dsp_data_init.c
DSP 資料初始化程式：
- 使用 `__attribute__((constructor(101)))` 確保在 `main()` 之前執行
- 將 DSP 資料 (~104KB) 從 Flash 複製到 DTCMRAM
- 包含 ADAU1467 DSP 初始化資料：
  - DM1_DATA_Data_IC_1 (~70KB)
  - Program_Data_IC_1 (~30KB)
  - Param_Data_IC_1 (~6KB)

### 修改檔案

#### platformio.ini
- 新增 `board_build.ldscript = STM32H723ZGT_CUSTOM.ld` 使用自訂 Linker Script
- 新增 `-Wl,-Map,.pio/build/stm32h723zg/firmware.map` 產生 Map 檔案便於除錯
- 更新記憶體配置註解

### 技術細節

#### 記憶體配置結果
| 區域 | 位址 | 大小 | 用途 |
|------|------|------|------|
| DTCMRAM | 0x20000000 | 128K | DSP 資料 (big_data_section ~104KB) |
| RAM_D1 | 0x24000000 | 320K | Web 資料 (RTOS/LWIP Heap, 變數) |
| FLASH | 0x08000000 | 896K | 程式碼 (Sector 0-6) |
| Sector 7 | 0x080E0000 | 128K | 設定儲存區 (保留) |

#### DSP 資料載入流程
1. 編譯時：DSP 資料存放於 Flash (LMA)
2. 開機時：`DSP_Data_Init()` 自動將資料從 Flash 複製到 DTCMRAM (VMA)
3. 執行時：程式透過 DTCMRAM 位址存取 DSP 資料

### 編譯結果
```
RAM:   [==========]  99.5% (used 326632 bytes from 327680 bytes)
Flash: [===       ]  32.9% (used 302196 bytes from 917504 bytes)
```

### 放棄的方案
開發過程中曾嘗試建立自訂 startup 檔案，但因與 CMSIS 框架的 startup 檔案衝突產生多重定義錯誤，改用 C constructor 屬性實現初始化功能，自訂 startup 相關檔案已全部移除。
