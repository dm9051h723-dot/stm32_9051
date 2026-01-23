/**
 * @file DSP_UART_Test.h
 * @brief UART 命令列測試模組標頭檔
 */

#ifndef DSP_UART_TEST_H
#define DSP_UART_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 啟動 UART 測試任務
 *
 * 建立一個 RTOS task 監聽 UART 輸入，
 * 透過命令列介面測試 DSP API 功能。
 *
 * 支援的命令:
 *   help                  - 顯示幫助
 *   power [on|off]        - 設定/查詢電源狀態
 *   input <ch>            - 查詢 Input Channel 狀態
 *   input <ch> <trim>     - 設定 Input Trim
 *   zone <z>              - 查詢 Zone 狀態
 *   zone <z> <vol>        - 設定 Zone Volume
 *   output <ch>           - 查詢 Output Channel 狀態
 *   output <ch> trim <v>  - 設定 Output Trim
 *   save                  - 儲存設定到 Flash
 *   load                  - 從 Flash 載入設定
 *   reset                 - 重設為預設值
 *   status                - 顯示系統狀態
 */
void DSP_UART_Test_Start(void);

#ifdef __cplusplus
}
#endif

#endif /* DSP_UART_TEST_H */
