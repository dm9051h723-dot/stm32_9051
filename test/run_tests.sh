#!/bin/bash
#
# DSP Amplifier 測試腳本
# 執行所有本機測試（不需要硬體）
#

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

echo "============================================================"
echo "DSP Amplifier 自動測試"
echo "============================================================"
echo ""

# 計數器
total_passed=0
total_failed=0

# =============================================================
# 1. Native 單元測試 (真正測試 DSP_Amplifier_API.c)
# =============================================================
echo "[1/2] Native 單元測試 (DSP_Amplifier_API.c)"
echo "------------------------------------------------------------"

# 編譯測試
gcc -DUNIT_TEST -DDSP_LIB_SIMULATION_MODE -o /tmp/test_real_api "$SCRIPT_DIR/test_native/test_real_api.c" 2>/dev/null

if [ $? -eq 0 ]; then
    # 執行測試並擷取結果
    output=$(/tmp/test_real_api)
    echo "$output"

    # 解析結果
    result_line=$(echo "$output" | grep "測試結果:")
    if [[ $result_line =~ ([0-9]+)\ 通過,\ ([0-9]+)\ 失敗 ]]; then
        total_passed=$((total_passed + ${BASH_REMATCH[1]}))
        total_failed=$((total_failed + ${BASH_REMATCH[2]}))
    fi
else
    echo "  ✗ 編譯失敗"
    total_failed=$((total_failed + 1))
fi

echo ""

# =============================================================
# 2. Mock Server API 測試 (測試前端 API 介面)
# =============================================================
echo "[2/2] Mock Server API 測試 (前端 API 介面)"
echo "------------------------------------------------------------"

# 檢查是否安裝 requests
python3 -c "import requests" 2>/dev/null
if [ $? -ne 0 ]; then
    echo "  安裝 requests..."
    pip3 install requests -q
fi

# 啟動 Mock Server
cd "$PROJECT_DIR"
python3 test/mock_server/mock_server.py &
SERVER_PID=$!
sleep 2

# 檢查 server 是否啟動
if kill -0 $SERVER_PID 2>/dev/null; then
    # 執行 API 測試
    output=$(python3 test/mock_server/test_api.py 2>&1)
    echo "$output"

    # 解析結果
    result_line=$(echo "$output" | grep "測試結果:")
    if [[ $result_line =~ ([0-9]+)\ 通過,\ ([0-9]+)\ 失敗 ]]; then
        total_passed=$((total_passed + ${BASH_REMATCH[1]}))
        total_failed=$((total_failed + ${BASH_REMATCH[2]}))
    fi

    # 停止 server
    kill $SERVER_PID 2>/dev/null
else
    echo "  ✗ Mock Server 啟動失敗"
    total_failed=$((total_failed + 1))
fi

echo ""

# =============================================================
# 總結
# =============================================================
echo "============================================================"
echo "總測試結果: $total_passed 通過, $total_failed 失敗"
echo "============================================================"

if [ $total_failed -eq 0 ]; then
    echo "✓ 所有測試通過！"
    exit 0
else
    echo "✗ 有測試失敗"
    exit 1
fi
