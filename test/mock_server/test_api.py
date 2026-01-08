#!/usr/bin/env python3
"""
DSP Amplifier API 自動測試腳本
測試 Mock Server 的所有 API 端點

使用方式：
    1. 先啟動 mock_server.py
    2. 執行 python test_api.py
"""

import requests
import json
import sys

BASE_URL = "http://localhost:8088"

# 測試結果統計
passed = 0
failed = 0
errors = []

def test(name, condition, detail=""):
    """記錄測試結果"""
    global passed, failed, errors
    if condition:
        passed += 1
        print(f"  ✓ {name}")
    else:
        failed += 1
        errors.append(f"{name}: {detail}")
        print(f"  ✗ {name} - {detail}")

def test_power():
    """測試 Power API"""
    print("\n[Testing Power API]")

    # GET 初始狀態
    r = requests.get(f"{BASE_URL}/DSP/Power")
    test("GET /DSP/Power - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Power - has 'power' field", "power" in data)

    # POST 開啟電源
    r = requests.post(f"{BASE_URL}/DSP/Power", json={"power": True})
    test("POST /DSP/Power (on) - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Power (on) - power is True", data.get("power") == True)

    # GET 確認狀態
    r = requests.get(f"{BASE_URL}/DSP/Power")
    data = r.json()
    test("GET /DSP/Power - power is True", data.get("power") == True)

    # POST 關閉電源
    r = requests.post(f"{BASE_URL}/DSP/Power", json={"power": False})
    data = r.json()
    test("POST /DSP/Power (off) - power is False", data.get("power") == False)

def test_input():
    """測試 Input API"""
    print("\n[Testing Input API]")

    # GET 所有 Input
    r = requests.get(f"{BASE_URL}/DSP/Input")
    test("GET /DSP/Input - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Input - has 16 inputs", len(data.get("inputs", [])) == 16)

    # GET 單一 Input
    r = requests.get(f"{BASE_URL}/DSP/Input/0")
    test("GET /DSP/Input/0 - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Input/0 - has 'mode' field", "mode" in data)
    test("GET /DSP/Input/0 - has 'trim' field", "trim" in data)
    test("GET /DSP/Input/0 - has 'enabled' field", "enabled" in data)

    # POST 更新 Input
    r = requests.post(f"{BASE_URL}/DSP/Input/0", json={
        "mode": 1,
        "trim": -6.0,
        "enabled": False
    })
    test("POST /DSP/Input/0 - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Input/0 - mode updated", data.get("mode") == 1)
    test("POST /DSP/Input/0 - trim updated", data.get("trim") == -6.0)
    test("POST /DSP/Input/0 - enabled updated", data.get("enabled") == False)

    # 測試無效 channel
    r = requests.get(f"{BASE_URL}/DSP/Input/99")
    test("GET /DSP/Input/99 - returns error", r.status_code == 400)

def test_zone():
    """測試 Zone API"""
    print("\n[Testing Zone API]")

    # GET 所有 Zone
    r = requests.get(f"{BASE_URL}/DSP/Zone")
    test("GET /DSP/Zone - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Zone - has 8 zones", len(data.get("zones", [])) == 8)

    # GET 單一 Zone
    r = requests.get(f"{BASE_URL}/DSP/Zone/0")
    test("GET /DSP/Zone/0 - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Zone/0 - has 'volume' field", "volume" in data)
    test("GET /DSP/Zone/0 - has 'inputSels' field", "inputSels" in data)
    test("GET /DSP/Zone/0 - has 'outputSels' field", "outputSels" in data)

    # POST 更新 Zone
    r = requests.post(f"{BASE_URL}/DSP/Zone/0", json={
        "mode": 2,
        "volume": 75,
        "enabled": True,
        "inputSels": 0x000F,
        "outputSels": 0x0003
    })
    test("POST /DSP/Zone/0 - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Zone/0 - volume updated", data.get("volume") == 75)
    test("POST /DSP/Zone/0 - inputSels updated", data.get("inputSels") == 0x000F)

    # 測試無效 zone
    r = requests.get(f"{BASE_URL}/DSP/Zone/99")
    test("GET /DSP/Zone/99 - returns error", r.status_code == 400)

def test_output():
    """測試 Output API"""
    print("\n[Testing Output API]")

    # GET 所有 Output
    r = requests.get(f"{BASE_URL}/DSP/Output")
    test("GET /DSP/Output - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Output - has 10 outputs", len(data.get("outputs", [])) == 10)

    # GET 單一 Output
    r = requests.get(f"{BASE_URL}/DSP/Output/0")
    test("GET /DSP/Output/0 - status 200", r.status_code == 200)
    data = r.json()
    test("GET /DSP/Output/0 - has 'trim' field", "trim" in data)
    test("GET /DSP/Output/0 - has 'delay' field", "delay" in data)
    test("GET /DSP/Output/0 - has 'eq' field", "eq" in data)
    test("GET /DSP/Output/0 - has 5 EQ bands", len(data.get("eq", [])) == 5)

    # POST 更新 Output 基本參數
    r = requests.post(f"{BASE_URL}/DSP/Output/0", json={
        "trim": 3.0,
        "delay": 10,
        "polarity": 1
    })
    test("POST /DSP/Output/0 - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Output/0 - trim updated", data.get("trim") == 3.0)
    test("POST /DSP/Output/0 - delay updated", data.get("delay") == 10)

    # POST 更新 HighPass
    r = requests.post(f"{BASE_URL}/DSP/Output/0/HighPass", json={
        "enabled": True,
        "freq": 100.0,
        "order": 4,
        "shape": 1
    })
    test("POST /DSP/Output/0/HighPass - status 200", r.status_code == 200)

    # POST 更新 LowPass
    r = requests.post(f"{BASE_URL}/DSP/Output/0/LowPass", json={
        "enabled": True,
        "freq": 8000.0,
        "order": 2,
        "shape": 0
    })
    test("POST /DSP/Output/0/LowPass - status 200", r.status_code == 200)

    # POST 更新 EQ
    r = requests.post(f"{BASE_URL}/DSP/Output/0/EQ/0", json={
        "enabled": True,
        "type": 0,
        "freq": 1000.0,
        "gain": 3.0,
        "q": 1.5
    })
    test("POST /DSP/Output/0/EQ/0 - status 200", r.status_code == 200)

    # 驗證更新後的狀態
    r = requests.get(f"{BASE_URL}/DSP/Output/0")
    data = r.json()
    test("GET /DSP/Output/0 - highPass updated", data.get("highPass", {}).get("enabled") == True)
    test("GET /DSP/Output/0 - EQ[0] updated", data.get("eq", [{}])[0].get("enabled") == True)

def test_settings():
    """測試 Settings API"""
    print("\n[Testing Settings API]")

    # POST Save
    r = requests.post(f"{BASE_URL}/DSP/Settings/Save")
    test("POST /DSP/Settings/Save - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Settings/Save - status ok", data.get("status") == "ok")

    # POST Reset
    r = requests.post(f"{BASE_URL}/DSP/Settings/Reset")
    test("POST /DSP/Settings/Reset - status 200", r.status_code == 200)
    data = r.json()
    test("POST /DSP/Settings/Reset - status ok", data.get("status") == "ok")

    # 驗證 Reset 後狀態
    r = requests.get(f"{BASE_URL}/DSP/Power")
    data = r.json()
    test("After Reset - power is False", data.get("power") == False)

    r = requests.get(f"{BASE_URL}/DSP/Zone/0")
    data = r.json()
    test("After Reset - zone volume is 50", data.get("volume") == 50)

def main():
    """執行所有測試"""
    global passed, failed, errors

    print("=" * 60)
    print("DSP Amplifier API 自動測試")
    print("=" * 60)

    # 檢查 server 是否運行
    try:
        requests.get(f"{BASE_URL}/DSP/Power", timeout=2)
    except requests.exceptions.ConnectionError:
        print(f"\n錯誤: 無法連接到 {BASE_URL}")
        print("請先啟動 mock_server.py:")
        print("  python mock_server.py")
        sys.exit(1)

    # 執行測試
    test_power()
    test_input()
    test_zone()
    test_output()
    test_settings()

    # 輸出結果
    print("\n" + "=" * 60)
    print(f"測試結果: {passed} 通過, {failed} 失敗")
    print("=" * 60)

    if errors:
        print("\n失敗的測試:")
        for err in errors:
            print(f"  - {err}")

    sys.exit(0 if failed == 0 else 1)


if __name__ == '__main__':
    main()
