
#ifndef DSP_Amplifier_API_H
#define DSP_Amplifier_API_H

#include "GPIO/GPIO.h"

#ifdef	__cplusplus
extern "C" {
#endif

#define MAX_NUM_OF_DSP_AMP_SW      4
#define MAX_INPUT_CHANNELS         16   /* Analog 1-8 + Digital 9-16 */
#define MAX_ZONES                  8    /* Zone 1-8 */
#define MAX_OUTPUT_CHANNELS        10   /* Output 1-8 + PreOut 9-10 */

/* Power State 定義 */
typedef enum {
    DSP_POWER_OFF = 0,    /* Standby 狀態 */
    DSP_POWER_ON  = 1     /* 運行狀態 */
} DSP_PowerState;

/* Input Mode 定義 */
typedef enum {
    INPUT_MODE_MONO   = 1,
    INPUT_MODE_STEREO = 2
} DSP_InputMode;

typedef struct
{
	uint8_t index;
	uint8_t volume;
}DSP_Amplifier_Status;

/* Input Channel 狀態 */
typedef struct {
    uint8_t channel;          /* Channel index: 0-15 */
    DSP_InputMode mode;       /* MONO or STEREO */
    double trim_dB;           /* -24 ~ +6 dB */
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
} DSP_InputChannelStatus;

/* Zone 狀態 */
typedef struct {
    uint8_t zone;             /* Zone index: 0-7 */
    uint8_t mode;             /* 1=MONO, 2=STEREO */
    uint8_t volume;           /* 0-100 */
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
    uint16_t inputSels;       /* Input 選擇 bitmask (bit 0-15) */
    uint16_t outputSels;      /* Output 選擇 bitmask (bit 0-9) */
} DSP_ZoneStatus;

/* EQ Shape 定義 */
typedef enum {
    EQ_SHAPE_PEAKING   = 0,
    EQ_SHAPE_LOWSHELF  = 1,
    EQ_SHAPE_HIGHSHELF = 2,
    EQ_SHAPE_LOWPASS   = 3,
    EQ_SHAPE_HIGHPASS  = 4
} DSP_EQShape;

/* Filter Shape 定義 */
typedef enum {
    FILTER_BUTTERWORTH   = 0,
    FILTER_LINKWITZ_RILEY = 1
} DSP_FilterShape;

/* Filter Order 定義 */
typedef enum {
    FILTER_ORDER_2ND = 2,
    FILTER_ORDER_4TH = 4
} DSP_FilterOrder;

/* EQ Band 狀態 */
typedef struct {
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
    DSP_EQShape type;         /* EQ type */
    double freq;              /* Frequency (Hz) */
    double gain;              /* Gain (dB) */
    double q;                 /* Q factor (0.1~8) */
} DSP_EQBandStatus;

/* Filter 狀態 (HighPass/LowPass) */
typedef struct {
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
    double freq;              /* Cutoff frequency (Hz) */
    DSP_FilterOrder order;    /* 2nd or 4th order */
    DSP_FilterShape shape;    /* Butterworth or Linkwitz-Riley */
} DSP_FilterStatus;

/* Limiter 狀態 */
typedef struct {
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
    double threshold_dB;      /* Threshold (0 ~ -24 dB) */
} DSP_LimiterStatus;

/* Output Channel 狀態 */
#define MAX_EQ_BANDS 5
typedef struct {
    uint8_t channel;          /* Channel index: 0-9 */
    uint8_t mode;             /* 1=MONO, 2=STEREO */
    uint8_t enabled;          /* 0=Disabled, 1=Enabled */
    double trim_dB;           /* -12 ~ +12 dB */
    uint8_t delay_ms;         /* 0 ~ 30 ms */
    uint8_t polarity;         /* 0=Normal, 1=Inverted */
    uint8_t pinkNoise;        /* 0=Off, 1=On */
    DSP_LimiterStatus limiter;
    DSP_FilterStatus highpass;
    DSP_FilterStatus lowpass;
    DSP_EQBandStatus eq[MAX_EQ_BANDS];
} DSP_OutputStatus;

/* 系統狀態 */
typedef struct {
    DSP_PowerState power;     /* 電源狀態 */
} DSP_SystemStatus;

extern DSP_Amplifier_Status All_Amplifier_Status[];
extern DSP_SystemStatus g_SystemStatus;
extern DSP_InputChannelStatus g_InputChannels[];
extern DSP_ZoneStatus g_Zones[];
extern DSP_OutputStatus g_Outputs[];

extern void DSP_Amplifier_Init(void);

extern int DSP_Amplifier_Set_Zone_Volume(uint8_t index, uint8_t volume);

/* Power 控制 API */
extern int DSP_Amplifier_Set_Power(DSP_PowerState state);
extern DSP_PowerState DSP_Amplifier_Get_Power(void);

/* Input 控制 API */
extern int DSP_Amplifier_Set_Input(uint8_t channel, DSP_InputMode mode, double trim_dB, uint8_t enabled);
extern const DSP_InputChannelStatus* DSP_Amplifier_Get_Input(uint8_t channel);
extern int DSP_Amplifier_Get_All_Inputs(DSP_InputChannelStatus* out_channels, uint8_t max_count);

/* Zone 控制 API */
extern int DSP_Amplifier_Set_Zone(uint8_t zone, uint8_t mode, uint8_t volume, uint8_t enabled, uint16_t inputSels, uint16_t outputSels);
extern const DSP_ZoneStatus* DSP_Amplifier_Get_Zone(uint8_t zone);
extern int DSP_Amplifier_Get_All_Zones(DSP_ZoneStatus* out_zones, uint8_t max_count);

/* Output 控制 API */
extern const DSP_OutputStatus* DSP_Amplifier_Get_Output(uint8_t channel);
extern int DSP_Amplifier_Get_All_Outputs(DSP_OutputStatus* out_outputs, uint8_t max_count);

/* Output 基礎參數 API */
extern int DSP_Amplifier_Set_Output_Enable(uint8_t channel, uint8_t mode, uint8_t enabled);
extern int DSP_Amplifier_Set_Output_Trim(uint8_t channel, uint8_t mode, double trim_dB);
extern int DSP_Amplifier_Set_Output_Delay(uint8_t channel, uint8_t mode, uint8_t delay_ms);
extern int DSP_Amplifier_Set_Output_Polarity(uint8_t channel, uint8_t mode, uint8_t polarity);
extern int DSP_Amplifier_Set_Output_PinkNoise(uint8_t channel, uint8_t mode, uint8_t enabled);
extern int DSP_Amplifier_Set_Output_Limiter(uint8_t channel, uint8_t mode, uint8_t enabled, double threshold_dB);

/* Output 濾波器 API */
extern int DSP_Amplifier_Set_Output_HighPass(uint8_t channel, uint8_t mode, uint8_t enabled, double freq, uint8_t order, uint8_t shape);
extern int DSP_Amplifier_Set_Output_LowPass(uint8_t channel, uint8_t mode, uint8_t enabled, double freq, uint8_t order, uint8_t shape);

/* Output EQ API */
extern int DSP_Amplifier_Set_Output_EQ(uint8_t channel, uint8_t mode, uint8_t eq_index, uint8_t enabled, uint8_t type, double freq, double gain, double q);

/* Phase 5: 20ms Job Timer API */
extern int DSP_Job_Timer_Start(void);
extern int DSP_Job_Timer_Stop(void);

//---------------------------------------------------------------------------------------------------------
// Phase 6: 設定持久化
//---------------------------------------------------------------------------------------------------------

/* Flash 儲存位置定義 - 使用 Sector 7 (Flash 最後一個 Sector)
 *
 * Flash 配置 (使用預設 Linker Script):
 *   Sector 0-6: 0x08000000 - 0x080DFFFF (896KB) - 程式碼
 *   Sector 7:   0x080E0000 - 0x080FFFFF (128KB) - 設定儲存區 ← 這裡
 */
#define DSP_SETTINGS_FLASH_ADDR     0x080E0000UL  /* Sector 7 起始地址 */
#define DSP_SETTINGS_FLASH_SIZE     0x00020000UL  /* 128 KB */
#define DSP_SETTINGS_FLASH_SECTOR   7             /* Sector 編號 */

/* 設定檔 Magic Number 和版本號 - 用於驗證設定有效性 */
#define DSP_SETTINGS_MAGIC          0x44535031UL  /* "DSP1" */
#define DSP_SETTINGS_VERSION        1

/* 完整設定結構 - 包含所有 DSP 狀態 */
typedef struct {
    uint32_t magic;                                   /* Magic number for validation */
    uint32_t version;                                 /* Settings version */
    uint32_t crc32;                                   /* CRC32 checksum */
    DSP_SystemStatus system;                          /* Power state */
    DSP_InputChannelStatus inputs[MAX_INPUT_CHANNELS]; /* 16 input channels */
    DSP_ZoneStatus zones[MAX_ZONES];                  /* 8 zones */
    DSP_OutputStatus outputs[MAX_OUTPUT_CHANNELS];    /* 10 output channels */
    uint8_t reserved[64];                             /* Reserved for future use */
} DSP_Settings;

/* 設定持久化 API */
extern int DSP_Settings_Save(void);
extern int DSP_Settings_Load(void);
extern int DSP_Settings_Reset(void);
extern int DSP_Settings_IsValid(void);

#ifdef  __cplusplus
}
#endif // __cplusplus

#endif //DSP_Amplifier_API_H