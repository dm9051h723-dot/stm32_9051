/**
 * @file DSP_UART_Test.c
 * @brief UART 命令列測試模組 - 用於測試 DSP API 後端功能
 *
 * 透過 UART 輸入命令來測試 API，不需要網頁介面
 *
 * 命令格式:
 *   help                    - 顯示幫助
 *   power [on|off]          - 設定/查詢電源狀態
 *   input <ch>              - 查詢 Input Channel 狀態
 *   input <ch> <trim>       - 設定 Input Trim (-24~+6 dB)
 *   zone <z>                - 查詢 Zone 狀態
 *   zone <z> <vol>          - 設定 Zone Volume (0~100)
 *   output <ch>             - 查詢 Output Channel 狀態
 *   output <ch> trim <val>  - 設定 Output Trim
 *   save                    - 儲存設定到 Flash
 *   load                    - 從 Flash 載入設定
 *   reset                   - 重設為預設值
 *   status                  - 顯示系統狀態
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "NeonRTOS.h"
#include "UART/UART.h"
#include "DSP_Amplifier_API.h"

/* 命令緩衝區 */
#define CMD_BUFFER_SIZE 128
static char cmd_buffer[CMD_BUFFER_SIZE];
static int cmd_index = 0;

/* UART 測試任務 */
#define UART_TEST_TASK_STACK_SIZE 512
#define UART_TEST_TASK_PRIORITY   3

/* 前向宣告 */
static void UART_Test_Task(void *pvParameters);
static void process_command(const char *cmd);
static void cmd_help(void);
static void cmd_power(const char *args);
static void cmd_input(const char *args);
static void cmd_zone(const char *args);
static void cmd_output(const char *args);
static void cmd_save(void);
static void cmd_load(void);
static void cmd_reset(void);
static void cmd_status(void);

/**
 * @brief 啟動 UART 測試任務
 */
void DSP_UART_Test_Start(void)
{
    if (NeonRTOS_TaskCreate(UART_Test_Task,
                            (signed char *)"UART_Test",
                            UART_TEST_TASK_STACK_SIZE,
                            NULL,
                            UART_TEST_TASK_PRIORITY,
                            NULL) != NeonRTOS_OK)
    {
        UART_Printf("[UART_Test] Failed to create task\n");
    }
    else
    {
        UART_Printf("[UART_Test] Task started. Type 'help' for commands.\n");
        UART_Printf("> ");
    }
}

/**
 * @brief 執行自動測試
 */
static void run_auto_test(void)
{
    UART_Printf("\n");
    UART_Printf("========================================\n");
    UART_Printf("     DSP API 自動測試開始\n");
    UART_Printf("========================================\n\n");

    /* 測試 1: 系統狀態 */
    UART_Printf("[Test 1] 系統狀態查詢\n");
    cmd_status();

    /* 測試 2: Power 控制 */
    UART_Printf("\n[Test 2] Power 控制測試\n");
    UART_Printf("  Power ON...\n");
    int result = DSP_Amplifier_Set_Power(DSP_POWER_ON);
    UART_Printf("  Result: %s\n", result == 0 ? "OK" : "FAILED");
    UART_Printf("  Current state: %s\n", DSP_Amplifier_Get_Power() == DSP_POWER_ON ? "ON" : "OFF");

    /* 測試 3: Input 控制 */
    UART_Printf("\n[Test 3] Input Channel 0 測試\n");
    const DSP_InputChannelStatus *input = DSP_Amplifier_Get_Input(0);
    if (input)
    {
        UART_Printf("  Before: Trim=%.1f dB\n", input->trim_dB);
        result = DSP_Amplifier_Set_Input(0, input->mode, -6.0, input->enabled);
        UART_Printf("  Set Trim to -6.0 dB: %s\n", result == 0 ? "OK" : "FAILED");
        input = DSP_Amplifier_Get_Input(0);
        UART_Printf("  After: Trim=%.1f dB\n", input->trim_dB);
    }

    /* 測試 4: Zone 控制 */
    UART_Printf("\n[Test 4] Zone 0 測試\n");
    const DSP_ZoneStatus *zone = DSP_Amplifier_Get_Zone(0);
    if (zone)
    {
        UART_Printf("  Before: Volume=%d\n", zone->volume);
        result = DSP_Amplifier_Set_Zone(0, zone->mode, 75, zone->enabled,
                                         zone->inputSels, zone->outputSels);
        UART_Printf("  Set Volume to 75: %s\n", result == 0 ? "OK" : "FAILED");
        zone = DSP_Amplifier_Get_Zone(0);
        UART_Printf("  After: Volume=%d\n", zone->volume);
    }

    /* 測試 5: Output 控制 */
    UART_Printf("\n[Test 5] Output Channel 0 測試\n");
    const DSP_OutputStatus *output = DSP_Amplifier_Get_Output(0);
    if (output)
    {
        UART_Printf("  Before: Trim=%.1f dB\n", output->trim_dB);
        result = DSP_Amplifier_Set_Output_Trim(0, output->mode, 3.0);
        UART_Printf("  Set Trim to +3.0 dB: %s\n", result == 0 ? "OK" : "FAILED");
        output = DSP_Amplifier_Get_Output(0);
        UART_Printf("  After: Trim=%.1f dB\n", output->trim_dB);
    }

    /* 測試 6: Settings 儲存/載入 */
    UART_Printf("\n[Test 6] Settings 持久化測試\n");
    UART_Printf("  Saving to Flash...\n");
    result = DSP_Settings_Save();
    UART_Printf("  Save: %s\n", result == 0 ? "OK" : "FAILED");

    UART_Printf("  Checking validity...\n");
    int valid = DSP_Settings_IsValid();
    UART_Printf("  Settings valid: %s\n", valid ? "YES" : "NO");

    /* 測試 7: Reset 測試 */
    UART_Printf("\n[Test 7] Reset 測試\n");
    UART_Printf("  Resetting to defaults...\n");
    result = DSP_Settings_Reset();
    UART_Printf("  Reset: %s\n", result == 0 ? "OK" : "FAILED");

    /* 最終狀態 */
    UART_Printf("\n[Final] 測試後系統狀態\n");
    cmd_status();

    UART_Printf("\n========================================\n");
    UART_Printf("     DSP API 自動測試完成\n");
    UART_Printf("========================================\n\n");
}

/**
 * @brief UART 測試任務
 */
static void UART_Test_Task(void *pvParameters)
{
    /* 延遲 2 秒後執行自動測試 */
    NeonRTOS_Sleep(2000);

    run_auto_test();

    /* 測試完成後結束任務 */
    while (1)
    {
        NeonRTOS_Sleep(10000);
    }
}

/**
 * @brief 處理命令
 */
static void process_command(const char *cmd)
{
    /* 跳過前導空白 */
    while (*cmd == ' ') cmd++;

    if (strlen(cmd) == 0) return;

    if (strncmp(cmd, "help", 4) == 0)
    {
        cmd_help();
    }
    else if (strncmp(cmd, "power", 5) == 0)
    {
        cmd_power(cmd + 5);
    }
    else if (strncmp(cmd, "input", 5) == 0)
    {
        cmd_input(cmd + 5);
    }
    else if (strncmp(cmd, "zone", 4) == 0)
    {
        cmd_zone(cmd + 4);
    }
    else if (strncmp(cmd, "output", 6) == 0)
    {
        cmd_output(cmd + 6);
    }
    else if (strncmp(cmd, "save", 4) == 0)
    {
        cmd_save();
    }
    else if (strncmp(cmd, "load", 4) == 0)
    {
        cmd_load();
    }
    else if (strncmp(cmd, "reset", 5) == 0)
    {
        cmd_reset();
    }
    else if (strncmp(cmd, "status", 6) == 0)
    {
        cmd_status();
    }
    else
    {
        UART_Printf("Unknown command: %s\n", cmd);
        UART_Printf("Type 'help' for available commands.\n");
    }
}

/**
 * @brief 顯示幫助
 */
static void cmd_help(void)
{
    UART_Printf("\n=== DSP API Test Commands ===\n");
    UART_Printf("help                  - Show this help\n");
    UART_Printf("power [on|off]        - Get/Set power state\n");
    UART_Printf("input <ch>            - Get input channel status (ch: 0-15)\n");
    UART_Printf("input <ch> <trim>     - Set input trim (trim: -24 to +6 dB)\n");
    UART_Printf("zone <z>              - Get zone status (z: 0-7)\n");
    UART_Printf("zone <z> <vol>        - Set zone volume (vol: 0-100)\n");
    UART_Printf("output <ch>           - Get output channel status (ch: 0-9)\n");
    UART_Printf("output <ch> trim <v>  - Set output trim (v: -12 to +12 dB)\n");
    UART_Printf("save                  - Save settings to Flash\n");
    UART_Printf("load                  - Load settings from Flash\n");
    UART_Printf("reset                 - Reset to default settings\n");
    UART_Printf("status                - Show system status\n");
    UART_Printf("==============================\n\n");
}

/**
 * @brief Power 命令
 */
static void cmd_power(const char *args)
{
    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        /* 查詢 */
        DSP_PowerState state = DSP_Amplifier_Get_Power();
        UART_Printf("Power: %s\n", state == DSP_POWER_ON ? "ON" : "OFF");
    }
    else if (strncmp(args, "on", 2) == 0)
    {
        int result = DSP_Amplifier_Set_Power(DSP_POWER_ON);
        UART_Printf("Power ON: %s\n", result == 0 ? "OK" : "FAILED");
    }
    else if (strncmp(args, "off", 3) == 0)
    {
        int result = DSP_Amplifier_Set_Power(DSP_POWER_OFF);
        UART_Printf("Power OFF: %s\n", result == 0 ? "OK" : "FAILED");
    }
    else
    {
        UART_Printf("Usage: power [on|off]\n");
    }
}

/**
 * @brief Input 命令
 */
static void cmd_input(const char *args)
{
    int ch = 0;
    double trim = 0;

    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        UART_Printf("Usage: input <ch> [trim]\n");
        return;
    }

    /* 解析 channel */
    ch = atoi(args);
    if (ch < 0 || ch >= MAX_INPUT_CHANNELS)
    {
        UART_Printf("Invalid channel: %d (must be 0-15)\n", ch);
        return;
    }

    /* 找下一個參數 */
    while (*args && *args != ' ') args++;
    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        /* 查詢 */
        const DSP_InputChannelStatus *status = DSP_Amplifier_Get_Input(ch);
        if (status)
        {
            UART_Printf("Input %d:\n", ch);
            UART_Printf("  Mode: %s\n", status->mode == INPUT_MODE_STEREO ? "Stereo" : "Mono");
            UART_Printf("  Trim: %.1f dB\n", status->trim_dB);
            UART_Printf("  Enabled: %s\n", status->enabled ? "Yes" : "No");
        }
    }
    else
    {
        /* 設定 trim */
        trim = atof(args);
        if (trim < -24 || trim > 6)
        {
            UART_Printf("Invalid trim: %.1f (must be -24 to +6 dB)\n", trim);
            return;
        }

        const DSP_InputChannelStatus *status = DSP_Amplifier_Get_Input(ch);
        if (status)
        {
            int result = DSP_Amplifier_Set_Input(ch, status->mode, trim, status->enabled);
            UART_Printf("Input %d trim set to %.1f dB: %s\n", ch, trim, result == 0 ? "OK" : "FAILED");
        }
    }
}

/**
 * @brief Zone 命令
 */
static void cmd_zone(const char *args)
{
    int zone = 0;
    int vol = 0;

    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        UART_Printf("Usage: zone <z> [volume]\n");
        return;
    }

    /* 解析 zone */
    zone = atoi(args);
    if (zone < 0 || zone >= MAX_ZONES)
    {
        UART_Printf("Invalid zone: %d (must be 0-7)\n", zone);
        return;
    }

    /* 找下一個參數 */
    while (*args && *args != ' ') args++;
    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        /* 查詢 */
        const DSP_ZoneStatus *status = DSP_Amplifier_Get_Zone(zone);
        if (status)
        {
            UART_Printf("Zone %d:\n", zone);
            UART_Printf("  Mode: %s\n", status->mode == 2 ? "Stereo" : "Mono");
            UART_Printf("  Volume: %d\n", status->volume);
            UART_Printf("  Enabled: %s\n", status->enabled ? "Yes" : "No");
            UART_Printf("  InputSels: 0x%04X\n", status->inputSels);
            UART_Printf("  OutputSels: 0x%04X\n", status->outputSels);
        }
    }
    else
    {
        /* 設定 volume */
        vol = atoi(args);
        if (vol < 0 || vol > 100)
        {
            UART_Printf("Invalid volume: %d (must be 0-100)\n", vol);
            return;
        }

        const DSP_ZoneStatus *status = DSP_Amplifier_Get_Zone(zone);
        if (status)
        {
            int result = DSP_Amplifier_Set_Zone(zone, status->mode, vol, status->enabled,
                                                 status->inputSels, status->outputSels);
            UART_Printf("Zone %d volume set to %d: %s\n", zone, vol, result == 0 ? "OK" : "FAILED");
        }
    }
}

/**
 * @brief Output 命令
 */
static void cmd_output(const char *args)
{
    int ch = 0;

    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        UART_Printf("Usage: output <ch> [trim <val>]\n");
        return;
    }

    /* 解析 channel */
    ch = atoi(args);
    if (ch < 0 || ch >= MAX_OUTPUT_CHANNELS)
    {
        UART_Printf("Invalid channel: %d (must be 0-9)\n", ch);
        return;
    }

    /* 找下一個參數 */
    while (*args && *args != ' ') args++;
    while (*args == ' ') args++;

    if (strlen(args) == 0)
    {
        /* 查詢 */
        const DSP_OutputStatus *status = DSP_Amplifier_Get_Output(ch);
        if (status)
        {
            UART_Printf("Output %d:\n", ch);
            UART_Printf("  Mode: %s\n", status->mode == 2 ? "Stereo" : "Mono");
            UART_Printf("  Trim: %.1f dB\n", status->trim_dB);
            UART_Printf("  Delay: %d ms\n", status->delay_ms);
            UART_Printf("  Polarity: %s\n", status->polarity ? "Inverted" : "Normal");
            UART_Printf("  PinkNoise: %s\n", status->pinkNoise ? "On" : "Off");
            UART_Printf("  Limiter: %s (%.1f dB)\n",
                       status->limiter.enabled ? "On" : "Off",
                       status->limiter.threshold_dB);
            UART_Printf("  HighPass: %s (%.0f Hz)\n",
                       status->highpass.enabled ? "On" : "Off",
                       status->highpass.freq);
            UART_Printf("  LowPass: %s (%.0f Hz)\n",
                       status->lowpass.enabled ? "On" : "Off",
                       status->lowpass.freq);
        }
    }
    else if (strncmp(args, "trim", 4) == 0)
    {
        /* 設定 trim */
        args += 4;
        while (*args == ' ') args++;

        double trim = atof(args);
        if (trim < -12 || trim > 12)
        {
            UART_Printf("Invalid trim: %.1f (must be -12 to +12 dB)\n", trim);
            return;
        }

        const DSP_OutputStatus *status = DSP_Amplifier_Get_Output(ch);
        if (status)
        {
            int result = DSP_Amplifier_Set_Output_Trim(ch, status->mode, trim);
            UART_Printf("Output %d trim set to %.1f dB: %s\n", ch, trim, result == 0 ? "OK" : "FAILED");
        }
    }
    else
    {
        UART_Printf("Usage: output <ch> [trim <val>]\n");
    }
}

/**
 * @brief Save 命令
 */
static void cmd_save(void)
{
    UART_Printf("Saving settings to Flash...\n");
    int result = DSP_Settings_Save();
    UART_Printf("Save: %s\n", result == 0 ? "OK" : "FAILED");
}

/**
 * @brief Load 命令
 */
static void cmd_load(void)
{
    UART_Printf("Loading settings from Flash...\n");
    int result = DSP_Settings_Load();
    UART_Printf("Load: %s\n", result == 0 ? "OK (valid settings)" : "Using defaults");
}

/**
 * @brief Reset 命令
 */
static void cmd_reset(void)
{
    UART_Printf("Resetting to default settings...\n");
    int result = DSP_Settings_Reset();
    UART_Printf("Reset: %s\n", result == 0 ? "OK" : "FAILED");
}

/**
 * @brief Status 命令
 */
static void cmd_status(void)
{
    UART_Printf("\n=== System Status ===\n");

    /* Power */
    DSP_PowerState power = DSP_Amplifier_Get_Power();
    UART_Printf("Power: %s\n", power == DSP_POWER_ON ? "ON" : "OFF");

    /* Inputs summary */
    UART_Printf("\nInputs (16 channels):\n");
    for (int i = 0; i < MAX_INPUT_CHANNELS; i += 4)
    {
        UART_Printf("  ");
        for (int j = 0; j < 4 && (i + j) < MAX_INPUT_CHANNELS; j++)
        {
            const DSP_InputChannelStatus *s = DSP_Amplifier_Get_Input(i + j);
            UART_Printf("[%02d]%+.0fdB ", i + j, s->trim_dB);
        }
        UART_Printf("\n");
    }

    /* Zones summary */
    UART_Printf("\nZones (8 zones):\n");
    for (int i = 0; i < MAX_ZONES; i++)
    {
        const DSP_ZoneStatus *s = DSP_Amplifier_Get_Zone(i);
        UART_Printf("  Zone%d: Vol=%3d In=0x%04X Out=0x%04X %s\n",
                   i, s->volume, s->inputSels, s->outputSels,
                   s->enabled ? "ON" : "OFF");
    }

    /* Settings validity */
    UART_Printf("\nFlash Settings: %s\n", DSP_Settings_IsValid() ? "Valid" : "Invalid/Empty");

    UART_Printf("=====================\n\n");
}
