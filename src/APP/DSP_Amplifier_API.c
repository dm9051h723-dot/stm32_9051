
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "NeonRTOS.h"
#include "UART/UART.h"
#include "Delay/Delay.h"
#include "SPI/SPI_Master.h"
#include "adau1467_safeload.h"

/* STM32 HAL for Flash operations */
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_flash.h"
#include "stm32h7xx_hal_flash_ex.h"

#include "DSP_Amplifier_API.h"

#include "ADAU1647.h"

/* Forward declarations for Phase 6 */
static void DSP_Settings_InitDefaults(DSP_Settings* settings);
static void DSP_Settings_CopyToState(const DSP_Settings* settings);

/*
 * DSP_LIB_SIMULATION_MODE:
 *   定義此巨集時，不呼叫實際的 DSP Library 函式，只模擬狀態變化。
 *   用於在沒有硬體的情況下測試 HTTP API。
 *   移除此定義後會呼叫實際的 lib 函式。
 *
 *   注意: 當 DSP_SKIP_INIT 啟用時 (platformio.ini)，必須同時啟用此模式，
 *         否則 DSP lib 函數會因 DSP 未初始化而回傳錯誤。
 */
#ifdef DSP_SKIP_INIT
#define DSP_LIB_SIMULATION_MODE  /* DSP_SKIP_INIT 啟用時自動啟用模擬模式 */
#endif

#ifndef DSP_LIB_SIMULATION_MODE
/* 引入 DSP Library 函式 - 實際模式 */
#include "Function.h"
#endif

DSP_Amplifier_Status All_Amplifier_Status[MAX_NUM_OF_DSP_AMP_SW];

/* 系統狀態 - 初始為 OFF */
DSP_SystemStatus g_SystemStatus = {
    .power = DSP_POWER_OFF
};

/* DSP Library 錯誤追蹤 - 用於在無硬體時保持系統穩定 */
static uint32_t g_DspErrorCount = 0;
#define DSP_MAX_CONSECUTIVE_ERRORS  5   /* 連續錯誤超過此數後停止呼叫 DSP Library */
static uint8_t g_DspLibDisabled = 0;    /* 1 = 暫時停用 DSP Library 呼叫 */

/* Input Channel 狀態 - 16 channels, 預設 Stereo, 0dB, Enabled */
DSP_InputChannelStatus g_InputChannels[MAX_INPUT_CHANNELS];

/* Zone 狀態 - 8 zones */
DSP_ZoneStatus g_Zones[MAX_ZONES];

/* Output 狀態 - 10 outputs */
DSP_OutputStatus g_Outputs[MAX_OUTPUT_CHANNELS];

void DSP_Amplifier_Init()
{
	for(uint8_t i = 0; i<MAX_NUM_OF_DSP_AMP_SW; i++)
	{
		memset(&All_Amplifier_Status[i], 0, sizeof(DSP_Amplifier_Status));
	}

    /* Phase 6: 先初始化預設值，然後嘗試從 Flash 載入設定 */
    /* 初始化 Input Channels - 預設值 */
    for(uint8_t i = 0; i < MAX_INPUT_CHANNELS; i++)
    {
        g_InputChannels[i].channel = i;
        g_InputChannels[i].mode = INPUT_MODE_STEREO;
        g_InputChannels[i].trim_dB = 0.0;
        g_InputChannels[i].enabled = 1;
    }

    /* 初始化 Zones - 預設 Stereo, 50% volume, Enabled */
    for(uint8_t i = 0; i < MAX_ZONES; i++)
    {
        g_Zones[i].zone = i;
        g_Zones[i].mode = 2;  /* STEREO */
        g_Zones[i].volume = 50;
        g_Zones[i].enabled = 1;
        g_Zones[i].inputSels = 0;
        g_Zones[i].outputSels = 0;
    }

    /* 初始化 Outputs - 預設值 */
    for(uint8_t i = 0; i < MAX_OUTPUT_CHANNELS; i++)
    {
        g_Outputs[i].channel = i;
        g_Outputs[i].mode = 2;  /* STEREO */
        g_Outputs[i].enabled = 1; /* Enabled by default */
        g_Outputs[i].trim_dB = 0.0;
        g_Outputs[i].delay_ms = 0;
        g_Outputs[i].polarity = 0;  /* Normal */
        g_Outputs[i].pinkNoise = 0; /* Off */
        g_Outputs[i].limiter.enabled = 0;
        g_Outputs[i].limiter.threshold_dB = 0.0;
        g_Outputs[i].highpass.enabled = 0;
        g_Outputs[i].highpass.freq = 80.0;
        g_Outputs[i].highpass.order = FILTER_ORDER_2ND;
        g_Outputs[i].highpass.shape = FILTER_BUTTERWORTH;
        g_Outputs[i].lowpass.enabled = 0;
        g_Outputs[i].lowpass.freq = 12000.0;
        g_Outputs[i].lowpass.order = FILTER_ORDER_2ND;
        g_Outputs[i].lowpass.shape = FILTER_BUTTERWORTH;
        for(uint8_t j = 0; j < MAX_EQ_BANDS; j++)
        {
            g_Outputs[i].eq[j].enabled = 0;
            g_Outputs[i].eq[j].type = EQ_SHAPE_PEAKING;
            g_Outputs[i].eq[j].freq = 1000.0;
            g_Outputs[i].eq[j].gain = 0.0;
            g_Outputs[i].eq[j].q = 1.0;
        }
    }

    /* 初始化時設為 Standby 狀態 */
    g_SystemStatus.power = DSP_POWER_OFF;

    /* Phase 6: 嘗試從 Flash 載入已儲存的設定 */
    UART_Printf("[DSP_API] Initializing DSP Amplifier...\n");
    DSP_Settings_Load();  /* 如果 Flash 中有有效設定則覆蓋預設值 */

	ADAU1647_Init();

    /* Phase 5: 啟動 20ms 定時任務 */
    DSP_Job_Timer_Start();

    UART_Printf("[DSP_API] DSP Amplifier initialized\n");
}

//---------------------------------------------------------------------------------------------------------

int DSP_Amplifier_Set_Zone_Volume(uint8_t index, uint8_t volume)
{
	if(index>=MAX_NUM_OF_DSP_AMP_SW)
		return -1;

	All_Amplifier_Status[index].volume = volume;
	return ADAU1647_Set_Zone_Volume((ADAU1647_Zone_Index)index, volume);
}

//---------------------------------------------------------------------------------------------------------
// Power 控制
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 設定 DSP 電源狀態
 * @param state DSP_POWER_ON 或 DSP_POWER_OFF
 * @return 0: 成功, -1: 失敗
 *
 * 注意：即使 DSP Library 呼叫失敗，仍會更新內部狀態以保持系統穩定。
 *       當連續錯誤過多時會暫時停用 DSP Library 呼叫。
 */
int DSP_Amplifier_Set_Power(DSP_PowerState state)
{
    int result = 0;

    UART_Printf("[API] >>> Set Power: %s\n", state == DSP_POWER_ON ? "ON" : "OFF");

    if (state == DSP_POWER_ON && g_SystemStatus.power == DSP_POWER_OFF)
    {
#ifdef DSP_LIB_SIMULATION_MODE
        UART_Printf("[API] --> [SIM] DspPowerOnInit()\n");
        result = 0;
#else
        if (g_DspLibDisabled)
        {
            UART_Printf("[API] --> DspPowerOnInit() SKIPPED (DSP lib disabled after errors)\n");
            result = 1;
        }
        else
        {
            UART_Printf("[API] --> DspPowerOnInit()\n");
            result = DspPowerOnInit();
            if (result != 0)
            {
                g_DspErrorCount++;
                UART_Printf("[API] !!! DSP error count: %lu\n", g_DspErrorCount);
                if (g_DspErrorCount >= DSP_MAX_CONSECUTIVE_ERRORS)
                {
                    g_DspLibDisabled = 1;
                    UART_Printf("[API] !!! DSP lib disabled after %lu consecutive errors\n", g_DspErrorCount);
                }
            }
            else
            {
                g_DspErrorCount = 0;  /* 成功時重置錯誤計數 */
            }
        }
#endif
        /* 即使 DSP Library 失敗，仍更新內部狀態以保持網頁同步 */
        g_SystemStatus.power = DSP_POWER_ON;
    }
    else if (state == DSP_POWER_OFF && g_SystemStatus.power == DSP_POWER_ON)
    {
#ifdef DSP_LIB_SIMULATION_MODE
        UART_Printf("[API] --> [SIM] DspPowerOffProcess()\n");
        result = 0;
#else
        if (g_DspLibDisabled)
        {
            UART_Printf("[API] --> DspPowerOffProcess() SKIPPED (DSP lib disabled)\n");
            result = 1;
        }
        else
        {
            UART_Printf("[API] --> DspPowerOffProcess()\n");
            result = DspPowerOffProcess();
            if (result != 0)
            {
                g_DspErrorCount++;
            }
            else
            {
                g_DspErrorCount = 0;
            }
        }
#endif
        /* 即使 DSP Library 失敗，仍更新內部狀態 */
        g_SystemStatus.power = DSP_POWER_OFF;
        /* Power OFF 時重置錯誤計數和 disabled 狀態 */
        g_DspErrorCount = 0;
        g_DspLibDisabled = 0;
    }
    else
    {
        UART_Printf("[API]     (no change, current=%s)\n",
                   g_SystemStatus.power == DSP_POWER_ON ? "ON" : "OFF");
    }

    UART_Printf("[API] <<< Power result=%d, state=%s%s\n", result,
               g_SystemStatus.power == DSP_POWER_ON ? "ON" : "OFF",
               g_DspLibDisabled ? " (DSP lib disabled)" : "");
    return result;
}

/**
 * @brief 取得目前 DSP 電源狀態
 * @return DSP_POWER_ON 或 DSP_POWER_OFF
 */
DSP_PowerState DSP_Amplifier_Get_Power(void)
{
    return g_SystemStatus.power;
}

//---------------------------------------------------------------------------------------------------------
// Input 控制
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 設定 Input Channel 參數
 * @param channel Channel index (0-15)
 * @param mode INPUT_MODE_MONO 或 INPUT_MODE_STEREO
 * @param trim_dB Trim 值 (-24 ~ +6 dB)
 * @param enabled 啟用狀態 (0=Disabled, 1=Enabled)
 * @return 0: 成功, -1: 失敗
 *
 * 注意: Stereo 模式使用奇數 channel (0, 2, 4, ...)
 *       切換 Stereo→Mono 時，需對兩個 channel 分別呼叫
 */
int DSP_Amplifier_Set_Input(uint8_t channel, DSP_InputMode mode, double trim_dB, uint8_t enabled)
{
    int result = 0;

    /* 參數驗證 */
    if (channel >= MAX_INPUT_CHANNELS)
    {
        UART_Printf("[API] >>> Set Input Ch%d - INVALID\n", channel);
        return -1;
    }

    /* Trim 範圍檢查: -24 ~ +6 dB */
    if (trim_dB < -24.0) trim_dB = -24.0;
    if (trim_dB > 6.0) trim_dB = 6.0;

    UART_Printf("[API] >>> Set Input Ch%d: mode=%d, trim=%.1fdB, en=%d\n",
               channel, mode, trim_dB, enabled);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetInputChannel(%d, %d, %.1f, %d)\n",
               channel, mode, trim_dB, enabled);
    result = 0;
#else
    if (g_DspLibDisabled)
    {
        UART_Printf("[API] --> SetInputChannel() SKIPPED (DSP lib disabled)\n");
        result = 1;
    }
    else
    {
        UART_Printf("[API] --> SetInputChannel(%d, %d, %.1f, %d)\n",
                   channel, mode, trim_dB, enabled);
        result = SetInputChannel((InputChannel_e)channel, (Mode_e)mode, trim_dB, enabled ? Enabled : Disabled);
        if (result != 0)
        {
            g_DspErrorCount++;
            if (g_DspErrorCount >= DSP_MAX_CONSECUTIVE_ERRORS)
            {
                g_DspLibDisabled = 1;
                UART_Printf("[API] !!! DSP lib disabled after %lu consecutive errors\n", g_DspErrorCount);
            }
        }
        else
        {
            g_DspErrorCount = 0;
        }
    }
#endif

    /* 即使 DSP Library 失敗，仍更新內部狀態以保持網頁同步 */
    g_InputChannels[channel].mode = mode;
    g_InputChannels[channel].trim_dB = trim_dB;
    g_InputChannels[channel].enabled = enabled;

    UART_Printf("[API] <<< Input Ch%d result=%d\n", channel, result);
    return result;
}

/**
 * @brief 取得指定 Input Channel 狀態
 * @param channel Channel index (0-15)
 * @return 指向 channel 狀態的指標，或 NULL (channel 無效)
 */
const DSP_InputChannelStatus* DSP_Amplifier_Get_Input(uint8_t channel)
{
    if (channel >= MAX_INPUT_CHANNELS)
    {
        return NULL;
    }
    return &g_InputChannels[channel];
}

/**
 * @brief 取得所有 Input Channel 狀態
 * @param out_channels 輸出緩衝區
 * @param max_count 緩衝區最大數量
 * @return 實際複製的 channel 數量
 */
int DSP_Amplifier_Get_All_Inputs(DSP_InputChannelStatus* out_channels, uint8_t max_count)
{
    if (out_channels == NULL || max_count == 0)
    {
        return 0;
    }

    uint8_t count = (max_count < MAX_INPUT_CHANNELS) ? max_count : MAX_INPUT_CHANNELS;
    memcpy(out_channels, g_InputChannels, count * sizeof(DSP_InputChannelStatus));
    return count;
}

//---------------------------------------------------------------------------------------------------------
// Zone 控制
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 設定 Zone 參數
 * @param zone Zone index (0-7)
 * @param mode 1=MONO, 2=STEREO
 * @param volume 0-100
 * @param enabled 0=Disabled, 1=Enabled
 * @param inputSels Input 選擇 bitmask (bit 0-15 對應 Input Channel 0-15)
 * @param outputSels Output 選擇 bitmask (bit 0-9 對應 Output Channel 0-9)
 * @return 0: 成功, -1: 失敗
 *
 * 注意: Stereo Zone 1 ↔ Mono Zone 1 + Zone 5 需分別設定
 */
int DSP_Amplifier_Set_Zone(uint8_t zone, uint8_t mode, uint8_t volume, uint8_t enabled, uint16_t inputSels, uint16_t outputSels)
{
    int result = 0;

    /* 參數驗證 */
    if (zone >= MAX_ZONES)
    {
        UART_Printf("[API] >>> Set Zone%d - INVALID\n", zone);
        return -1;
    }

    /* Volume 範圍檢查: 0-100 */
    if (volume > 100) volume = 100;

    /* Mode 驗證: 1=MONO, 2=STEREO */
    if (mode != 1 && mode != 2) mode = 2;

    UART_Printf("[API] >>> Set Zone%d: mode=%d, vol=%d, en=%d, in=0x%04X, out=0x%04X\n",
               zone, mode, volume, enabled, inputSels, outputSels);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetZone(%d, %d, %d, %d, 0x%04X, 0x%04X)\n",
               zone, mode, volume, enabled, inputSels, outputSels);
    result = 0;
#else
    if (g_DspLibDisabled)
    {
        UART_Printf("[API] --> SetZone() SKIPPED (DSP lib disabled)\n");
        result = 1;
    }
    else
    {
        UART_Printf("[API] --> SetZone(%d, %d, %d, %d, 0x%04X, 0x%04X)\n",
                   zone, mode, volume, enabled, inputSels, outputSels);
        result = SetZone((ZoneIndex)zone, mode, volume, enabled ? Enabled : Disabled,
                         (InputSel_e)inputSels, (OutputSel_e)outputSels);
        if (result != 0)
        {
            g_DspErrorCount++;
            if (g_DspErrorCount >= DSP_MAX_CONSECUTIVE_ERRORS)
            {
                g_DspLibDisabled = 1;
                UART_Printf("[API] !!! DSP lib disabled after %lu consecutive errors\n", g_DspErrorCount);
            }
        }
        else
        {
            g_DspErrorCount = 0;
        }
    }
#endif

    /* 即使 DSP Library 失敗，仍更新內部狀態以保持網頁同步 */
    g_Zones[zone].mode = mode;
    g_Zones[zone].volume = volume;
    g_Zones[zone].enabled = enabled;
    g_Zones[zone].inputSels = inputSels;
    g_Zones[zone].outputSels = outputSels;

    UART_Printf("[API] <<< Zone%d result=%d\n", zone, result);
    return result;
}

/**
 * @brief 取得指定 Zone 狀態
 * @param zone Zone index (0-7)
 * @return 指向 zone 狀態的指標，或 NULL (zone 無效)
 */
const DSP_ZoneStatus* DSP_Amplifier_Get_Zone(uint8_t zone)
{
    if (zone >= MAX_ZONES)
    {
        return NULL;
    }
    return &g_Zones[zone];
}

/**
 * @brief 取得所有 Zone 狀態
 * @param out_zones 輸出緩衝區
 * @param max_count 緩衝區最大數量
 * @return 實際複製的 zone 數量
 */
int DSP_Amplifier_Get_All_Zones(DSP_ZoneStatus* out_zones, uint8_t max_count)
{
    if (out_zones == NULL || max_count == 0)
    {
        return 0;
    }

    uint8_t count = (max_count < MAX_ZONES) ? max_count : MAX_ZONES;
    memcpy(out_zones, g_Zones, count * sizeof(DSP_ZoneStatus));
    return count;
}

//---------------------------------------------------------------------------------------------------------
// Output 控制
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 取得指定 Output Channel 狀態
 */
const DSP_OutputStatus* DSP_Amplifier_Get_Output(uint8_t channel)
{
    if (channel >= MAX_OUTPUT_CHANNELS)
    {
        return NULL;
    }
    return &g_Outputs[channel];
}

/**
 * @brief 取得所有 Output Channel 狀態
 */
int DSP_Amplifier_Get_All_Outputs(DSP_OutputStatus* out_outputs, uint8_t max_count)
{
    if (out_outputs == NULL || max_count == 0)
    {
        return 0;
    }
    uint8_t count = (max_count < MAX_OUTPUT_CHANNELS) ? max_count : MAX_OUTPUT_CHANNELS;
    memcpy(out_outputs, g_Outputs, count * sizeof(DSP_OutputStatus));
    return count;
}

/**
 * @brief 設定 Output Enable
 * @param channel Output channel (0-9)
 * @param mode 1=MONO, 2=STEREO
 * @param enabled 0=Disabled, 1=Enabled
 * @return 0: 成功, -1: 失敗
 */
int DSP_Amplifier_Set_Output_Enable(uint8_t channel, uint8_t mode, uint8_t enabled)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;

    UART_Printf("[API] >>> Set Output%d Enable: %s\n", channel, enabled ? "ON" : "OFF");

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputEnable(%d, %d, %d)\n", channel, enabled, mode);
#else
    UART_Printf("[API] --> SetOutputEnable(%d, %d, %d)\n", channel, enabled, mode);
    SetOutputEnable((OutputChannel_e)channel, enabled ? Enabled : Disabled, (Mode_e)mode);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].enabled = enabled ? 1 : 0;
    UART_Printf("[API] <<< Output%d Enable OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output Trim
 */
int DSP_Amplifier_Set_Output_Trim(uint8_t channel, uint8_t mode, double trim_dB)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (trim_dB < -12.0) trim_dB = -12.0;
    if (trim_dB > 12.0) trim_dB = 12.0;

    UART_Printf("[API] >>> Set Output%d Trim: %.1fdB\n", channel, trim_dB);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputTrim(%d, %d, %.1f)\n", channel, mode, trim_dB);
#else
    UART_Printf("[API] --> SetOutputTrim(%d, %d, %.1f)\n", channel, mode, trim_dB);
    SetOutputTrim((OutputChannel_e)channel, (Mode_e)mode, trim_dB);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].trim_dB = trim_dB;
    UART_Printf("[API] <<< Output%d Trim OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output Delay
 */
int DSP_Amplifier_Set_Output_Delay(uint8_t channel, uint8_t mode, uint8_t delay_ms)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (delay_ms > 30) delay_ms = 30;

    UART_Printf("[API] >>> Set Output%d Delay: %dms\n", channel, delay_ms);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputDelay(%d, %d, %d)\n", channel, mode, delay_ms);
#else
    UART_Printf("[API] --> SetOutputDelay(%d, %d, %d)\n", channel, mode, delay_ms);
    SetOutputDelay((OutputChannel_e)channel, (Mode_e)mode, delay_ms);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].delay_ms = delay_ms;
    UART_Printf("[API] <<< Output%d Delay OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output Polarity
 */
int DSP_Amplifier_Set_Output_Polarity(uint8_t channel, uint8_t mode, uint8_t polarity)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;

    UART_Printf("[API] >>> Set Output%d Polarity: %s\n", channel, polarity ? "Inverted" : "Normal");

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputPolarity(%d, %d, %d)\n", channel, mode, polarity);
#else
    UART_Printf("[API] --> SetOutputPolarity(%d, %d, %d)\n", channel, mode, polarity);
    SetOutputPolarity((OutputChannel_e)channel, (Mode_e)mode, polarity);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].polarity = polarity ? 1 : 0;
    UART_Printf("[API] <<< Output%d Polarity OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output Pink Noise
 */
int DSP_Amplifier_Set_Output_PinkNoise(uint8_t channel, uint8_t mode, uint8_t enabled)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;

    UART_Printf("[API] >>> Set Output%d PinkNoise: %s\n", channel, enabled ? "ON" : "OFF");

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputPinkNoise(%d, %d, %d)\n", channel, mode, enabled);
#else
    UART_Printf("[API] --> SetOutputPinkNoise(%d, %d, %d)\n", channel, mode, enabled);
    SetOutputPinkNoise((OutputChannel_e)channel, (Mode_e)mode, enabled ? Enabled : Disabled);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].pinkNoise = enabled ? 1 : 0;
    UART_Printf("[API] <<< Output%d PinkNoise OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output Limiter
 */
int DSP_Amplifier_Set_Output_Limiter(uint8_t channel, uint8_t mode, uint8_t enabled, double threshold_dB)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (threshold_dB > 0.0) threshold_dB = 0.0;
    if (threshold_dB < -24.0) threshold_dB = -24.0;

    UART_Printf("[API] >>> Set Output%d Limiter: %s, %.1fdB\n",
               channel, enabled ? "ON" : "OFF", threshold_dB);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputLimiter(%d, %d, %d, %.1f)\n",
               channel, mode, enabled, threshold_dB);
#else
    UART_Printf("[API] --> SetOutputLimiter(%d, %d, %d, %.1f)\n",
               channel, mode, enabled, threshold_dB);
    SetOutputLimiter((OutputChannel_e)channel, (Mode_e)mode, enabled ? Enabled : Disabled, threshold_dB);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].limiter.enabled = enabled ? 1 : 0;
    g_Outputs[channel].limiter.threshold_dB = threshold_dB;
    UART_Printf("[API] <<< Output%d Limiter OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output HighPass Filter
 */
int DSP_Amplifier_Set_Output_HighPass(uint8_t channel, uint8_t mode, uint8_t enabled, double freq, uint8_t order, uint8_t shape)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (freq < 0.0) freq = 0.0;
    if (freq > 24000.0) freq = 24000.0;

    UART_Printf("[API] >>> Set Output%d HP: %s, %.0fHz, order=%d, shape=%d\n",
               channel, enabled ? "ON" : "OFF", freq, order, shape);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputHighPass(%d, %d, %d, %.0f, %d, %d)\n",
               channel, enabled, mode, freq, order, shape);
#else
    UART_Printf("[API] --> SetOutputHighPass(%d, %d, %d, %.0f, %d, %d)\n",
               channel, enabled, mode, freq, order, shape);
    SetOutputHighPass((OutputChannel_e)channel, enabled ? Enabled : Disabled, (Mode_e)mode,
                      freq, (Order_e)order, (HPLP_FilterShape_e)shape);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].highpass.enabled = enabled ? 1 : 0;
    g_Outputs[channel].highpass.freq = freq;
    g_Outputs[channel].highpass.order = (DSP_FilterOrder)order;
    g_Outputs[channel].highpass.shape = (DSP_FilterShape)shape;
    UART_Printf("[API] <<< Output%d HP OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output LowPass Filter
 */
int DSP_Amplifier_Set_Output_LowPass(uint8_t channel, uint8_t mode, uint8_t enabled, double freq, uint8_t order, uint8_t shape)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (freq < 0.0) freq = 0.0;
    if (freq > 24000.0) freq = 24000.0;

    UART_Printf("[API] >>> Set Output%d LP: %s, %.0fHz, order=%d, shape=%d\n",
               channel, enabled ? "ON" : "OFF", freq, order, shape);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputLowPass(%d, %d, %d, %.0f, %d, %d)\n",
               channel, enabled, mode, freq, order, shape);
#else
    UART_Printf("[API] --> SetOutputLowPass(%d, %d, %d, %.0f, %d, %d)\n",
               channel, enabled, mode, freq, order, shape);
    SetOutputLowPass((OutputChannel_e)channel, enabled ? Enabled : Disabled, (Mode_e)mode,
                     freq, (Order_e)order, (HPLP_FilterShape_e)shape);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].lowpass.enabled = enabled ? 1 : 0;
    g_Outputs[channel].lowpass.freq = freq;
    g_Outputs[channel].lowpass.order = (DSP_FilterOrder)order;
    g_Outputs[channel].lowpass.shape = (DSP_FilterShape)shape;
    UART_Printf("[API] <<< Output%d LP OK\n", channel);
    return 0;
}

/**
 * @brief 設定 Output EQ Band
 */
int DSP_Amplifier_Set_Output_EQ(uint8_t channel, uint8_t mode, uint8_t eq_index, uint8_t enabled,
                                 uint8_t type, double freq, double gain, double q)
{
    if (channel >= MAX_OUTPUT_CHANNELS) return -1;
    if (eq_index >= MAX_EQ_BANDS) return -1;
    if (freq < 0.0) freq = 0.0;
    if (freq > 24000.0) freq = 24000.0;
    if (q < 0.1) q = 0.1;
    if (q > 8.0) q = 8.0;

    UART_Printf("[API] >>> Set Output%d EQ%d: %s, type=%d, %.0fHz, %.1fdB, Q=%.2f\n",
               channel, eq_index, enabled ? "ON" : "OFF", type, freq, gain, q);

#ifdef DSP_LIB_SIMULATION_MODE
    UART_Printf("[API] --> [SIM] SetOutputEQ(%d, %d, %d, %d, %d, %.0f, %.1f, %.2f)\n",
               channel, enabled, mode, eq_index, type, freq, gain, q);
#else
    UART_Printf("[API] --> SetOutputEQ(%d, %d, %d, %d, %d, %.0f, %.1f, %.2f)\n",
               channel, enabled, mode, eq_index, type, freq, gain, q);
    SetOutputEQ((OutputChannel_e)channel, enabled ? Enabled : Disabled, (Mode_e)mode,
                (EQs_e)eq_index, (EQ_Shape_e)type, freq, gain, q);
#endif

    g_Outputs[channel].mode = mode;
    g_Outputs[channel].eq[eq_index].enabled = enabled ? 1 : 0;
    g_Outputs[channel].eq[eq_index].type = (DSP_EQShape)type;
    g_Outputs[channel].eq[eq_index].freq = freq;
    g_Outputs[channel].eq[eq_index].gain = gain;
    g_Outputs[channel].eq[eq_index].q = q;
    UART_Printf("[API] <<< Output%d EQ%d OK\n", channel, eq_index);
    return 0;
}

//---------------------------------------------------------------------------------------------------------
// Phase 5: 20ms 定時任務
//---------------------------------------------------------------------------------------------------------

/* Timer Handle for 20ms periodic job */
static NeonRTOS_TimerHandle g_DspJobTimer = NULL;

/* 定義 SPI 傳輸後需要等待的時間 (us) */
#define DSP_SPI_DELAY_US    22

/**
 * @brief CommonDspJob - 實作 lib 的 weak function
 *        當 DSP Library 需要透過 SPI 發送資料給 DSP 晶片時會呼叫此函式
 *
 * 此函式會被 lib 內的 JobPer20ms() 呼叫，用來處理 SPI 傳輸
 * 需要使用 GetCommonLoadDspBuffer() 取得待傳輸的資料，並透過 SPI 發送
 * 每次 SPI 傳輸完成後需延遲 22us 才能發送下一筆
 */
void CommonDspJob(void)
{
#ifndef DSP_LIB_SIMULATION_MODE
    unsigned char spiBuffer[MaxDspTransferSize];
    unsigned char packetLen = 0;
    CommonLoadBufferStatus_e status;

    /* 持續處理 buffer 中的資料直到沒有資料為止 */
    while (1)
    {
        /* 從 DSP Library 取得待傳輸的資料 */
        status = GetCommonLoadDspBuffer(spiBuffer, MaxDspTransferSize, &packetLen);

        if (status != CLB_EXIT_DSP_DATA || packetLen == 0)
        {
            /* 沒有資料需要傳輸 */
            break;
        }

        /* 透過 SPI 發送資料給 DSP 晶片 */
        /* 使用 DSP_WriteBytes 來發送資料 (這個函式會處理 CS 信號) */
        DSP_WriteBytes(0x00, 0x0000, spiBuffer, packetLen);

        /* SPI 傳輸完成後需延遲 22us 才能發送下一筆 */
        Delay_uS(DSP_SPI_DELAY_US);
    }
#endif
}

/**
 * @brief 20ms Timer callback
 *        每 20ms 呼叫一次，用來處理 DSP 相關的定時任務
 */
static void DSP_Job_Timer_Callback(NeonRTOS_TimerHandle timer)
{
    /* 只有在 Power ON 狀態且 DSP Library 未被停用時才執行 DSP Job */
    if (g_SystemStatus.power == DSP_POWER_ON)
    {
#ifdef DSP_LIB_SIMULATION_MODE
        /* 模擬模式：只輸出訊息 */
        /* 不輸出訊息避免 log 太多 */
#else
        /* 如果 DSP Library 被停用，不呼叫 JobPer20ms() 避免持續錯誤 */
        if (!g_DspLibDisabled)
        {
            /* 呼叫 DSP Library 的 JobPer20ms() */
            JobPer20ms();
        }
#endif
    }
}

/**
 * @brief 啟動 20ms 定時任務
 * @return 0: 成功, -1: 失敗
 */
int DSP_Job_Timer_Start(void)
{
    if (g_DspJobTimer != NULL)
    {
        /* Timer 已存在，直接啟動 */
        if (NeonRTOS_TimerStart(&g_DspJobTimer) == NeonRTOS_OK)
        {
            UART_Printf("[DSP_API] 20ms Job Timer Started\n");
            return 0;
        }
        return -1;
    }

    /* 建立 20ms 自動重複的 Timer */
    if (NeonRTOS_TimerCreate(&g_DspJobTimer,
                              (const signed char *)"DspJob",
                              20,      /* 週期 20ms */
                              1,       /* autoLoad = 1 (自動重複) */
                              0,       /* Timer ID */
                              DSP_Job_Timer_Callback) != NeonRTOS_OK)
    {
        UART_Printf("[DSP_API] Failed to create 20ms Job Timer\n");
        return -1;
    }

    /* 啟動 Timer */
    if (NeonRTOS_TimerStart(&g_DspJobTimer) != NeonRTOS_OK)
    {
        UART_Printf("[DSP_API] Failed to start 20ms Job Timer\n");
        return -1;
    }

    UART_Printf("[DSP_API] 20ms Job Timer Created and Started\n");
    return 0;
}

/**
 * @brief 停止 20ms 定時任務
 * @return 0: 成功, -1: 失敗
 */
int DSP_Job_Timer_Stop(void)
{
    if (g_DspJobTimer == NULL)
    {
        return 0;  /* Timer 不存在，視為已停止 */
    }

    if (NeonRTOS_TimerStop(&g_DspJobTimer) != NeonRTOS_OK)
    {
        UART_Printf("[DSP_API] Failed to stop 20ms Job Timer\n");
        return -1;
    }

    UART_Printf("[DSP_API] 20ms Job Timer Stopped\n");
    return 0;
}

//---------------------------------------------------------------------------------------------------------
// Phase 6: 設定持久化
//---------------------------------------------------------------------------------------------------------

/* Flash page size for STM32H7 (Flash Word = 32 bytes) */
#define FLASH_PAGE_SIZE     32

/**
 * @brief 計算 CRC32 (使用簡單的多項式)
 * @param data 資料指標
 * @param len 資料長度
 * @return CRC32 值
 */
static uint32_t DSP_Calculate_CRC32(const uint8_t* data, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFF;
    for (uint32_t i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (int j = 0; j < 8; j++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }
    }
    return crc ^ 0xFFFFFFFF;
}

/**
 * @brief 直接從 Flash 讀取資料 (使用 memcpy)
 */
static void DSP_Flash_Read(uint32_t address, uint8_t* data, uint32_t size)
{
    memcpy(data, (const uint8_t*)address, size);
}

/**
 * @brief 擦除 Flash Sector
 */
static int DSP_Flash_EraseSector(uint32_t sectorNumber)
{
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;
    HAL_StatusTypeDef status;

    /* Unlock Flash */
    if (HAL_FLASH_Unlock() != HAL_OK)
    {
        UART_Printf("[DSP_API] Flash unlock failed\n");
        return -1;
    }

    /* Clear pending flags */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |
                           FLASH_FLAG_PGSERR | FLASH_FLAG_STRBERR);

    /* Setup erase parameters */
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.Banks = FLASH_BANK_1;
    EraseInitStruct.Sector = sectorNumber;
    EraseInitStruct.NbSectors = 1;
    EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    /* Erase sector */
    status = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);

    /* Lock Flash */
    HAL_FLASH_Lock();

    if (status != HAL_OK)
    {
        UART_Printf("[DSP_API] Flash erase failed, error: 0x%lX\n", SectorError);
        return -1;
    }

    /* Invalidate cache */
    SCB_CleanInvalidateDCache_by_Addr((uint32_t*)DSP_SETTINGS_FLASH_ADDR, DSP_SETTINGS_FLASH_SIZE);
    SCB_InvalidateICache();

    return 0;
}

/**
 * @brief 寫入資料到 Flash
 * @note STM32H7 每次必須寫入 32 bytes (Flash Word)
 */
static int DSP_Flash_Write(uint32_t address, const uint8_t* data, uint32_t size)
{
    HAL_StatusTypeDef status;
    uint32_t currentAddr = address;
    const uint8_t* currentData = data;
    uint32_t remainingSize = size;
    uint8_t alignedBuffer[FLASH_PAGE_SIZE] __attribute__((aligned(32)));

    /* Unlock Flash */
    if (HAL_FLASH_Unlock() != HAL_OK)
    {
        UART_Printf("[DSP_API] Flash unlock failed\n");
        return -1;
    }

    /* Clear pending flags */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |
                           FLASH_FLAG_PGSERR | FLASH_FLAG_STRBERR);

    /* Write data in 32-byte chunks */
    while (remainingSize > 0)
    {
        uint32_t writeLen = (remainingSize >= FLASH_PAGE_SIZE) ? FLASH_PAGE_SIZE : remainingSize;

        /* Prepare aligned buffer */
        memset(alignedBuffer, 0xFF, FLASH_PAGE_SIZE);
        memcpy(alignedBuffer, currentData, writeLen);

        /* Program Flash Word (32 bytes) */
        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_FLASHWORD, currentAddr, (uint32_t)alignedBuffer);

        if (status != HAL_OK)
        {
            UART_Printf("[DSP_API] Flash write failed at 0x%08lX\n", currentAddr);
            HAL_FLASH_Lock();
            return -1;
        }

        currentAddr += FLASH_PAGE_SIZE;
        currentData += FLASH_PAGE_SIZE;
        remainingSize = (remainingSize >= FLASH_PAGE_SIZE) ? (remainingSize - FLASH_PAGE_SIZE) : 0;
    }

    /* Lock Flash */
    HAL_FLASH_Lock();

    /* Invalidate cache */
    SCB_CleanInvalidateDCache_by_Addr((uint32_t*)address, size);
    SCB_InvalidateICache();

    return 0;
}

/**
 * @brief 初始化預設設定值
 * @param settings 設定結構指標
 */
static void DSP_Settings_InitDefaults(DSP_Settings* settings)
{
    memset(settings, 0, sizeof(DSP_Settings));

    settings->magic = DSP_SETTINGS_MAGIC;
    settings->version = DSP_SETTINGS_VERSION;

    /* 系統狀態 - 初始為 OFF */
    settings->system.power = DSP_POWER_OFF;

    /* Input Channels - 預設 Stereo, 0dB, Enabled */
    for (uint8_t i = 0; i < MAX_INPUT_CHANNELS; i++)
    {
        settings->inputs[i].channel = i;
        settings->inputs[i].mode = INPUT_MODE_STEREO;
        settings->inputs[i].trim_dB = 0.0;
        settings->inputs[i].enabled = 1;
    }

    /* Zones - 預設 Stereo, 50% volume, Enabled */
    for (uint8_t i = 0; i < MAX_ZONES; i++)
    {
        settings->zones[i].zone = i;
        settings->zones[i].mode = 2;  /* STEREO */
        settings->zones[i].volume = 50;
        settings->zones[i].enabled = 1;
        settings->zones[i].inputSels = 0;
        settings->zones[i].outputSels = 0;
    }

    /* Outputs - 預設值 */
    for (uint8_t i = 0; i < MAX_OUTPUT_CHANNELS; i++)
    {
        settings->outputs[i].channel = i;
        settings->outputs[i].mode = 2;  /* STEREO */
        settings->outputs[i].trim_dB = 0.0;
        settings->outputs[i].delay_ms = 0;
        settings->outputs[i].polarity = 0;
        settings->outputs[i].pinkNoise = 0;
        settings->outputs[i].limiter.enabled = 0;
        settings->outputs[i].limiter.threshold_dB = 0.0;
        settings->outputs[i].highpass.enabled = 0;
        settings->outputs[i].highpass.freq = 80.0;
        settings->outputs[i].highpass.order = FILTER_ORDER_2ND;
        settings->outputs[i].highpass.shape = FILTER_BUTTERWORTH;
        settings->outputs[i].lowpass.enabled = 0;
        settings->outputs[i].lowpass.freq = 12000.0;
        settings->outputs[i].lowpass.order = FILTER_ORDER_2ND;
        settings->outputs[i].lowpass.shape = FILTER_BUTTERWORTH;
        for (uint8_t j = 0; j < MAX_EQ_BANDS; j++)
        {
            settings->outputs[i].eq[j].enabled = 0;
            settings->outputs[i].eq[j].type = EQ_SHAPE_PEAKING;
            settings->outputs[i].eq[j].freq = 1000.0;
            settings->outputs[i].eq[j].gain = 0.0;
            settings->outputs[i].eq[j].q = 1.0;
        }
    }
}

/**
 * @brief 將目前的狀態複製到設定結構
 * @param settings 設定結構指標
 */
static void DSP_Settings_CopyFromState(DSP_Settings* settings)
{
    settings->magic = DSP_SETTINGS_MAGIC;
    settings->version = DSP_SETTINGS_VERSION;
    settings->system = g_SystemStatus;
    memcpy(settings->inputs, g_InputChannels, sizeof(g_InputChannels));
    memcpy(settings->zones, g_Zones, sizeof(g_Zones));
    memcpy(settings->outputs, g_Outputs, sizeof(g_Outputs));
}

/**
 * @brief 從設定結構恢復狀態
 * @param settings 設定結構指標
 */
static void DSP_Settings_CopyToState(const DSP_Settings* settings)
{
    /* 注意：Power 狀態不自動恢復，開機時預設為 OFF */
    g_SystemStatus.power = DSP_POWER_OFF;

    memcpy(g_InputChannels, settings->inputs, sizeof(g_InputChannels));
    memcpy(g_Zones, settings->zones, sizeof(g_Zones));
    memcpy(g_Outputs, settings->outputs, sizeof(g_Outputs));
}

/**
 * @brief 檢查 Flash 中的設定是否有效
 * @return 1: 有效, 0: 無效
 * @note 使用 static 變數避免 stack overflow (DSP_Settings 結構很大)
 */
int DSP_Settings_IsValid(void)
{
    static DSP_Settings settings;  /* 使用 static 避免 stack overflow */

    /* 從 Flash 讀取設定 */
    DSP_Flash_Read(DSP_SETTINGS_FLASH_ADDR, (uint8_t*)&settings, sizeof(DSP_Settings));

    /* 檢查 Magic Number */
    if (settings.magic != DSP_SETTINGS_MAGIC)
    {
        UART_Printf("[DSP_API] Settings invalid: bad magic (0x%08lX)\n", settings.magic);
        return 0;
    }

    /* 檢查版本 */
    if (settings.version != DSP_SETTINGS_VERSION)
    {
        UART_Printf("[DSP_API] Settings invalid: version mismatch (%lu vs %d)\n",
                   settings.version, DSP_SETTINGS_VERSION);
        return 0;
    }

    /* 計算並驗證 CRC32 */
    uint32_t stored_crc = settings.crc32;
    settings.crc32 = 0;  /* CRC 計算時 crc32 欄位需為 0 */
    uint32_t calculated_crc = DSP_Calculate_CRC32((uint8_t*)&settings, sizeof(DSP_Settings));

    if (stored_crc != calculated_crc)
    {
        UART_Printf("[DSP_API] Settings invalid: CRC mismatch (0x%08lX vs 0x%08lX)\n",
                   stored_crc, calculated_crc);
        return 0;
    }

    UART_Printf("[DSP_API] Settings valid\n");
    return 1;
}

/**
 * @brief 儲存目前設定到 Flash
 * @return 0: 成功, -1: 失敗
 * @note 使用 static 變數避免 stack overflow (DSP_Settings 結構很大)
 */
int DSP_Settings_Save(void)
{
    static DSP_Settings settings;  /* 使用 static 避免 stack overflow */

    UART_Printf("[DSP_API] Saving settings to Flash...\n");

    /* 複製目前狀態 */
    DSP_Settings_CopyFromState(&settings);

    /* 計算 CRC32 */
    settings.crc32 = 0;
    settings.crc32 = DSP_Calculate_CRC32((uint8_t*)&settings, sizeof(DSP_Settings));

    UART_Printf("[DSP_API] Settings size: %u bytes, CRC: 0x%08lX\n",
               (unsigned int)sizeof(DSP_Settings), settings.crc32);

    /* 擦除設定儲存區 Sector (128KB) */
    UART_Printf("[DSP_API] Erasing Flash sector %d at 0x%08lX...\n", DSP_SETTINGS_FLASH_SECTOR, DSP_SETTINGS_FLASH_ADDR);
    if (DSP_Flash_EraseSector(DSP_SETTINGS_FLASH_SECTOR) != 0)
    {
        UART_Printf("[DSP_API] Flash erase failed\n");
        return -1;
    }

    /* 寫入設定資料 */
    UART_Printf("[DSP_API] Writing %u bytes to Flash...\n", (unsigned int)sizeof(DSP_Settings));
    if (DSP_Flash_Write(DSP_SETTINGS_FLASH_ADDR, (uint8_t*)&settings, sizeof(DSP_Settings)) != 0)
    {
        UART_Printf("[DSP_API] Flash write failed\n");
        return -1;
    }

    /* 驗證寫入 */
    if (!DSP_Settings_IsValid())
    {
        UART_Printf("[DSP_API] Settings verification failed after write!\n");
        return -1;
    }

    UART_Printf("[DSP_API] Settings saved successfully\n");
    return 0;
}

/**
 * @brief 從 Flash 載入設定
 * @return 0: 成功, -1: 失敗 (載入預設值)
 * @note 使用 static 變數避免 stack overflow (DSP_Settings 結構很大)
 */
int DSP_Settings_Load(void)
{
    static DSP_Settings settings;  /* 使用 static 避免 stack overflow */

    UART_Printf("[DSP_API] Loading settings from Flash...\n");

    /* 檢查設定是否有效 */
    if (!DSP_Settings_IsValid())
    {
        UART_Printf("[DSP_API] No valid settings found, using defaults\n");
        DSP_Settings_InitDefaults(&settings);
        DSP_Settings_CopyToState(&settings);
        return -1;
    }

    /* 從 Flash 讀取設定 */
    DSP_Flash_Read(DSP_SETTINGS_FLASH_ADDR, (uint8_t*)&settings, sizeof(DSP_Settings));

    /* 恢復狀態 */
    DSP_Settings_CopyToState(&settings);

    UART_Printf("[DSP_API] Settings loaded successfully\n");
    return 0;
}

/**
 * @brief 重設為預設設定 (Reset Demo)
 * @return 0: 成功, -1: 失敗
 * @note 使用 static 變數避免 stack overflow (DSP_Settings 結構很大)
 */
int DSP_Settings_Reset(void)
{
    static DSP_Settings settings;  /* 使用 static 避免 stack overflow */

    UART_Printf("[DSP_API] Resetting to default settings...\n");

    /* 初始化預設值 */
    DSP_Settings_InitDefaults(&settings);

    /* 恢復狀態 */
    DSP_Settings_CopyToState(&settings);

    /* 儲存到 Flash */
    if (DSP_Settings_Save() != 0)
    {
        UART_Printf("[DSP_API] Failed to save default settings to Flash\n");
        return -1;
    }

    UART_Printf("[DSP_API] Settings reset to defaults and saved\n");
    return 0;
}
