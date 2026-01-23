# DSP Controller API 對應表

本文件整理網頁控制項、JavaScript API、後端 C API 與 DSP Library Function 的完整對應關係。

---

## 1. 網頁控制項與 JavaScript API 對應表

### Dashboard 頁面 (`dashboard.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Power Toggle | `change` | `DSP_API.setPower(isOn)` | 開機/待機切換 |
| Zone Volume Slider | `change` | `DSP_API.setZoneVolume(zoneIndex, volume)` | Zone 音量調整 (0-100) |
| Zone Input Select | `change` | `DSP_API.setZone(zoneIndex, {...})` | Zone 輸入來源選擇 |
| Reset Demo Button | `click` | `DSP_API.resetSettings()` | 重設為預設設定 |

### Input 頁面 (`input.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Trim (dB) | `change` | `DSP_API.setInput(ch, {mode, trim, enabled})` | 輸入增益 (-24 ~ +6 dB) |
| Mode Select | `change` | `DSP_API.setInput(ch, {mode, trim, enabled})` | Mono/Stereo 模式切換 |
| Enabled Toggle | `change` | `DSP_API.setInput(ch, {mode, trim, enabled})` | 啟用/停用輸入通道 |

### Zone 頁面 (`zone.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Volume Slider | `change` | `DSP_API.setZoneVolume(zoneIndex, volume)` | Zone 音量調整 |
| Input Select | `change` | `DSP_API.setZone(zoneIndex, {...})` | 輸入來源選擇 (bitmask) |
| Output Checkboxes | `change` | `DSP_API.setZone(zoneIndex, {...})` | 輸出目標選擇 (bitmask) |

### Output 頁面 (`output.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Trim Toggle + Value | `change` | `DSP_API.setOutputTrim(ch, mode, trim)` | 輸出增益 (-12 ~ +12 dB) |
| Delay Toggle + Value | `change` | `DSP_API.setOutputDelay(ch, mode, delay)` | 延遲時間 (0-30 ms) |
| Polarity Toggle + Select | `change` | `DSP_API.setOutputPolarity(ch, mode, polarity)` | 極性反轉 (Normal/Invert) |
| Limiter Toggle + Value | `change` | `DSP_API.setOutputLimiter(ch, mode, enabled, threshold)` | 限幅器 (0 ~ -24 dB) |
| Pink Noise Toggle | `change` | `DSP_API.setOutputPinkNoise(ch, mode, enabled)` | 粉紅噪音測試 |
| HighPass Toggle + Params | `change` | `DSP_API.setOutputHighPass(ch, mode, enabled, freq, order, shape)` | 高通濾波器 |
| LowPass Toggle + Params | `change` | `DSP_API.setOutputLowPass(ch, mode, enabled, freq, order, shape)` | 低通濾波器 |
| EQ 1-5 Toggle + Params | `change` | `DSP_API.setOutputEQ(ch, mode, eqIndex, enabled, type, freq, gain, q)` | 5 組 EQ |

### Settings 頁面 (`settings.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Save Config Button | `click` | `DSP_API.saveSettings()` | 儲存目前設定到 Flash |
| Factory Reset Button | `click` | `DSP_API.resetSettings()` | 恢復原廠設定 |

### Zone Management 頁面 (`zone-management.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Enabled Toggle | `change` | `DSP_API.setZone(zoneIndex, {...})` | 啟用/停用 Zone |
| Mode Select | `change` | (UI 切換) | Mono/Stereo 模式切換 |

### Output Management 頁面 (`output-management.html`)

| 控制項 | JavaScript 事件 | API 呼叫 | 說明 |
|--------|----------------|----------|------|
| Enabled Toggle | `change` | `DSP_API.setOutputEnabled(ch, mode, enabled)` | 啟用/停用 Output |
| Mode Select | `change` | (UI 切換) | Mono/Stereo 模式切換 |

---

## 2. JavaScript API 與 HTTP 端點對應表

| JavaScript API | HTTP Method | Endpoint | Request Body |
|----------------|-------------|----------|--------------|
| `getPower()` | GET | `/DSP/Power` | - |
| `setPower(powerOn)` | POST | `/DSP/Power` | `{ "power": true/false }` |
| `getAllInputs()` | GET | `/DSP/Input` | - |
| `getInput(ch)` | GET | `/DSP/Input/{ch}` | - |
| `setInput(ch, params)` | POST | `/DSP/Input/{ch}` | `{ "mode", "trim", "enabled" }` |
| `getAllZones()` | GET | `/DSP/Zone` | - |
| `getZone(z)` | GET | `/DSP/Zone/{z}` | - |
| `setZone(z, params)` | POST | `/DSP/Zone/{z}` | `{ "mode", "volume", "enabled", "inputSels", "outputSels" }` |
| `setZoneVolume(z, volume)` | POST | `/DSP/Zone/{z}` | `{ "volume" }` |
| `getAllOutputs()` | GET | `/DSP/Output` | - |
| `getOutput(ch)` | GET | `/DSP/Output/{ch}` | - |
| `setOutputEnabled(ch, mode, enabled)` | POST | `/DSP/Output/{ch}/Enabled` | `{ "mode", "enabled" }` |
| `setOutputTrim(ch, mode, trim)` | POST | `/DSP/Output/{ch}/Trim` | `{ "mode", "trim" }` |
| `setOutputDelay(ch, mode, delay)` | POST | `/DSP/Output/{ch}/Delay` | `{ "mode", "delay" }` |
| `setOutputPolarity(ch, mode, polarity)` | POST | `/DSP/Output/{ch}/Polarity` | `{ "mode", "polarity" }` |
| `setOutputPinkNoise(ch, mode, enabled)` | POST | `/DSP/Output/{ch}/PinkNoise` | `{ "mode", "enabled" }` |
| `setOutputLimiter(ch, mode, enabled, threshold)` | POST | `/DSP/Output/{ch}/Limiter` | `{ "mode", "enabled", "threshold" }` |
| `setOutputHighPass(ch, mode, ...)` | POST | `/DSP/Output/{ch}/HighPass` | `{ "mode", "enabled", "freq", "order", "shape" }` |
| `setOutputLowPass(ch, mode, ...)` | POST | `/DSP/Output/{ch}/LowPass` | `{ "mode", "enabled", "freq", "order", "shape" }` |
| `setOutputEQ(ch, mode, eqIndex, ...)` | POST | `/DSP/Output/{ch}/EQ/{eqIndex}` | `{ "mode", "enabled", "type", "freq", "gain", "q" }` |
| `saveSettings()` | POST | `/DSP/Settings/Save` | - |
| `resetSettings()` | POST | `/DSP/Settings/Reset` | - |

---

## 3. 後端 C API 與 DSP Library Function 對應表

### Power 控制

| C API 函數 | DSP Lib Function | 參數說明 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Power(DSP_POWER_ON)` | `DspPowerOnInit()` | 開機初始化 |
| `DSP_Amplifier_Set_Power(DSP_POWER_OFF)` | `DspPowerOffProcess()` | 關機處理 |

### Input 控制

| C API 函數 | DSP Lib Function | 參數對應 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Input(ch, mode, trim, enabled)` | `SetInputChannel(Channel, Mode, TrimdB, Enabled)` | Channel: 0-15, Mode: MONO_TYPE/STEREO_TYPE, TrimdB: -24~+6, Enabled: 0/1 |

### Zone 控制

| C API 函數 | DSP Lib Function | 參數對應 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Zone(zone, mode, volume, enabled, inputSels, outputSels)` | `SetZone(Zone, Mode, Volume, Enabled, InputSels, OutputSels)` | Zone: 0-7, Volume: 0-100, InputSels/OutputSels: bitmask |
| `DSP_Amplifier_Set_Zone_Volume(zone, volume)` | `SetZone(...)` | 僅更新 Volume 參數 |

### Output 基礎參數

| C API 函數 | DSP Lib Function | 參數對應 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Output_Enable(ch, mode, enabled)` | `SetOutputEnable(Channel, Enabled, Mode)` | Channel: 0-9, Enabled: 0/1 |
| `DSP_Amplifier_Set_Output_Trim(ch, mode, trim)` | `SetOutputTrim(Channel, Mode, Trim)` | Trim: -12~+12 dB |
| `DSP_Amplifier_Set_Output_Delay(ch, mode, delay)` | `SetOutputDelay(Channel, Mode, Delay)` | Delay: 0-30 ms |
| `DSP_Amplifier_Set_Output_Polarity(ch, mode, polarity)` | `SetOutputPolarity(Channel, Mode, Polarity)` | Polarity: 0=Normal, 1=Inverted |
| `DSP_Amplifier_Set_Output_PinkNoise(ch, mode, enabled)` | `SetOutputPinkNoise(Channel, Mode, Enabled)` | Enabled: 0/1 |
| `DSP_Amplifier_Set_Output_Limiter(ch, mode, enabled, threshold)` | `SetOutputLimiter(Channel, Mode, Enabled, LimiterdB)` | LimiterdB: 0~-24 dB |

### Output 濾波器

| C API 函數 | DSP Lib Function | 參數對應 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Output_HighPass(ch, mode, enabled, freq, order, shape)` | `SetOutputHighPass(Channel, Enabled, Mode, Freq, Order, Shape)` | Freq: 0-24000 Hz, Order: 2/4, Shape: Butterworth(0)/Linkwitz-Riley(1) |
| `DSP_Amplifier_Set_Output_LowPass(ch, mode, enabled, freq, order, shape)` | `SetOutputLowPass(Channel, Enabled, Mode, Freq, Order, Shape)` | 同上 |

### Output EQ

| C API 函數 | DSP Lib Function | 參數對應 |
|------------|------------------|----------|
| `DSP_Amplifier_Set_Output_EQ(ch, mode, eq_index, enabled, type, freq, gain, q)` | `SetOutputEQ(Channel, Enabled, Mode, eq, Type, Freq, Gain, Q)` | eq: 0-4 (EQ1-EQ5), Type: Peaking(0)/LowShelf(1)/HighShelf(2)/LowPass(3)/HighPass(4), Freq: 0-24000 Hz, Gain: dB, Q: 0.1-8 |

### 定時任務

| C API 函數 | DSP Lib Function | 說明 |
|------------|------------------|------|
| `DSP_Job_Timer_Start()` | 啟動 Timer 呼叫 `JobPer20ms()` | 每 20ms 執行一次 |
| `DSP_Job_Timer_Stop()` | 停止 Timer | - |

### 設定持久化

| C API 函數 | DSP Lib Function | 說明 |
|------------|------------------|------|
| `DSP_Settings_Save()` | (Flash 操作) | 儲存到 Flash Sector 7 |
| `DSP_Settings_Load()` | (Flash 操作) | 從 Flash 載入設定 |
| `DSP_Settings_Reset()` | (初始化預設值) | 重設為預設設定 |

---

## 4. 列舉值對應表

### Mode (模式)

| JavaScript | C API | DSP Lib |
|------------|-------|---------|
| `'Mono'` / `1` | `1` | `MONO_TYPE` |
| `'Stereo'` / `2` | `2` | `STEREO_TYPE` |

### Filter Shape (濾波器形狀)

| JavaScript | C API | DSP Lib |
|------------|-------|---------|
| `'butterworth'` / `0` | `FILTER_BUTTERWORTH` | `Butterworth` (0) |
| `'linkwitz-riley'` / `1` | `FILTER_LINKWITZ_RILEY` | `Linkwitz_Riley` (1) |

### Filter Order (濾波器階數)

| JavaScript | C API | DSP Lib |
|------------|-------|---------|
| `2` | `FILTER_ORDER_2ND` | `Order_2nd` |
| `4` | `FILTER_ORDER_4TH` | `Order_4th` |

### EQ Type (EQ 類型)

| JavaScript | C API | DSP Lib |
|------------|-------|---------|
| `'peaking'` / `0` | `EQ_SHAPE_PEAKING` | `Peaking` |
| `'lowshelf'` / `1` | `EQ_SHAPE_LOWSHELF` | `LowShelf` |
| `'highshelf'` / `2` | `EQ_SHAPE_HIGHSHELF` | `HighShelf` |
| `'eqLowpass'` / `3` | `EQ_SHAPE_LOWPASS` | `EQLowPass` |
| `'eqHighpass'` / `4` | `EQ_SHAPE_HIGHPASS` | `EQHighPass` |

---

## 5. 相關檔案位置

| 類型 | 檔案路徑 |
|------|----------|
| JavaScript API | `html/assets/js/app.js` |
| C API Header | `src/APP/DSP_Amplifier_API.h` |
| C API Implementation | `src/APP/DSP_Amplifier_API.c` |
| HTTP Handler | `src/APP/DSP_Amplifier_APP.c` |
| DSP Lib Header | `lib/Function.h` |
| DSP Lib Types | `lib/System.h` |
| DSP Library | `lib/lib_DSP_V1.02.a` |

---

*文件更新日期: 2026-01-16*
