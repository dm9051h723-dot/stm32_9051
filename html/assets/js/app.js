// 頁面載入時立即恢復主題設定（在 DOM 載入前執行）
const savedTheme = localStorage.getItem('theme');
if (savedTheme) {
  document.documentElement.setAttribute('data-theme', savedTheme);
}

// ==================== DSP API 連接模組 ====================
const DSP_API = {
  baseUrl: '',

  handleError(error, context) {
    console.error(`[DSP_API] ${context}:`, error);
  },

  async request(url, options = {}) {
    try {
      const response = await fetch(this.baseUrl + url, {
        headers: { 'Content-Type': 'application/json', ...options.headers },
        ...options
      });
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      return await response.json();
    } catch (error) {
      this.handleError(error, `${options.method || 'GET'} ${url}`);
      throw error;
    }
  },

  // Power API
  async getPower() { return this.request('/DSP/Power'); },
  async setPower(powerOn) {
    return this.request('/DSP/Power', { method: 'POST', body: JSON.stringify({ power: powerOn }) });
  },

  // Input API
  async getAllInputs() { return this.request('/DSP/Input'); },
  async getInput(ch) { return this.request(`/DSP/Input/${ch}`); },
  async setInput(ch, { mode, trim, enabled }) {
    return this.request(`/DSP/Input/${ch}`, {
      method: 'POST', body: JSON.stringify({ mode, trim, enabled: enabled ? 1 : 0 })
    });
  },

  // Zone API
  async getAllZones() { return this.request('/DSP/Zone'); },
  async getZone(z) { return this.request(`/DSP/Zone/${z}`); },
  async setZone(z, { mode, volume, enabled, inputSels, outputSels }) {
    return this.request(`/DSP/Zone/${z}`, {
      method: 'POST', body: JSON.stringify({ mode, volume, enabled: enabled ? 1 : 0, inputSels, outputSels })
    });
  },
  async setZoneVolume(z, volume) {
    return this.request(`/DSP/Zone/${z}`, { method: 'POST', body: JSON.stringify({ volume }) });
  },

  // Output API
  async getAllOutputs() { return this.request('/DSP/Output'); },
  async getOutput(ch) { return this.request(`/DSP/Output/${ch}`); },
  async setOutputTrim(ch, mode, trim) {
    return this.request(`/DSP/Output/${ch}/Trim`, { method: 'POST', body: JSON.stringify({ mode, trim }) });
  },
  async setOutputDelay(ch, mode, delay) {
    return this.request(`/DSP/Output/${ch}/Delay`, { method: 'POST', body: JSON.stringify({ mode, delay }) });
  },
  async setOutputPolarity(ch, mode, polarity) {
    return this.request(`/DSP/Output/${ch}/Polarity`, { method: 'POST', body: JSON.stringify({ mode, polarity }) });
  },
  async setOutputPinkNoise(ch, mode, enabled) {
    return this.request(`/DSP/Output/${ch}/PinkNoise`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0 }) });
  },
  async setOutputEnabled(ch, mode, enabled) {
    return this.request(`/DSP/Output/${ch}/Enabled`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0 }) });
  },
  async setOutputLimiter(ch, mode, enabled, threshold) {
    return this.request(`/DSP/Output/${ch}/Limiter`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, threshold }) });
  },
  async setOutputHighPass(ch, mode, enabled, freq, order, shape) {
    return this.request(`/DSP/Output/${ch}/HighPass`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, freq, order, shape }) });
  },
  async setOutputLowPass(ch, mode, enabled, freq, order, shape) {
    return this.request(`/DSP/Output/${ch}/LowPass`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, freq, order, shape }) });
  },
  async setOutputEQ(ch, mode, eqIndex, enabled, type, freq, gain, q) {
    return this.request(`/DSP/Output/${ch}/EQ/${eqIndex}`, { method: 'POST', body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, type, freq, gain, q }) });
  },

  // Settings API
  async saveSettings() { return this.request('/DSP/Settings/Save', { method: 'POST', body: '{}' }); },
  async resetSettings() { return this.request('/DSP/Settings/Reset', { method: 'POST', body: '{}' }); },

  // Debug/State API
  async getState() { return this.request('/DSP/State'); },
  async getRegisters() { return this.request('/DSP/Registers'); },
  async getParameters() { return this.request('/DSP/Parameters'); }
};

// ==================== 頁面初始化函式 ====================

// Dashboard 頁面初始化
async function initDashboardPage() {
  console.log('[Dashboard] Initializing...');

  // 載入 Power 狀態
  try {
    const powerData = await DSP_API.getPower();
    const powerToggle = document.querySelector('.toggle.toggle-success');
    const powerLabel = powerToggle?.parentElement?.querySelector('span.text-sm');
    if (powerToggle && powerData) {
      // 後端回傳 { "power": true/false }
      powerToggle.checked = powerData.power === true;
      if (powerLabel) powerLabel.textContent = powerToggle.checked ? 'On' : 'Standby';
      console.log('[Dashboard] Power loaded:', powerData.power);
    }
  } catch (e) { console.log('[Dashboard] Power load failed, using defaults'); }

  // 載入 Zone 狀態
  try {
    const zonesData = await DSP_API.getAllZones();
    // 後端回傳 { "count": 8, "zones": [...] }
    if (zonesData.zones && Array.isArray(zonesData.zones)) {
      zonesData.zones.forEach((zone) => {
        const zoneNum = zone.zone + 1; // API 回傳 0-based index
        const rangeInput = document.querySelector(`input.range[data-zone="${zoneNum}"]`);
        const valueDisplay = document.querySelector(`.tabular-nums[data-zone="${zoneNum}"]`);
        if (rangeInput) rangeInput.value = zone.volume;
        if (valueDisplay) valueDisplay.textContent = zone.volume;
      });
      console.log('[Dashboard] Zones loaded:', zonesData.zones.length);
    }
  } catch (e) { console.log('[Dashboard] Zones load failed, using defaults'); }
}

// Input 頁面初始化
async function initInputPage() {
  console.log('[Input] Initializing...');

  try {
    const inputsData = await DSP_API.getAllInputs();
    // 後端回傳 { "count": 16, "channels": [...] }
    if (inputsData.channels && Array.isArray(inputsData.channels)) {
      const cards = document.querySelectorAll('.card.bg-base-100');
      inputsData.channels.forEach((input, index) => {
        // 更新對應的 card (每兩個 channel 一個 card，Stereo 模式)
        const cardIndex = Math.floor(index / 2);
        const card = cards[cardIndex];
        if (card && index % 2 === 0) {
          const trimInput = card.querySelector('input[type="number"][min="-24"]');
          const modeSelect = card.querySelector('select');
          const enabledToggle = card.querySelector('.toggle.toggle-success');

          if (trimInput) trimInput.value = input.trim_dB || 0;
          if (modeSelect) modeSelect.value = input.mode === 1 ? 'Mono' : 'Stereo';
          if (enabledToggle) enabledToggle.checked = !!input.enabled;  // 後端回傳 boolean
        }
      });
      console.log('[Input] Channels loaded:', inputsData.channels.length);
    }
  } catch (e) { console.log('[Input] Load failed, using defaults'); }
}

// Zone 頁面初始化
async function initZonePage() {
  console.log('[Zone] Initializing...');

  try {
    const zonesData = await DSP_API.getAllZones();
    // 後端回傳 { "count": 8, "zones": [...] }
    if (zonesData.zones && Array.isArray(zonesData.zones)) {
      const cards = document.querySelectorAll('.card.bg-base-100');
      zonesData.zones.forEach((zone, index) => {
        const card = cards[index];
        if (card) {
          // Volume
          const rangeInput = card.querySelector('input.range');
          const valueDisplay = card.querySelector('.tabular-nums');
          if (rangeInput) rangeInput.value = zone.volume;
          if (valueDisplay) valueDisplay.textContent = zone.volume;

          // Mode (Stereo/Mono)
          const modeSelect = card.querySelector('select');
          if (modeSelect) modeSelect.value = zone.mode === 1 ? 'Mono' : 'Stereo';

          // Enabled toggle
          const enabledToggle = card.querySelector('.toggle.toggle-success');
          if (enabledToggle) enabledToggle.checked = !!zone.enabled;  // 後端回傳 boolean
        }
      });
      console.log('[Zone] Zones loaded:', zonesData.zones.length);
    }
  } catch (e) { console.log('[Zone] Load failed, using defaults'); }
}

// Output 頁面初始化
async function initOutputPage() {
  console.log('[Output] Initializing...');

  try {
    const outputsData = await DSP_API.getAllOutputs();
    // 後端回傳 { "count": 10, "outputs": [...] }
    if (outputsData.outputs && Array.isArray(outputsData.outputs)) {
      const cards = document.querySelectorAll('.card.bg-base-100');
      outputsData.outputs.forEach((output, index) => {
        // 每兩個 channel 一個 card (Stereo 模式)
        const cardIndex = Math.floor(index / 2);
        const card = cards[cardIndex];
        if (card && index % 2 === 0) {
          // HighPass 濾波器
          const hpToggle = card.querySelector('input[data-parameter="highpass"]');
          const hpFreq = card.querySelector('input[data-parameter="highpass"][data-parameter-type="frequency"]');
          const hpOrder = card.querySelector('select[data-parameter="highpass"][data-parameter-type="order"]');
          const hpShape = card.querySelector('select[data-parameter="highpass"][data-parameter-type="shape"]');
          if (hpToggle) hpToggle.checked = !!output.highpass?.enabled;  // 後端回傳 boolean
          if (hpFreq) hpFreq.value = output.highpass?.freq || 80;
          if (hpOrder) hpOrder.value = output.highpass?.order || 2;
          if (hpShape) hpShape.value = output.highpass?.shape === 1 ? 'linkwitz-riley' : 'butterworth';

          // LowPass 濾波器
          const lpToggle = card.querySelector('input[data-parameter="lowpass"]');
          const lpFreq = card.querySelector('input[data-parameter="lowpass"][data-parameter-type="frequency"]');
          const lpOrder = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="order"]');
          const lpShape = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="shape"]');
          if (lpToggle) lpToggle.checked = !!output.lowpass?.enabled;  // 後端回傳 boolean
          if (lpFreq) lpFreq.value = output.lowpass?.freq || 2000;
          if (lpOrder) lpOrder.value = output.lowpass?.order || 2;
          if (lpShape) lpShape.value = output.lowpass?.shape === 1 ? 'linkwitz-riley' : 'butterworth';

          // EQ 1-5
          if (output.eq && Array.isArray(output.eq)) {
            output.eq.forEach((eq, eqIdx) => {
              const eqNum = eqIdx + 1;
              const eqToggle = card.querySelector(`input[data-parameter="eq${eqNum}"]`);
              const eqType = card.querySelector(`select[data-parameter="eq${eqNum}"][data-parameter-type="type"]`);
              const eqFreq = card.querySelector(`input[data-parameter="eq${eqNum}"][data-parameter-type="frequency"]`);
              const eqGain = card.querySelector(`input[data-parameter="eq${eqNum}"][data-parameter-type="gain"]`);
              const eqQ = card.querySelector(`input[data-parameter="eq${eqNum}"][data-parameter-type="q"]`);

              if (eqToggle) eqToggle.checked = !!eq.enabled;  // 後端回傳 boolean
              if (eqFreq) eqFreq.value = eq.freq || 1000;
              if (eqGain) eqGain.value = eq.gain || 0;
              if (eqQ) eqQ.value = eq.q || 1;
              if (eqType) {
                const typeMap = { 0: 'peaking', 1: 'lowshelf', 2: 'highshelf', 3: 'eqLowpass', 4: 'eqHighpass' };
                eqType.value = typeMap[eq.type] || 'peaking';
              }
            });
          }
        }
      });
      console.log('[Output] Outputs loaded:', outputsData.outputs.length);
    }
  } catch (e) { console.log('[Output] Load failed, using defaults'); }
}

// Settings 頁面初始化
async function initSettingsPage() {
  console.log('[Settings] Initializing...');

  // 取得三個 pre 元素
  const statePreEl = document.getElementById('internal-ui-state-pre');
  const registersPreEl = document.getElementById('dsp-registers-pre');
  const parametersPreEl = document.getElementById('dsp-parameters-pre');

  // 並行載入三個 API
  try {
    const [stateData, registersData, parametersData] = await Promise.all([
      DSP_API.getState().catch(e => ({ error: 'Failed to load state' })),
      DSP_API.getRegisters().catch(e => ({ error: 'Failed to load registers' })),
      DSP_API.getParameters().catch(e => ({ error: 'Failed to load parameters' }))
    ]);

    // 更新 Internal UI State
    if (statePreEl) {
      statePreEl.textContent = JSON.stringify(stateData, null, 2);
      console.log('[Settings] Internal UI State loaded');
    }

    // 更新 DSP Register Addresses
    if (registersPreEl) {
      registersPreEl.textContent = JSON.stringify(registersData, null, 2);
      console.log('[Settings] DSP Registers loaded');
    }

    // 更新 DSP Parameters
    if (parametersPreEl) {
      parametersPreEl.textContent = JSON.stringify(parametersData, null, 2);
      console.log('[Settings] DSP Parameters loaded');
    }

  } catch (e) {
    console.error('[Settings] Failed to load debug data:', e);
  }
}

// ==================== 事件綁定函式 ====================

// 綁定 Dashboard 事件
function bindDashboardEvents() {
  // Power Toggle
  const powerToggle = document.querySelector('.toggle.toggle-success');
  const powerLabel = powerToggle?.parentElement?.querySelector('span.text-sm');

  if (powerToggle) {
    powerToggle.addEventListener('change', async function() {
      const isOn = this.checked;
      if (powerLabel) powerLabel.textContent = isOn ? 'On' : 'Standby';

      try {
        await DSP_API.setPower(isOn);
        console.log('[Dashboard] Power set to:', isOn ? 'On' : 'Standby');
      } catch (e) {
        console.error('[Dashboard] Power set failed');
        this.checked = !isOn;
        if (powerLabel) powerLabel.textContent = !isOn ? 'On' : 'Standby';
      }
    });
  }

  // Zone Volume Sliders (使用新 API)
  const zoneRanges = document.querySelectorAll('input.range[data-zone]');
  zoneRanges.forEach(rangeInput => {
    const zoneNumber = parseInt(rangeInput.getAttribute('data-zone'));
    const zoneIndex = zoneNumber - 1;

    rangeInput.addEventListener('change', async function() {
      const volume = parseInt(this.value);
      try {
        await DSP_API.setZoneVolume(zoneIndex, volume);
        console.log(`[Dashboard] Zone ${zoneNumber} volume set to:`, volume);
      } catch (e) {
        console.error(`[Dashboard] Zone ${zoneNumber} volume set failed`);
      }
    });
  });

  // Zone Input Select (Dashboard 頁面的 Zone 卡片上的 Input 選擇下拉選單)
  const zoneCards = document.querySelectorAll('.card.bg-base-100');
  zoneCards.forEach((card, cardIndex) => {
    const zoneIndex = cardIndex;  // Dashboard 顯示 Zone 1-4, 對應 API index 0-3
    const inputSelect = card.querySelector('select.select-bordered');

    if (inputSelect) {
      inputSelect.addEventListener('change', async function() {
        // 計算 inputSels bitmask
        let inputSels = 0;
        if (this.value !== '') {
          const inputChannel = parseInt(this.value);
          // Stereo 模式：選擇的 channel 和下一個 channel
          inputSels = (1 << inputChannel) | (1 << (inputChannel + 1));
        }

        // 取得目前的 volume
        const rangeInput = card.querySelector('input.range[data-zone]');
        const volume = rangeInput ? parseInt(rangeInput.value) : 50;

        try {
          await DSP_API.setZone(zoneIndex, { mode: 2, volume, enabled: true, inputSels, outputSels: 0 });
          console.log(`[Dashboard] Zone ${zoneIndex + 1} input set to channel:`, this.value || 'None');
        } catch (e) {
          console.error(`[Dashboard] Zone ${zoneIndex + 1} input set failed`);
        }
      });
    }
  });

  // Reset Demo Button
  const resetButtons = document.querySelectorAll('.btn.btn-warning');
  resetButtons.forEach(btn => {
    if (btn.textContent.includes('Reset')) {
      btn.addEventListener('click', async function() {
        if (confirm('確定要重設為預設設定嗎？')) {
          try {
            await DSP_API.resetSettings();
            console.log('[Dashboard] Settings reset successfully');
            location.reload();
          } catch (e) {
            console.error('[Dashboard] Settings reset failed');
            alert('重設失敗，請稍後再試');
          }
        }
      });
    }
  });
}

// 綁定 Input 頁面事件
function bindInputEvents() {
  const cards = document.querySelectorAll('.card.bg-base-100');

  cards.forEach((card, cardIndex) => {
    const channel = cardIndex * 2;
    const trimInput = card.querySelector('input[type="number"][min="-24"]');
    const modeSelect = card.querySelector('select');
    const enabledToggle = card.querySelector('.toggle.toggle-success');

    if (trimInput) {
      trimInput.addEventListener('change', async function() {
        const trim = parseFloat(this.value);
        const mode = modeSelect?.value === 'Mono' ? 1 : 2;
        const enabled = enabledToggle?.checked ?? true;

        try {
          await DSP_API.setInput(channel, { mode, trim, enabled });
          console.log(`[Input] Ch${channel} trim set to:`, trim);
        } catch (e) { console.error(`[Input] Ch${channel} set failed`); }
      });
    }

    if (modeSelect) {
      modeSelect.addEventListener('change', async function() {
        const mode = this.value === 'Mono' ? 1 : 2;
        const trim = parseFloat(trimInput?.value) || 0;
        const enabled = enabledToggle?.checked ?? true;

        try {
          await DSP_API.setInput(channel, { mode, trim, enabled });
          console.log(`[Input] Ch${channel} mode set to:`, this.value);
        } catch (e) { console.error(`[Input] Ch${channel} set failed`); }
      });
    }

    if (enabledToggle) {
      enabledToggle.addEventListener('change', async function() {
        const enabled = this.checked;
        const mode = modeSelect?.value === 'Mono' ? 1 : 2;
        const trim = parseFloat(trimInput?.value) || 0;

        try {
          await DSP_API.setInput(channel, { mode, trim, enabled });
          console.log(`[Input] Ch${channel} enabled set to:`, enabled);
        } catch (e) { console.error(`[Input] Ch${channel} set failed`); }
      });
    }
  });
}

// 綁定 Zone 頁面事件
function bindZoneEvents() {
  const cards = document.querySelectorAll('.card.bg-base-100');

  cards.forEach((card, zoneIndex) => {
    const rangeInput = card.querySelector('input.range');
    const inputSelect = card.querySelector('select');  // Input 選擇下拉選單
    const outputCheckboxes = card.querySelectorAll('.checkbox.checkbox-primary');  // Output 勾選框

    // Helper: 取得目前 Zone 的所有設定並發送 API
    async function sendZoneSettings() {
      const volume = parseInt(rangeInput?.value) || 50;
      const mode = 2;  // Stereo
      const enabled = true;

      // 計算 inputSels bitmask
      let inputSels = 0;
      if (inputSelect && inputSelect.value !== '') {
        const inputChannel = parseInt(inputSelect.value);
        // Stereo 模式：選擇的 channel 和下一個 channel
        inputSels = (1 << inputChannel) | (1 << (inputChannel + 1));
      }

      // 計算 outputSels bitmask
      let outputSels = 0;
      outputCheckboxes.forEach((checkbox, idx) => {
        if (checkbox.checked) {
          // Stereo 模式：每個勾選框代表兩個 channel
          const outputChannel = idx * 2;
          outputSels |= (1 << outputChannel) | (1 << (outputChannel + 1));
        }
      });

      try {
        await DSP_API.setZone(zoneIndex, { mode, volume, enabled, inputSels, outputSels });
        console.log(`[Zone] Zone ${zoneIndex} set: vol=${volume}, in=0x${inputSels.toString(16)}, out=0x${outputSels.toString(16)}`);
      } catch (e) {
        console.error(`[Zone] Zone ${zoneIndex} set failed`);
      }
    }

    // Volume slider 事件
    if (rangeInput) {
      rangeInput.addEventListener('change', async function() {
        const volume = parseInt(this.value);
        try {
          await DSP_API.setZoneVolume(zoneIndex, volume);
          console.log(`[Zone] Zone ${zoneIndex} volume set to:`, volume);
        } catch (e) { console.error(`[Zone] Zone ${zoneIndex} volume set failed`); }
      });
    }

    // Input 選擇事件
    if (inputSelect) {
      inputSelect.addEventListener('change', sendZoneSettings);
    }

    // Output 勾選框事件
    outputCheckboxes.forEach(checkbox => {
      checkbox.addEventListener('change', sendZoneSettings);
    });
  });
}

// 綁定 Output 頁面事件
function bindOutputEvents() {
  const cards = document.querySelectorAll('.card.bg-base-100');

  cards.forEach((card, cardIndex) => {
    const outputChannel = cardIndex * 2;

    // Helper: 取得 HighPass 參數並發送 API
    async function sendHighPass() {
      const toggle = card.querySelector('input[data-parameter="highpass"]');
      const freqInput = card.querySelector('input[data-parameter="highpass"][data-parameter-type="frequency"]');
      const orderSelect = card.querySelector('select[data-parameter="highpass"][data-parameter-type="order"]');
      const shapeSelect = card.querySelector('select[data-parameter="highpass"][data-parameter-type="shape"]');

      const enabled = toggle?.checked || false;
      const freq = parseFloat(freqInput?.value) || 80;
      const order = parseInt(orderSelect?.value) || 2;
      const shape = shapeSelect?.value === 'linkwitz-riley' ? 1 : 0;

      try {
        await DSP_API.setOutputHighPass(outputChannel, 2, enabled, freq, order, shape);
        console.log(`[Output] Ch${outputChannel} highpass set`);
      } catch (e) { console.error(`[Output] Ch${outputChannel} highpass set failed`); }
    }

    // Helper: 取得 LowPass 參數並發送 API
    async function sendLowPass() {
      const toggle = card.querySelector('input[data-parameter="lowpass"]');
      const freqInput = card.querySelector('input[data-parameter="lowpass"][data-parameter-type="frequency"]');
      const orderSelect = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="order"]');
      const shapeSelect = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="shape"]');

      const enabled = toggle?.checked || false;
      const freq = parseFloat(freqInput?.value) || 2000;
      const order = parseInt(orderSelect?.value) || 2;
      const shape = shapeSelect?.value === 'linkwitz-riley' ? 1 : 0;

      try {
        await DSP_API.setOutputLowPass(outputChannel, 2, enabled, freq, order, shape);
        console.log(`[Output] Ch${outputChannel} lowpass set`);
      } catch (e) { console.error(`[Output] Ch${outputChannel} lowpass set failed`); }
    }

    // Helper: 取得 EQ 參數並發送 API
    async function sendEQ(eqIndex) {
      const toggle = card.querySelector(`input[data-parameter="eq${eqIndex}"]`);
      const typeSelect = card.querySelector(`select[data-parameter="eq${eqIndex}"][data-parameter-type="type"]`);
      const freqInput = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="frequency"]`);
      const gainInput = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="gain"]`);
      const qInput = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="q"]`);

      const enabled = toggle?.checked || false;
      const typeMap = { 'peaking': 0, 'lowshelf': 1, 'highshelf': 2, 'eqLowpass': 3, 'eqHighpass': 4 };
      const type = typeMap[typeSelect?.value] || 0;
      const freq = parseFloat(freqInput?.value) || 1000;
      const gain = parseFloat(gainInput?.value) || 0;
      const q = parseFloat(qInput?.value) || 1;

      try {
        await DSP_API.setOutputEQ(outputChannel, 2, eqIndex - 1, enabled, type, freq, gain, q);
        console.log(`[Output] Ch${outputChannel} EQ${eqIndex} set`);
      } catch (e) { console.error(`[Output] Ch${outputChannel} EQ${eqIndex} set failed`); }
    }

    // HighPass 事件綁定 (toggle + 所有參數)
    const hpToggle = card.querySelector('input[data-parameter="highpass"]');
    const hpFreq = card.querySelector('input[data-parameter="highpass"][data-parameter-type="frequency"]');
    const hpOrder = card.querySelector('select[data-parameter="highpass"][data-parameter-type="order"]');
    const hpShape = card.querySelector('select[data-parameter="highpass"][data-parameter-type="shape"]');
    if (hpToggle) hpToggle.addEventListener('change', sendHighPass);
    if (hpFreq) hpFreq.addEventListener('change', sendHighPass);
    if (hpOrder) hpOrder.addEventListener('change', sendHighPass);
    if (hpShape) hpShape.addEventListener('change', sendHighPass);

    // LowPass 事件綁定 (toggle + 所有參數)
    const lpToggle = card.querySelector('input[data-parameter="lowpass"]');
    const lpFreq = card.querySelector('input[data-parameter="lowpass"][data-parameter-type="frequency"]');
    const lpOrder = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="order"]');
    const lpShape = card.querySelector('select[data-parameter="lowpass"][data-parameter-type="shape"]');
    if (lpToggle) lpToggle.addEventListener('change', sendLowPass);
    if (lpFreq) lpFreq.addEventListener('change', sendLowPass);
    if (lpOrder) lpOrder.addEventListener('change', sendLowPass);
    if (lpShape) lpShape.addEventListener('change', sendLowPass);

    // EQ 1-5 事件綁定 (toggle + 所有參數)
    for (let eqIndex = 1; eqIndex <= 5; eqIndex++) {
      const eqToggle = card.querySelector(`input[data-parameter="eq${eqIndex}"]`);
      const eqType = card.querySelector(`select[data-parameter="eq${eqIndex}"][data-parameter-type="type"]`);
      const eqFreq = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="frequency"]`);
      const eqGain = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="gain"]`);
      const eqQ = card.querySelector(`input[data-parameter="eq${eqIndex}"][data-parameter-type="q"]`);

      const sendThisEQ = () => sendEQ(eqIndex);
      if (eqToggle) eqToggle.addEventListener('change', sendThisEQ);
      if (eqType) eqType.addEventListener('change', sendThisEQ);
      if (eqFreq) eqFreq.addEventListener('change', sendThisEQ);
      if (eqGain) eqGain.addEventListener('change', sendThisEQ);
      if (eqQ) eqQ.addEventListener('change', sendThisEQ);
    }

    // Trim 事件綁定 (toggle + 數值)
    const trimToggle = card.querySelector('input[data-parameter="trim"]');
    const trimLabel = card.querySelector('label[data-parameter="trim"]');
    const trimInput = trimLabel?.querySelector('input[type="number"]');

    async function sendTrim() {
      const enabled = trimToggle?.checked || false;
      const trim = parseFloat(trimInput?.value) || 0;
      if (enabled) {
        try {
          await DSP_API.setOutputTrim(outputChannel, 2, trim);
          console.log(`[Output] Ch${outputChannel} trim set to:`, trim);
        } catch (e) { console.error(`[Output] Ch${outputChannel} trim set failed`); }
      }
    }

    if (trimToggle) trimToggle.addEventListener('change', sendTrim);
    if (trimInput) trimInput.addEventListener('change', sendTrim);

    // Delay 事件綁定 (toggle + 數值)
    const delayToggle = card.querySelector('input[data-parameter="delay"]');
    const delayLabel = card.querySelector('label[data-parameter="delay"]');
    const delayInput = delayLabel?.querySelector('input[type="number"]');

    async function sendDelay() {
      const enabled = delayToggle?.checked || false;
      const delay = parseInt(delayInput?.value) || 0;
      if (enabled) {
        try {
          await DSP_API.setOutputDelay(outputChannel, 2, delay);
          console.log(`[Output] Ch${outputChannel} delay set to:`, delay);
        } catch (e) { console.error(`[Output] Ch${outputChannel} delay set failed`); }
      }
    }

    if (delayToggle) delayToggle.addEventListener('change', sendDelay);
    if (delayInput) delayInput.addEventListener('change', sendDelay);

    // Polarity 事件綁定 (toggle + 選擇)
    const polarityToggle = card.querySelector('input[data-parameter="polarity"]');
    const polarityLabel = card.querySelector('label[data-parameter="polarity"]');
    const polaritySelect = polarityLabel?.querySelector('select');

    async function sendPolarity() {
      const enabled = polarityToggle?.checked || false;
      const polarity = polaritySelect?.value === 'invert' ? 1 : 0;
      if (enabled) {
        try {
          await DSP_API.setOutputPolarity(outputChannel, 2, polarity);
          console.log(`[Output] Ch${outputChannel} polarity set to:`, polaritySelect?.value);
        } catch (e) { console.error(`[Output] Ch${outputChannel} polarity set failed`); }
      }
    }

    if (polarityToggle) polarityToggle.addEventListener('change', sendPolarity);
    if (polaritySelect) polaritySelect.addEventListener('change', sendPolarity);

    // Limiter 事件綁定 (toggle + 數值)
    const limiterToggle = card.querySelector('input[data-parameter="limiter"]');
    const limiterLabel = card.querySelector('label[data-parameter="limiter"]');
    const limiterInput = limiterLabel?.querySelector('input[type="number"]');

    async function sendLimiter() {
      const enabled = limiterToggle?.checked || false;
      const threshold = parseFloat(limiterInput?.value) || 0;
      try {
        await DSP_API.setOutputLimiter(outputChannel, 2, enabled, threshold);
        console.log(`[Output] Ch${outputChannel} limiter set: enabled=${enabled}, threshold=${threshold}`);
      } catch (e) { console.error(`[Output] Ch${outputChannel} limiter set failed`); }
    }

    if (limiterToggle) limiterToggle.addEventListener('change', sendLimiter);
    if (limiterInput) limiterInput.addEventListener('change', sendLimiter);

    // Pink Noise 事件綁定
    const pinkNoiseToggle = card.querySelector('input[data-parameter="pinknoise"]');
    if (pinkNoiseToggle) {
      pinkNoiseToggle.addEventListener('change', async function() {
        const enabled = this.checked;
        try {
          await DSP_API.setOutputPinkNoise(outputChannel, 2, enabled);
          console.log(`[Output] Ch${outputChannel} pink noise set to:`, enabled);
        } catch (e) { console.error(`[Output] Ch${outputChannel} pink noise set failed`); }
      });
    }
  });
}

// 綁定 Settings 頁面事件
function bindSettingsEvents() {
  // Save Config 按鈕
  const buttons = document.querySelectorAll('.btn.btn-primary.btn-sm');
  buttons.forEach(btn => {
    if (btn.textContent.includes('Save Config')) {
      btn.addEventListener('click', async function() {
        try {
          await DSP_API.saveSettings();
          console.log('[Settings] Configuration saved');
          alert('設定已儲存');
        } catch (e) {
          console.error('[Settings] Save failed');
          alert('儲存失敗，請稍後再試');
        }
      });
    }
  });

  // Factory Reset 按鈕
  const resetButtons = document.querySelectorAll('.btn.btn-warning.btn-sm');
  resetButtons.forEach(btn => {
    if (btn.textContent.includes('Factory Reset')) {
      btn.addEventListener('click', async function() {
        if (confirm('確定要恢復原廠設定嗎？這將清除所有自訂設定。')) {
          try {
            await DSP_API.resetSettings();
            console.log('[Settings] Factory reset completed');
            alert('已恢復原廠設定');
            location.reload();
          } catch (e) {
            console.error('[Settings] Reset failed');
            alert('重設失敗，請稍後再試');
          }
        }
      });
    }
  });
}

// 所有功能整合到一個 DOMContentLoaded 事件監聽器
document.addEventListener('DOMContentLoaded', async function () {
  // 獲取當前頁面類型
  const currentPage = document.body.getAttribute('data-page');
  console.log('[App] Current page:', currentPage);

  // 根據頁面類型初始化和綁定事件
  switch (currentPage) {
    case 'dashboard':
      await initDashboardPage();
      bindDashboardEvents();
      break;
    case 'input':
      await initInputPage();
      bindInputEvents();
      break;
    case 'zone':
      await initZonePage();
      bindZoneEvents();
      break;
    case 'output':
      await initOutputPage();
      bindOutputEvents();
      break;
    case 'settings':
      await initSettingsPage();
      bindSettingsEvents();
      break;
  }

  // 標題編輯功能 for zone.html
  if (currentPage === 'zone') {
    const editableTitles = document.querySelectorAll('h2.group.cursor-pointer');
    
    editableTitles.forEach(title => {
      title.addEventListener('click', function() {
        startEditing(this);
      });
    });
  }
  
  // 標題編輯功能 for output.html
  if (currentPage === 'output') {
    const editableTitles = document.querySelectorAll('h2.group.cursor-pointer');
    
    editableTitles.forEach(title => {
      title.addEventListener('click', function() {
        startEditing(this);
      });
    });
  }
  
  // Zone Management Mode 切換功能 for zone-management.html
  if (currentPage === 'zone-management') {
    bindZoneModeChangeEvents();
    bindZoneManagementApiEvents();  // 綁定 enabled toggle API 呼叫事件
  }
  
  // Output Management Mode 切換功能 for output-management.html
  if (currentPage === 'output-management') {
    bindOutputModeChangeEvents();
    bindOutputManagementApiEvents();  // 綁定 enabled toggle API 呼叫事件
  }
  
  // Fixed volume 切換功能
  const allToggles = document.querySelectorAll('input[type="checkbox"]');
  
  allToggles.forEach((toggle, index) => {
    // 檢查是否為 Fixed volume 的 toggle
    const parentElement = toggle.parentElement;
    const parentText = parentElement?.textContent || '';
    
    // 處理換行和空格，檢查是否包含 "Fixed" 和 "volume"
    if (parentElement && parentText.includes('Fixed') && parentText.includes('volume')) {
      toggle.addEventListener('change', function() {
        handleFixedVolumeToggle(this);
      });
      
      // 初始化狀態
      handleFixedVolumeToggle(toggle);
    }
    
    // 檢查是否為 Initial volume 的 toggle
    if (parentElement && parentText.includes('Initial volume')) {
      toggle.addEventListener('change', function() {
        handleInitialVolumeToggle(this);
      });
      
      // 初始化狀態
      handleInitialVolumeToggle(toggle);
    }
  });
  
  // Range slider 數值更新功能 - 處理所有頁面的 range slider
  const allRangeInputs = document.querySelectorAll('.range');
  console.log('找到 range inputs:', allRangeInputs.length);
  
  allRangeInputs.forEach((rangeInput, index) => {
    // 使用 data-zone 屬性找到對應的數值顯示元素
    const zoneNumber = rangeInput.getAttribute('data-zone');
    const valueDisplay = document.querySelector(`.tabular-nums[data-zone="${zoneNumber}"]`);
    console.log(`Range ${index + 1} (Zone ${zoneNumber}):`, rangeInput, 'Value display:', valueDisplay);
    
    if (valueDisplay) {
      // 初始化顯示當前值
      valueDisplay.textContent = rangeInput.value;
      console.log(`初始化 Zone ${zoneNumber} 數值為:`, rangeInput.value);
      
      // 統一的 input 事件處理函數
      function handleRangeInput() {
        // 先進行範圍檢查
        checkRangeLimits(this);
        // 然後更新數值顯示（使用檢查後的值）
        valueDisplay.textContent = this.value;
        console.log(`Zone ${zoneNumber} 數值更新為:`, this.value);
      }
      
      // 只添加一個事件監聽器
      rangeInput.addEventListener('input', handleRangeInput);
    } else {
      console.error(`找不到 Zone ${zoneNumber} 對應的數值顯示元素`);
      
      // 如果沒有對應的數值顯示元素，只進行範圍檢查
      rangeInput.addEventListener('input', function() {
        checkRangeLimits(this);
      });
    }
    
    // 初始化檢查
    checkRangeLimits(rangeInput);
  });
  
  // 監聽視窗大小改變，重新計算所有 range slider 的標籤位置
  window.addEventListener('resize', function() {
    allRangeInputs.forEach(rangeInput => {
      const collapseContent = rangeInput.closest('.space-y-4')?.querySelector('.collapse-content');
      let minVolumeInput = null;
      let maxVolumeInput = null;
      
      if (collapseContent) {
        const allInputs = collapseContent.querySelectorAll('input[type="number"]');
        allInputs.forEach(input => {
          const parentText = input.closest('.pl-2')?.textContent || '';
          if (parentText.includes('Min volume')) {
            minVolumeInput = input;
          } else if (parentText.includes('Max volume')) {
            maxVolumeInput = input;
          }
        });
      }
      
      const minValue = minVolumeInput ? parseInt(minVolumeInput.value) : 0;
      const maxValue = maxVolumeInput ? parseInt(maxVolumeInput.value) : 100;
      updateRangeLabels(rangeInput, minValue, maxValue);
    });
  });
  
  // Min Volume 和 Max Volume input 事件監聽器 - 處理所有 Zone
  const allCollapseContents = document.querySelectorAll('.collapse-content');
  allCollapseContents.forEach(collapseContent => {
    const numberInputs = collapseContent.querySelectorAll('input[type="number"]');
    numberInputs.forEach(input => {
      const parentText = input.closest('.pl-2')?.textContent || '';
      if (parentText.includes('Min volume') || parentText.includes('Max volume')) {
        input.addEventListener('input', function() {
          // 當 Min/Max Volume 改變時，檢查對應 Zone 的 range 範圍
          const zoneCard = this.closest('.card');
          const rangeInput = zoneCard?.querySelector('.range');
          if (rangeInput) {
            checkRangeLimits(rangeInput);
          }
        });
      }
    });
  });
  
  // Outputs checkbox 重複檢查功能
  const allOutputCheckboxes = document.querySelectorAll('.form-control input[type="checkbox"]');
  allOutputCheckboxes.forEach(checkbox => {
    // 檢查是否為 Outputs 的 checkbox
    const labelText = checkbox.closest('.form-control')?.querySelector('.label-text')?.textContent || '';
    if (labelText.includes('Output') || labelText.includes('Pre-Out')) {
      checkbox.addEventListener('change', function() {
        checkOutputDuplicates(this);
      });
      
      // 初始化檢查
      checkOutputDuplicates(checkbox);
    }
  });
  
  // Zone 按鈕切換功能 - 只在 zone.html 頁面啟用
  if (currentPage === 'zone') {
    const zoneButtons = document.querySelectorAll('.btn.btn-xs');
    const zoneCards = document.querySelectorAll('.card.bg-base-100');
    
    zoneButtons.forEach(button => {
      // 檢查是否為 Zone 按鈕（包含 "Zone" 文字）
      if (button.textContent.includes('Zone')) {
        button.addEventListener('click', function() {
          // 移除所有 Zone 按鈕的 btn-primary 類別
          zoneButtons.forEach(btn => {
            if (btn.textContent.includes('Zone')) {
              btn.classList.remove('btn-primary');
              btn.classList.add('btn-outline');
            }
          });
          
          // 為被點選的按鈕加上 btn-primary 類別
          this.classList.remove('btn-outline');
          this.classList.add('btn-primary');
          
          // 隱藏所有 Zone card
          zoneCards.forEach(card => {
            card.style.display = 'none';
          });
          
          // 顯示對應的 Zone card
          const zoneNumber = this.textContent.match(/\d+/)?.[0];
          if (zoneNumber) {
            const targetCard = zoneCards[parseInt(zoneNumber) - 1];
            if (targetCard) {
              targetCard.style.display = 'block';
              
              // 重新綁定該 Zone 的 Output checkbox 事件
              bindOutputCheckboxEvents(targetCard);
              
              // 更新該 Zone 的 Output 提示
              updateZoneOutputHints(targetCard);
            }
          }
        });
      }
    });
    
    // 初始化顯示第一個 Zone card（只在 Zone 頁面）
    if (zoneCards.length > 0) {
      zoneCards.forEach((card, index) => {
        if (index === 0) {
          card.style.display = 'block';
          // 綁定第一個 Zone 的 Output checkbox 事件
          bindOutputCheckboxEvents(card);
          // 更新第一個 Zone 的 Output 提示
          updateZoneOutputHints(card);
        } else {
          card.style.display = 'none';
        }
      });
    }
  }
  
  // Output 按鈕切換功能 - 只在 output.html 頁面啟用
  if (currentPage === 'output') {
    const outputButtons = document.querySelectorAll('.btn.btn-xs');
    const outputCards = document.querySelectorAll('.card.bg-base-100');
    
    outputButtons.forEach(button => {
      // 檢查是否為 Output 按鈕（包含 "Output" 或 "Pre-Out" 文字）
      if (button.textContent.includes('Output') || button.textContent.includes('Pre-Out')) {
        button.addEventListener('click', function() {
          // 移除所有 Output 按鈕的 btn-primary 類別
          outputButtons.forEach(btn => {
            if (btn.textContent.includes('Output') || btn.textContent.includes('Pre-Out')) {
              btn.classList.remove('btn-primary');
              btn.classList.add('btn-outline');
            }
          });
          
          // 為被點選的按鈕加上 btn-primary 類別
          this.classList.remove('btn-outline');
          this.classList.add('btn-primary');
          
          // 隱藏所有 Output card
          outputCards.forEach(card => {
            card.style.display = 'none';
          });
          
          // 顯示對應的 Output card
          const buttonText = this.textContent.trim();
          let targetCardIndex = -1;
          
          // 根據按鈕文字找到對應的卡片
          if (buttonText.includes('Output 1 & 2')) {
            targetCardIndex = 0;
          } else if (buttonText.includes('Output 3 & 4')) {
            targetCardIndex = 1;
          } else if (buttonText.includes('Output 5 & 6')) {
            targetCardIndex = 2;
          } else if (buttonText.includes('Output 7 & 8')) {
            targetCardIndex = 3;
          } else if (buttonText.includes('Pre-Out 9 & 10')) {
            targetCardIndex = 4;
          }
          
          if (targetCardIndex >= 0 && targetCardIndex < outputCards.length) {
            const targetCard = outputCards[targetCardIndex];
            targetCard.style.display = 'block';
            
            // 重新綁定該 Output 卡片的 Clear Profile 按鈕事件
            bindClearProfileButtonEvents(targetCard);
            
            // 延遲更新圖表，確保 DOM 已更新
            setTimeout(() => {
              // 使用 chart.js 的更新機制
              if (typeof updateCurrentChart === 'function') {
                updateCurrentChart();
              } else {
                // 備用方案：直接更新圖表
                if (window.chartInstances && window.chartInstances[targetCardIndex + 1]) {
                  const chart = window.chartInstances[targetCardIndex + 1];
                  chart.redraw();
                }
              }
            }, 100);
          }
        });
      }
    });
    
    // 初始化顯示第一個 Output card（只在 Output 頁面）
    if (outputCards.length > 0) {
      outputCards.forEach((card, index) => {
        if (index === 0) {
          card.style.display = 'block';
          // 綁定第一個 Output 卡片的 Clear Profile 按鈕事件
          bindClearProfileButtonEvents(card);
        } else {
          card.style.display = 'none';
        }
      });
    }
  }
  
  // Input Mode 切換效果 for input.html
  if (currentPage === 'input') {
    const cards = document.querySelectorAll('.card');
    
    cards.forEach(card => {
      const modeSelect = card.querySelector('select');
      if (!modeSelect) return;
      
      // 檢查是否為輸入配置的 card（包含 Analog In 或 Digital In）
      const titleElement = card.querySelector('.text-xs.tracking-wider');
      if (!titleElement || !titleElement.textContent.includes('In')) return;
      
      const title = titleElement.textContent.trim();
      const isStereoPair = title.includes('&') || title.includes('1 & 2') || title.includes('3 & 4') || 
                          title.includes('5 & 6') || title.includes('7 & 8') || title.includes('9 & 10') || 
                          title.includes('11 & 12') || title.includes('13 & 14') || title.includes('15 & 16');
      
      if (!isStereoPair) return;
      
      // 監聽 Mode 變化
      modeSelect.addEventListener('change', function() {
        const newMode = this.value;
        
        if (newMode === 'Mono') {
          // 分割為兩個 Mono card
          const container = card.parentElement;
          splitToMonoCards(card, container, title);
        } else if (newMode === 'Stereo') {
          // 合併為一個 Stereo card
          const container = card.parentElement;
          mergeToStereoCard(card, container, title);
        }
      });
    });
  }
  
  // nav-tabs label 點擊跳轉功能
  const navTabLabels = document.querySelectorAll('.nav-tabs label');
  navTabLabels.forEach(label => {
    label.addEventListener('click', function(e) {
      const link = label.querySelector('a[href]');
      if (link && link.getAttribute('href')) {
        window.location.href = link.getAttribute('href');
      }
    });
  });
  
  // 深色模式切換功能
  const themeToggle = document.querySelector('.theme-controller');
  if (themeToggle) {
    // 初始化 toggle 狀態
    const currentTheme = document.documentElement.getAttribute('data-theme');
    themeToggle.checked = currentTheme === 'dark';
    
    // 監聽 toggle 變化
    themeToggle.addEventListener('change', function() {
      const newTheme = this.checked ? 'dark' : 'light';
      document.documentElement.setAttribute('data-theme', newTheme);
      
      // 儲存到 localStorage
      localStorage.setItem('theme', newTheme);
    });
  }
  
  // Clear Profile 按鈕功能
  const clearProfileButtons = document.querySelectorAll('.load-profile-panel .btn-error');
  clearProfileButtons.forEach(clearProfileButton => {
    clearProfileButton.addEventListener('click', function() {
      // 找到同一個 card 內的參數面板和載入配置面板
      const card = this.closest('.card');
      const modelPanels = card.querySelectorAll('.model-panel');
      const parameterPanels = card.querySelectorAll('.parameter-panel');
      const loadProfilePanel = card.querySelector('.load-profile-panel');
      
      if (parameterPanels.length > 0 && loadProfilePanel) {
        // 顯示Model面板
        modelPanels.forEach(panel => {
          panel.classList.remove('hidden');
        });

        // 顯示參數面板
        parameterPanels.forEach(panel => {
          panel.classList.remove('hidden');
        });
        
        // 隱藏載入配置面板
        loadProfilePanel.classList.add('hidden');
      }
    });
  });
  
  // Toggle 參數控制功能 - 處理所有帶有 data-parameter 的 toggle
  const parameterToggles = document.querySelectorAll('.toggle[data-parameter]');
  parameterToggles.forEach(toggle => {
    const zone = toggle.getAttribute('data-zone');
    const parameter = toggle.getAttribute('data-parameter');
    
    // 找到同一個 data-zone 和 data-parameter 的所有 label
    const relatedLabels = document.querySelectorAll(`label[data-zone="${zone}"][data-parameter="${parameter}"]`);
    
    // 初始化狀態
    function updateParameterVisibility() {
      const isChecked = toggle.checked;
      
      relatedLabels.forEach(label => {
        if (isChecked) {
          // 顯示 label
          label.style.display = '';
          // 啟用 label 下的 input 和 select
          const inputs = label.querySelectorAll('input, select');
          inputs.forEach(input => {
            input.disabled = false;
          });
        } else {
          // 隱藏 label
          label.style.display = 'none';
          // 禁用 label 下的 input 和 select
          const inputs = label.querySelectorAll('input, select');
          inputs.forEach(input => {
            input.disabled = true;
          });
        }
      });
    }
    
    // 監聽 toggle 變化
    toggle.addEventListener('change', updateParameterVisibility);
    
    // 初始化狀態
    updateParameterVisibility();
  });
  
  // Series 和 Model 聯動功能
  const seriesSelects = document.querySelectorAll('.form-control select');
  seriesSelects.forEach(seriesSelect => {
    // 檢查是否為 Series 選擇器（包含 "Series" 文字的 label）
    const label = seriesSelect.closest('.form-control')?.querySelector('label');
    if (!label || !label.textContent.includes('Series')) return;
    
    // 找到同一個 collapse-content 內的 Model 選擇器
    const collapseContent = seriesSelect.closest('.collapse-content');
    if (!collapseContent) return;
    
    const modelSelect = collapseContent.querySelector('.form-control:last-child select');
    if (!modelSelect) return;
    
    // 定義 Series 和 Model 的對應關係
    const seriesModelMap = {
      'All Series…': ['Select a model…', 'Ci160RR-THX', 'Ci200QR', 'Ci200QR-THX', 'Ci250RRb-THX', 'Ci3120RLb-THX', 'Ci3160RLM-THX', 'Ci5160RLM-THX', 'Ci5160REFM-THX', 'CiSL160Q'],
      'Ci R-Series': ['Select a model…', 'Ci160RR-THX', 'Ci3160RLM-THX', 'Ci5160RLM-THX'],
      'Ci Q Series': ['Select a model…', 'Ci200QR', 'Ci200QR-THX'],
      'Ci Subwoofers': ['Select a model…', 'Ci250RRb-THX', 'Ci3120RLb-THX'],
      'Ci Reference': ['Select a model…', 'Ci5160REFM-THX'],
      'Outdoor': ['Select a model…', 'CiSL160Q']
    };
    
    // 定義 Model 說明對應關係
    const modelDescriptionMap = {
      'Ci160RR-THX': {
        title: 'Ci160RR-THX',
        description: '6.5" round in-ceiling speaker with THX Ultra2 certification'
      },
      'Ci200QR': {
        title: 'Ci200QR',
        description: '8" round in-ceiling speaker'
      },
      'Ci200QR-THX': {
        title: 'Ci200QR-THX',
        description: '8" round in-ceiling speaker with THX Select certification'
      },
      'Ci250RRb-THX': {
        title: 'Ci250RRb-THX',
        description: '10" round in-ceiling subwoofer with THX Select performance'
      },
      'Ci3120RLb-THX': {
        title: 'Ci3120RLb-THX',
        description: '12" rectangular in-wall subwoofer with THX Ultra2 performance'
      },
      'Ci3160RLM-THX': {
        title: 'Ci3160RLM-THX',
        description: 'Three-way rectangular in-wall speaker with THX Ultra2 certification'
      },
      'Ci5160RLM-THX': {
        title: 'Ci5160RLM-THX',
        description: 'Flagship three-way in-wall speaker with THX Ultra2 certification'
      },
      'Ci5160REFM-THX': {
        title: 'Ci5160REFM-THX',
        description: 'Flagship three-way in-wall speaker with THX Ultra2 certification'
      },
      'CiSL160Q': {
        title: 'CiSL160Q',
        description: 'Weather-resistant outdoor speaker'
      }
    };
    
    // 更新 Model 選項的函數
    function updateModelOptions() {
      const selectedSeries = seriesSelect.value;
      const modelOptions = seriesModelMap[selectedSeries] || seriesModelMap['All Series…'];
      
      // 清空現有選項
      modelSelect.innerHTML = '';
      
      // 添加新選項
      modelOptions.forEach(option => {
        const optionElement = document.createElement('option');
        optionElement.value = option === 'Select a model…' ? '' : option;
        optionElement.textContent = option;
        modelSelect.appendChild(optionElement);
      });
      
      // 重置為預設選項
      modelSelect.value = '';
      
      // 找到同一個 collapse-content 內的 Load Profile 按鈕並禁用
      const loadProfileButton = collapseContent.querySelector('.btn.btn-primary.btn-sm');
      if (loadProfileButton) {
        loadProfileButton.disabled = true;
      }
      
      // 重置說明文字為預設狀態
      const descriptionElement = collapseContent.querySelector('.text-sm.text-base-content\\/70.min-h-\\[2rem\\] span');
      if (descriptionElement) {
        descriptionElement.innerHTML = 'Select a model to view details';
        // 添加 opacity-50 類別
        descriptionElement.classList.add('opacity-50');
      }
    }
    
    // 監聽 Series 變化
    seriesSelect.addEventListener('change', updateModelOptions);
    
    // 初始化 Model 選項
    updateModelOptions();
    
          // 找到同一個 collapse-content 內的 Load Profile 按鈕
      const loadProfileButton = collapseContent.querySelector('.btn.btn-primary.btn-sm');
      if (loadProfileButton) {
        // 更新 Load Profile 按鈕狀態的函數
        function updateLoadProfileButton() {
          const selectedModel = modelSelect.value;
          
          // 找到同一個 collapse-content 內的說明文字元素
          const descriptionElement = collapseContent.querySelector('.text-sm.text-base-content\\/70.min-h-\\[2rem\\] span');
          
          // 找到對應的 card 元素
          const card = collapseContent.closest('.card');
          
          if (selectedModel && selectedModel !== '') {
            // 有選擇具體型號時啟用按鈕
            loadProfileButton.disabled = false;
            
            // 更新說明文字
            if (descriptionElement && modelDescriptionMap[selectedModel]) {
              const modelInfo = modelDescriptionMap[selectedModel];
              descriptionElement.innerHTML = `<strong>${modelInfo.title}</strong> – ${modelInfo.description}`;
              // 移除 opacity-50 類別
              descriptionElement.classList.remove('opacity-50');
            }
            
            // 更新載入配置面板中的 model-description
            if (card) {
              updateLoadProfileModelDescription(card, selectedModel);
            }
          } else {
            // 沒有選擇或選擇預設選項時禁用按鈕
            loadProfileButton.disabled = true;
            
            // 恢復預設說明文字
            if (descriptionElement) {
              descriptionElement.innerHTML = 'Select a model to view details';
              // 添加 opacity-50 類別
              descriptionElement.classList.add('opacity-50');
            }
            
            // 重置載入配置面板中的 model-description
            if (card) {
              resetLoadProfileModelDescription(card);
            }
          }
        }
        
        // 監聽 Model 變化
        modelSelect.addEventListener('change', function() {
          updateLoadProfileButton();
          
          // 如果載入配置面板正在顯示，則更新其中的項目
          const card = this.closest('.card');
          const loadProfilePanel = card.querySelector('.load-profile-panel');
          if (loadProfilePanel && !loadProfilePanel.classList.contains('hidden')) {
            updateLoadProfileItems(loadProfilePanel, this.value);
          }
        });
        
        // 初始化按鈕狀態
        updateLoadProfileButton();
        
        // 監聽 Load Profile 按鈕點擊事件
        loadProfileButton.addEventListener('click', function() {
          // 找到同一個 card 內的參數面板和載入配置面板
          const card = this.closest('.card');
          const modelPanels = card.querySelectorAll('.model-panel');
          const parameterPanels = card.querySelectorAll('.parameter-panel');
          const loadProfilePanel = card.querySelector('.load-profile-panel');
          
          if (parameterPanels.length > 0 && loadProfilePanel) {
            // 隱藏Model面板
            modelPanels.forEach(panel => {
              panel.classList.add('hidden');
            });

            // 隱藏參數面板
            parameterPanels.forEach(panel => {
              panel.classList.add('hidden');
            });
            
            // 顯示載入配置面板
            loadProfilePanel.classList.remove('hidden');
            
            // 根據選擇的 Model 更新載入配置面板中的項目顯示
            const currentSelectedModel = modelSelect.value;
            updateLoadProfileItems(loadProfilePanel, currentSelectedModel);
            
            // 更新載入配置面板中的 model-description
            updateLoadProfileModelDescription(card, currentSelectedModel);
          }
        });
      }
      

  });
});

// 開始編輯標題
function startEditing(titleElement) {
  // 獲取原始文字（只取文字內容，不包括 SVG）
  const originalText = titleElement.childNodes[0]?.textContent?.trim() || titleElement.textContent.trim();
  
  // 創建 input 元素
  const input = document.createElement('input');
  input.type = 'text';
  input.value = originalText;
  input.className = 'input bg-transparent text-xl font-semibold focus:outline-none m-0 p-2';
  input.style.width = '100%';
  input.style.minWidth = '200px';
  
  // 保存原始內容和樣式
  const originalHTML = titleElement.innerHTML;
  const originalClasses = titleElement.className;
  
  // 替換為 input
  titleElement.innerHTML = '';
  titleElement.appendChild(input);
  
  // 聚焦到 input
  input.focus();
  input.select();
  
  // 處理確認編輯
  function confirmEdit() {
    const newText = input.value.trim();
    
    // 恢復原始樣式
    titleElement.className = originalClasses;
    
    if (newText !== '') {
      // 直接使用原始 HTML 並替換文字部分
      const updatedHTML = originalHTML.replace(/^[^<]+/, newText);
      titleElement.innerHTML = updatedHTML;
    } else {
      // 如果輸入為空，恢復原始內容
      titleElement.innerHTML = originalHTML;
    }
  }
  
  // 處理取消編輯
  function cancelEdit() {
    // 恢復原始樣式和內容
    titleElement.className = originalClasses;
    titleElement.innerHTML = originalHTML;
  }
  
  // 監聽 Enter 鍵確認編輯
  input.addEventListener('keydown', function(e) {
    if (e.key === 'Enter') {
      e.preventDefault();
      confirmEdit();
    } else if (e.key === 'Escape') {
      e.preventDefault();
      cancelEdit();
    }
  });
  
  // 監聽失去焦點確認編輯
  input.addEventListener('blur', function() {
    // 延遲執行，避免與 Enter 鍵衝突
    setTimeout(() => {
      if (titleElement.contains(input)) {
        confirmEdit();
      }
    }, 100);
  });
}

// 處理 Fixed volume 切換
function handleFixedVolumeToggle(checkbox) {
  // 找到對應 Zone card 內的 range input
  const zoneCard = checkbox.closest('.card');
  const rangeInput = zoneCard?.querySelector('.range');
  
  // 找到相關的設定元素 - 使用更相容的方法
  const collapseContent = checkbox.closest('.collapse-content');
  let initialVolumeDiv = null;
  let minVolumeDiv = null;
  let maxVolumeDiv = null;
  
  if (collapseContent) {
    // 找到包含 "Initial volume" 文字的 div
    const allDivs = collapseContent.querySelectorAll('.flex, .pl-2');
    allDivs.forEach(div => {
      const text = div.textContent || '';
      if (text.includes('Initial volume')) {
        initialVolumeDiv = div;
      } else if (text.includes('Min volume')) {
        minVolumeDiv = div;
      } else if (text.includes('Max volume')) {
        maxVolumeDiv = div;
      }
    });
  }
  
  if (checkbox.checked) {
    // Fixed volume 開啟：禁用 range，隱藏設定
    if (rangeInput) {
      rangeInput.disabled = true;
    }
    
    // 隱藏設定元素
    if (initialVolumeDiv) {
      initialVolumeDiv.style.display = 'none';
    }
    if (minVolumeDiv) {
      minVolumeDiv.style.display = 'none';
    }
    if (maxVolumeDiv) {
      maxVolumeDiv.style.display = 'none';
    }
  } else {
    // Fixed volume 關閉：啟用 range，顯示設定
    if (rangeInput) {
      rangeInput.disabled = false;
    }
    
    // 顯示設定元素
    if (initialVolumeDiv) {
      initialVolumeDiv.style.display = '';
    }
    if (minVolumeDiv) {
      minVolumeDiv.style.display = '';
    }
    if (maxVolumeDiv) {
      maxVolumeDiv.style.display = '';
    }
  }
}

// 處理 Initial volume 切換
function handleInitialVolumeToggle(checkbox) {
  // 找到同一個 div 容器內的 label
  const parentDiv = checkbox.closest('.flex');
  const label = parentDiv?.querySelector('label');
  const input = label?.querySelector('input');
  
  if (checkbox.checked) {
    // Initial volume 開啟：顯示 label，啟用 input
    if (label) {
      label.classList.remove('hidden');
    }
    if (input) {
      input.disabled = false;
    }
  } else {
    // Initial volume 關閉：隱藏 label，禁用 input
    if (label) {
      label.classList.add('hidden');
    }
    if (input) {
      input.disabled = true;
    }
  }
}

// 將 Stereo card 分成兩個 Mono card
function splitToMonoCards(originalCard, container, title) {
  // 解析輸入名稱
  const baseName = title.replace(/\s*&\s*\d+$/, '').replace(/\s+\d+\s*$/, '');
  const inputNumber = title.match(/(\d+)/)?.[1] || '1';
  const nextInputNumber = parseInt(inputNumber) + 1;
  
  // 創建第一個 Mono card (Analog In 1)
  const monoCard1 = createMonoCard(baseName, inputNumber, 'Mono');
  
  // 創建第二個 Mono card (Analog In 2)
  const monoCard2 = createMonoCard(baseName, nextInputNumber.toString(), 'Mono');
  
  // 獲取原始卡片在容器中的位置
  const originalIndex = Array.from(container.children).indexOf(originalCard);
  
  // 移除原始 card
  originalCard.remove();
  
  // 在原始位置插入兩個 Mono card
  if (originalIndex >= 0) {
    container.insertBefore(monoCard1, container.children[originalIndex]);
    container.insertBefore(monoCard2, container.children[originalIndex + 1]);
  } else {
    // 如果找不到位置，則添加到末尾
    container.appendChild(monoCard1);
    container.appendChild(monoCard2);
  }
  
  // 重新綁定事件
  bindModeChangeEvents();
  bindInputEvents();  // 綁定新卡片的 trim、enabled 等 API 呼叫事件
}

// 將兩個 Mono card 合併為一個 Stereo card
function mergeToStereoCard(originalCard, container, title) {
  // 找到所有 Mono cards
  const allCards = Array.from(container.children);
  const monoCards = allCards.filter(card => isMonoCard(card));
  
  if (monoCards.length < 2) return;
  
  // 找到當前卡片在 Mono cards 中的位置
  const currentMonoIndex = monoCards.indexOf(originalCard);
  if (currentMonoIndex === -1) return;
  
  // 找到同一行的另一張 Mono card
  // 由於每行有兩張卡片，我們需要找到與當前卡片配對的那一張
  let firstCard, secondCard;
  
  // 檢查是否為奇數位置的卡片（每行的第一張）
  if (currentMonoIndex % 2 === 0) {
    // 當前是奇數位置，需要與下一張合併
    if (currentMonoIndex + 1 < monoCards.length) {
      firstCard = originalCard;
      secondCard = monoCards[currentMonoIndex + 1];
    }
  } else {
    // 當前是偶數位置，需要與上一張合併
    if (currentMonoIndex - 1 >= 0) {
      firstCard = monoCards[currentMonoIndex - 1];
      secondCard = originalCard;
    }
  }
  
  if (firstCard && secondCard) {
    // 從兩個 Mono card 的標題重建 Stereo 標題
    const firstTitle = firstCard.querySelector('.text-xs.tracking-wider').textContent.trim();
    const secondTitle = secondCard.querySelector('.text-xs.tracking-wider').textContent.trim();
    
    // 解析標題以重建 Stereo 格式
    const stereoTitle = reconstructStereoTitle(firstTitle, secondTitle);
    
    // 創建 Stereo card
    const stereoCard = createStereoCard(stereoTitle, 'Stereo');
    
    // 獲取第一張卡片在容器中的位置
    const firstCardIndex = Array.from(container.children).indexOf(firstCard);
    
    // 移除兩個 Mono card
    firstCard.remove();
    secondCard.remove();
    
    // 在原始位置插入 Stereo card
    if (firstCardIndex >= 0 && firstCardIndex < container.children.length) {
      container.insertBefore(stereoCard, container.children[firstCardIndex]);
    } else {
      container.appendChild(stereoCard);
    }
    
    // 重新綁定事件
    bindModeChangeEvents();
    bindInputEvents();  // 綁定新卡片的 trim、enabled 等 API 呼叫事件
  }
}

// 從兩個 Mono 標題重建 Stereo 標題
function reconstructStereoTitle(title1, title2) {
  // 解析第一個標題 (例如: "Analog In 1")
  const match1 = title1.match(/^(.+?)\s+(\d+)$/);
  if (!match1) return title1;
  
  const baseName = match1[1]; // "Analog In"
  const number1 = match1[2];  // "1"
  
  // 解析第二個標題 (例如: "Analog In 2")
  const match2 = title2.match(/^(.+?)\s+(\d+)$/);
  if (!match2) return title1;
  
  const number2 = match2[2];  // "2"
  
  // 重建 Stereo 標題格式
  return `${baseName} ${number1} & ${number2}`;
}

// 創建 Mono card
function createMonoCard(baseName, inputNumber, mode) {
  const card = document.createElement('div');
  card.className = 'w-[calc(50%-0.5rem)] card bg-base-100 border border-base-300 shadow-md min-w-[320px]';
  
  const inputName = `${baseName} ${inputNumber}`;
  
  card.innerHTML = `
    <div class="card-body p-6">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${inputName}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${inputName}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Trim</span>
            <label class="flex items-center gap-2 w-24">
              <div class="tooltip tooltip-top" data-tip="Use keyboard ↑/↓ keys for linear stepping">
                <input class="input input-xs input-bordered w-20" min="-24" max="6" step="0.5" type="number" value="0">
              </div>
              <span class="text-xs">dB</span>
            </label>
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24">
              <option>Mono</option>
              <option>Stereo</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
          <div class="mt-auto pt-4 flex flex-col pr-2 self-end"></div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 創建 Stereo card
function createStereoCard(title, mode) {
  const card = document.createElement('div');
  card.className = 'w-full card bg-base-100 border border-base-300 shadow-md min-w-[320px]';
  
  card.innerHTML = `
    <div class="card-body p-6">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${title}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${title}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Trim</span>
            <label class="flex items-center gap-2 w-24">
              <div class="tooltip tooltip-top" data-tip="Use keyboard ↑/↓ keys for linear stepping">
                <input class="input input-xs input-bordered w-20" min="-24" max="6" step="0.5" type="number" value="0">
              </div>
              <span class="text-xs">dB</span>
            </label>
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24">
              <option>Stereo</option>
              <option>Mono</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
          <div class="mt-auto pt-4 flex flex-col pr-2 self-end"></div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 檢查是否為 Mono card
function isMonoCard(card) {
  const titleElement = card.querySelector('.text-xs.tracking-wider');
  if (!titleElement) return false;
  
  const title = titleElement.textContent.trim();
  return !title.includes('&') && !title.includes('1 & 2') && !title.includes('3 & 4') && 
         !title.includes('5 & 6') && !title.includes('7 & 8') && !title.includes('9 & 10') && 
         !title.includes('11 & 12') && !title.includes('13 & 14') && !title.includes('15 & 16');
}

// 重新綁定 Mode 變化事件
function bindModeChangeEvents() {
  const cards = document.querySelectorAll('.card');
  
  cards.forEach(card => {
    const modeSelect = card.querySelector('select');
    if (!modeSelect) return;
    
    // 移除舊的事件監聽器
    const newSelect = modeSelect.cloneNode(true);
    modeSelect.parentNode.replaceChild(newSelect, modeSelect);
    
    // 檢查是否為輸入配置的 card
    const titleElement = card.querySelector('.text-xs.tracking-wider');
    if (!titleElement || !titleElement.textContent.includes('In')) return;
    
    const title = titleElement.textContent.trim();
    const isStereoPair = title.includes('&') || title.includes('1 & 2') || title.includes('3 & 4') || 
                        title.includes('5 & 6') || title.includes('7 & 8') || title.includes('9 & 10') || 
                        title.includes('11 & 12') || title.includes('13 & 14') || title.includes('15 & 16');
    
    if (!isStereoPair && !isMonoCard(card)) return;
    
    // 添加新的事件監聽器
    newSelect.addEventListener('change', function() {
      const newMode = this.value;
      const cardContainer = card.parentElement;
      
      if (newMode === 'Mono' && isStereoPair) {
        splitToMonoCards(card, cardContainer, title);
      } else if (newMode === 'Stereo' && isMonoCard(card)) {
        mergeToStereoCard(card, cardContainer, title);
      }
    });
  });
}

// Range slider 範圍檢查功能
function checkRangeLimits(rangeInput) {
  // 找到 Min Volume 和 Max Volume 的 input
  const collapseContent = rangeInput.closest('.space-y-4')?.querySelector('.collapse-content');
  let minVolumeInput = null;
  let maxVolumeInput = null;
  
  if (collapseContent) {
    const allInputs = collapseContent.querySelectorAll('input[type="number"]');
    allInputs.forEach(input => {
      const parentText = input.closest('.pl-2')?.textContent || '';
      if (parentText.includes('Min volume')) {
        minVolumeInput = input;
      } else if (parentText.includes('Max volume')) {
        maxVolumeInput = input;
      }
    });
  }
  
  // 獲取 Min 和 Max 值
  const minValue = minVolumeInput ? parseInt(minVolumeInput.value) : 0;
  const maxValue = maxVolumeInput ? parseInt(maxVolumeInput.value) : 100;
  const currentValue = parseInt(rangeInput.value);
  
  // 檢查範圍限制
  if (currentValue < minValue) {
    rangeInput.value = minValue;
  } else if (currentValue > maxValue) {
    rangeInput.value = maxValue;
  }
  
  // 更新顯示的數值
  const valueDisplay = rangeInput.closest('.relative')?.querySelector('.tabular-nums');
  if (valueDisplay) {
    valueDisplay.textContent = rangeInput.value;
  }
  
  // 更新 min/max 標籤
  updateRangeLabels(rangeInput, minValue, maxValue);
}

// 更新 range slider 的 min/max 標籤
function updateRangeLabels(rangeInput, minValue, maxValue) {
  const rangeContainer = rangeInput.closest('.relative');
  if (!rangeContainer) return;
  
  // 移除現有的標籤
  const existingLabels = rangeContainer.querySelectorAll('.range-label');
  existingLabels.forEach(label => label.remove());
  
  // 獲取當前 range 值
  const currentValue = parseInt(rangeInput.value);
  
  // 計算 slider 的總寬度
  const rangeRect = rangeInput.getBoundingClientRect();
  const containerRect = rangeContainer.getBoundingClientRect();
  const rangeWidth = rangeRect.width;
  const rangeLeft = rangeRect.left - containerRect.left;
  
  // 只有當當前值等於 min 時才顯示 min 標籤
  if (currentValue === minValue) {
    const minLabel = document.createElement('span');
    minLabel.className = 'range-label absolute text-[10px] text-base-content/60 -bottom-3';
    minLabel.textContent = 'min';
    
    // 根據 min 值在 0~100 中的比例計算位置
    const minPercent = (minValue / 100) * 100;
    minLabel.style.left = `${rangeLeft + (rangeWidth * minPercent / 100)}px`;
    minLabel.style.transform = 'translateX(-50%)';
    
    rangeContainer.appendChild(minLabel);
  }
  
  // 只有當當前值等於 max 時才顯示 max 標籤
  if (currentValue === maxValue) {
    const maxLabel = document.createElement('span');
    maxLabel.className = 'range-label absolute text-[10px] text-base-content/60 -bottom-3';
    maxLabel.textContent = 'max';
    
    // 根據 max 值在 0~100 中的比例計算位置
    const maxPercent = (maxValue / 100) * 100;
    maxLabel.style.left = `${rangeLeft + (rangeWidth * maxPercent / 100)}px`;
    maxLabel.style.transform = 'translateX(-50%)';
    
    rangeContainer.appendChild(maxLabel);
  }
}

// Outputs checkbox 重複檢查功能
function checkOutputDuplicates(checkbox) {
  // 當任何 output 狀態改變時，更新所有 zone 的提示
  updateAllZoneOutputHints();
}

// 更新所有 Zone 的 Output 提示
function updateAllZoneOutputHints() {
  // 檢查是否在 Zone 頁面
  const zoneButtons = document.querySelectorAll('.btn.btn-xs');
  const isZonePage = zoneButtons.length > 0 && Array.from(zoneButtons).some(btn => btn.textContent.includes('Zone'));
  
  if (!isZonePage) {
    return; // 非 Zone 頁面不執行此功能
  }
  
  const allZoneCards = document.querySelectorAll('.card.bg-base-100');
  console.log('找到 Zone cards 數量:', allZoneCards.length);
  
  // 先統計每個 output 被哪些 zone 使用（檢查所有 Zone，包括隱藏的）
  const outputUsage = {};
  
  allZoneCards.forEach(zoneCard => {
    const zoneNumber = zoneCard.querySelector('.text-xs.uppercase')?.textContent?.match(/\d+/)?.[0];
    console.log('檢查 Zone:', zoneNumber, '顯示狀態:', zoneCard.style.display);
    if (!zoneNumber) return;
    
    const outputCheckboxes = zoneCard.querySelectorAll('.form-control input[type="checkbox"]');
    console.log('Zone', zoneNumber, '的 checkbox 數量:', outputCheckboxes.length);
    
    outputCheckboxes.forEach(checkbox => {
      const labelTextElement = checkbox.closest('.form-control')?.querySelector('.label-text');
      if (!labelTextElement) return;
      
      // 清理掉提示文字，只保留原始的 output 名稱
      let originalLabelText = labelTextElement.textContent;
      const hintElement = labelTextElement.querySelector('.output-hint');
      if (hintElement) {
        originalLabelText = originalLabelText.replace(hintElement.textContent, '').trim();
      }
      
      console.log('Zone', zoneNumber, '的 checkbox 原始文字:', originalLabelText, '勾選狀態:', checkbox.checked);
      
      if ((originalLabelText.includes('Output') || originalLabelText.includes('Pre-Out')) && checkbox.checked) {
        if (!outputUsage[originalLabelText]) {
          outputUsage[originalLabelText] = [];
        }
        outputUsage[originalLabelText].push(zoneNumber);
        console.log('添加 output 使用:', originalLabelText, 'by Zone', zoneNumber);
      }
    });
  });
  
  console.log('統計結果:', outputUsage);
  
  // 然後更新每個顯示中的 zone
  allZoneCards.forEach(zoneCard => {
    // 只更新顯示中的 Zone card
    if (zoneCard.style.display === 'none') {
      return;
    }
    
    const zoneNumber = zoneCard.querySelector('.text-xs.uppercase')?.textContent?.match(/\d+/)?.[0];
    if (!zoneNumber) return;
    
    const outputCheckboxes = zoneCard.querySelectorAll('.form-control input[type="checkbox"]');
    outputCheckboxes.forEach(checkbox => {
      const labelTextElement = checkbox.closest('.form-control')?.querySelector('.label-text');
      if (!labelTextElement) return;
      
      // 清理掉提示文字，只保留原始的 output 名稱
      let originalLabelText = labelTextElement.textContent;
      const hintElement = labelTextElement.querySelector('.output-hint');
      if (hintElement) {
        originalLabelText = originalLabelText.replace(hintElement.textContent, '').trim();
      }
      
      if (originalLabelText.includes('Output') || originalLabelText.includes('Pre-Out')) {
        // 移除現有提示
        const existingHint = labelTextElement.querySelector('.output-hint');
        if (existingHint) {
          existingHint.remove();
        }
        
        // 只有已勾選的 output 才需要檢查重複
        if (checkbox.checked && outputUsage[originalLabelText]) {
          // 找出其他使用相同 output 的 zone
          const otherZones = outputUsage[originalLabelText].filter(z => z !== zoneNumber);
          console.log('Zone', zoneNumber, '的', originalLabelText, '其他使用 zone:', otherZones);
          
          // 如果有其他 zone 使用，添加提示
          if (otherZones.length > 0) {
            const hint = document.createElement('span');
            hint.className = 'output-hint text-sm text-gray-500 ml-1';
            hint.textContent = `(also used by Zone ${otherZones.join(', ')})`;
            
            labelTextElement.appendChild(hint);
            console.log('添加提示到 Zone', zoneNumber, ':', originalLabelText);
          }
        }
      }
    });
  });
}

// 更新該 Zone 的 Output 提示
function updateZoneOutputHints(zoneCard) {
  // 直接使用全局更新函數
  updateAllZoneOutputHints();
}

// 重新綁定該 Zone 的 Output checkbox 事件
function bindOutputCheckboxEvents(zoneCard) {
  const outputCheckboxes = zoneCard.querySelectorAll('.form-control input[type="checkbox"]');
  outputCheckboxes.forEach(checkbox => {
    // 檢查是否為 Outputs 的 checkbox
    const labelText = checkbox.closest('.form-control')?.querySelector('.label-text')?.textContent || '';
    if (labelText.includes('Output') || labelText.includes('Pre-Out')) {
      // 移除舊的事件監聽器（如果有的話）
      checkbox.removeEventListener('change', checkbox.outputChangeHandler);
      
      // 添加新的事件監聽器
      checkbox.outputChangeHandler = function() {
        checkOutputDuplicates(this);
      };
      checkbox.addEventListener('change', checkbox.outputChangeHandler);
      
      // 初始化檢查
      checkOutputDuplicates(checkbox);
    }
  });
}

// Zone Management API 事件綁定 (enabled toggle)
function bindZoneManagementApiEvents() {
  const zoneCards = document.querySelectorAll('.zone-card');

  zoneCards.forEach(card => {
    const zoneNumber = parseInt(card.getAttribute('data-zone')) || 0;
    const channel = card.getAttribute('data-channel'); // 'Left', 'Right', or null for Stereo
    const enabledToggle = card.querySelector('.toggle.toggle-success');
    const modeSelect = card.querySelector('.zone-mode-select');

    if (enabledToggle) {
      // 移除舊的事件監聽器 (clone and replace)
      const newToggle = enabledToggle.cloneNode(true);
      enabledToggle.parentNode.replaceChild(newToggle, enabledToggle);

      newToggle.addEventListener('change', async function() {
        const enabled = this.checked;
        const mode = modeSelect?.value === 'Mono' ? 1 : 2;

        // 計算實際的 zone index
        // Zone Management 頁面: Zone 1~4 對應 API zone 0~3, Zone 5~8 對應 API zone 4~7
        // Mono 模式: Left 使用原 zone index, Right 使用 zone index + 4 (或對應的配對 zone)
        let apiZoneIndex = zoneNumber - 1;

        if (channel === 'Right') {
          // Mono Right channel 對應到 Zone 5-8 (index 4-7)
          apiZoneIndex = zoneNumber - 1 + 4;
        }

        try {
          await DSP_API.setZone(apiZoneIndex, { mode, volume: 50, enabled, inputSels: 0, outputSels: 0 });
          console.log(`[Zone Management] Zone ${zoneNumber} ${channel || ''} enabled set to:`, enabled);
        } catch (e) {
          console.error(`[Zone Management] Zone ${zoneNumber} ${channel || ''} set failed`);
        }
      });
    }
  });
}

// Zone Management Mode 切換事件綁定
function bindZoneModeChangeEvents() {
  const zoneCards = document.querySelectorAll('.zone-card');
  
  zoneCards.forEach(card => {
    const modeSelect = card.querySelector('.zone-mode-select');
    if (!modeSelect) return;
    
    // 移除舊的事件監聽器
    const newSelect = modeSelect.cloneNode(true);
    modeSelect.parentNode.replaceChild(newSelect, modeSelect);
    
    // 添加新的事件監聽器
    newSelect.addEventListener('change', function() {
      const newMode = this.value;
      const zoneNumber = card.getAttribute('data-zone');
      const container = card.parentElement;
      
      if (newMode === 'Mono') {
        splitZoneToMonoCards(card, container, zoneNumber);
      } else if (newMode === 'Stereo') {
        mergeZoneToStereoCard(card, container, zoneNumber);
      }
    });
  });
}

// 將 Zone Stereo card 分割為兩個 Mono card
function splitZoneToMonoCards(originalCard, container, zoneNumber) {
  // 創建第一個 Mono card (Zone X Left)
  const monoCard1 = createZoneMonoCard(zoneNumber, 'Left', 'Mono');
  
  // 創建第二個 Mono card (Zone X Right)
  const monoCard2 = createZoneMonoCard(zoneNumber, 'Right', 'Mono');
  
  // 獲取原始卡片在容器中的位置
  const originalIndex = Array.from(container.children).indexOf(originalCard);
  
  // 移除原始 card
  originalCard.remove();
  
  // 在原始位置插入兩個 Mono card
  if (originalIndex >= 0) {
    container.insertBefore(monoCard1, container.children[originalIndex]);
    container.insertBefore(monoCard2, container.children[originalIndex + 1]);
  } else {
    // 如果找不到位置，則添加到末尾
    container.appendChild(monoCard1);
    container.appendChild(monoCard2);
  }

  // 重新綁定事件
  bindZoneModeChangeEvents();
  bindZoneManagementApiEvents();  // 綁定新卡片的 enabled toggle API 呼叫事件
}

// 將兩個 Zone Mono card 合併為一個 Stereo card
function mergeZoneToStereoCard(originalCard, container, zoneNumber) {
  // 找到所有 Zone Mono cards
  const allCards = Array.from(container.children);
  const monoCards = allCards.filter(card => isZoneMonoCard(card));
  
  if (monoCards.length < 2) return;
  
  // 找到當前卡片在 Mono cards 中的位置
  const currentMonoIndex = monoCards.indexOf(originalCard);
  if (currentMonoIndex === -1) return;
  
  // 找到同一行的另一張 Mono card
  // 由於每行有兩張卡片，我們需要找到與當前卡片配對的那一張
  let firstCard, secondCard;
  
  // 檢查是否為奇數位置的卡片（每行的第一張）
  if (currentMonoIndex % 2 === 0) {
    // 當前是奇數位置，需要與下一張合併
    if (currentMonoIndex + 1 < monoCards.length) {
      firstCard = originalCard;
      secondCard = monoCards[currentMonoIndex + 1];
    }
  } else {
    // 當前是偶數位置，需要與上一張合併
    if (currentMonoIndex - 1 >= 0) {
      firstCard = monoCards[currentMonoIndex - 1];
      secondCard = originalCard;
    }
  }
  
  if (firstCard && secondCard) {
    // 創建 Stereo card
    const stereoCard = createZoneStereoCard(zoneNumber, 'Stereo');
    
    // 獲取第一張卡片在容器中的位置
    const firstCardIndex = Array.from(container.children).indexOf(firstCard);
    
    // 移除兩個 Mono card
    firstCard.remove();
    secondCard.remove();
    
    // 在原始位置插入 Stereo card
    if (firstCardIndex >= 0 && firstCardIndex < container.children.length) {
      container.insertBefore(stereoCard, container.children[firstCardIndex]);
    } else {
      container.appendChild(stereoCard);
    }

    // 重新綁定事件
    bindZoneModeChangeEvents();
    bindZoneManagementApiEvents();  // 綁定新卡片的 enabled toggle API 呼叫事件
  }
}

// 創建 Zone Mono card
function createZoneMonoCard(zoneNumber, channel, mode) {
  const card = document.createElement('div');
  card.className = 'w-[calc(50%-0.5rem)] card bg-base-100 border border-base-300 shadow-md min-w-[320px] zone-card';
  card.setAttribute('data-zone', zoneNumber);
  card.setAttribute('data-channel', channel);
  
  const zoneName = `Zone ${zoneNumber} ${channel}`;
  
  card.innerHTML = `
    <div class="card-body">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${zoneName}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${zoneName}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24 zone-mode-select">
              <option>Mono</option>
              <option>Stereo</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 創建 Zone Stereo card
function createZoneStereoCard(zoneNumber, mode) {
  const card = document.createElement('div');
  card.className = 'w-full card bg-base-100 border border-base-300 shadow-md min-w-[320px] zone-card';
  card.setAttribute('data-zone', zoneNumber);
  
  const zoneName = `Zone ${zoneNumber}`;
  
  card.innerHTML = `
    <div class="card-body">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${zoneName}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${zoneName}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24 zone-mode-select">
              <option>Stereo</option>
              <option>Mono</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 檢查是否為 Zone Mono card
function isZoneMonoCard(card) {
  const titleElement = card.querySelector('.text-xs.tracking-wider');
  if (!titleElement) return false;
  
  const title = titleElement.textContent.trim();
  const hasChannel = title.includes('Left') || title.includes('Right');
  const hasZoneData = card.hasAttribute('data-zone') && card.hasAttribute('data-channel');
  
  return hasChannel && hasZoneData;
}

// Output Management API 事件綁定 (enabled toggle)
function bindOutputManagementApiEvents() {
  const outputCards = document.querySelectorAll('.output-card');

  outputCards.forEach(card => {
    const outputAttr = card.getAttribute('data-output');
    const enabledToggle = card.querySelector('.toggle.toggle-success');
    const modeSelect = card.querySelector('.output-mode-select');

    if (enabledToggle) {
      // 移除舊的事件監聽器 (clone and replace)
      const newToggle = enabledToggle.cloneNode(true);
      enabledToggle.parentNode.replaceChild(newToggle, enabledToggle);

      newToggle.addEventListener('change', async function() {
        const enabled = this.checked;
        const mode = modeSelect?.value === 'Mono' ? 1 : 2;

        // 解析 output channel (可能是 "1-2" 或 "1")
        let outputChannel = 0;
        if (outputAttr.includes('-')) {
          // Stereo: "1-2" -> channel 0
          outputChannel = parseInt(outputAttr.split('-')[0]) - 1;
        } else {
          // Mono: "1" -> channel 0
          outputChannel = parseInt(outputAttr) - 1;
        }

        try {
          await DSP_API.setOutputEnabled(outputChannel, mode, enabled);
          console.log(`[Output Management] Output ${outputAttr} enabled set to:`, enabled);
        } catch (e) {
          console.error(`[Output Management] Output ${outputAttr} set failed`);
        }
      });
    }
  });
}

// Output Management Mode 切換事件綁定
function bindOutputModeChangeEvents() {
  const outputCards = document.querySelectorAll('.output-card');
  
  outputCards.forEach(card => {
    const modeSelect = card.querySelector('.output-mode-select');
    if (!modeSelect) return;
    
    // 移除舊的事件監聽器
    const newSelect = modeSelect.cloneNode(true);
    modeSelect.parentNode.replaceChild(newSelect, modeSelect);
    
    // 添加新的事件監聽器
    newSelect.addEventListener('change', function() {
      const newMode = this.value;
      const outputRange = card.getAttribute('data-output');
      const container = card.parentElement;
      
      if (newMode === 'Mono') {
        splitOutputToMonoCards(card, container, outputRange);
      } else if (newMode === 'Stereo') {
        mergeOutputToStereoCard(card, container, outputRange);
      }
    });
  });
}

// 將 Output Stereo card 分割為兩個 Mono card
function splitOutputToMonoCards(originalCard, container, outputRange) {
  // 解析輸出範圍 (例如: "1-2" -> 1, 2)
  const [output1, output2] = outputRange.split('-').map(Number);
  
  // 創建第一個 Mono card (Output X)
  const monoCard1 = createOutputMonoCard(output1, 'Mono');
  
  // 創建第二個 Mono card (Output Y)
  const monoCard2 = createOutputMonoCard(output2, 'Mono');
  
  // 獲取原始卡片在容器中的位置
  const originalIndex = Array.from(container.children).indexOf(originalCard);
  
  // 移除原始 card
  originalCard.remove();
  
  // 在原始位置插入兩個 Mono card
  if (originalIndex >= 0) {
    container.insertBefore(monoCard1, container.children[originalIndex]);
    container.insertBefore(monoCard2, container.children[originalIndex + 1]);
  } else {
    // 如果找不到位置，則添加到末尾
    container.appendChild(monoCard1);
    container.appendChild(monoCard2);
  }

  // 重新綁定事件
  bindOutputModeChangeEvents();
  bindOutputManagementApiEvents();  // 綁定新卡片的 enabled toggle API 呼叫事件
}

// 將兩個 Output Mono card 合併為一個 Stereo card
function mergeOutputToStereoCard(originalCard, container, outputRange) {
  // 找到所有 Output Mono cards
  const allCards = Array.from(container.children);
  const monoCards = allCards.filter(card => isOutputMonoCard(card));
  
  if (monoCards.length < 2) return;
  
  // 找到當前卡片在 Mono cards 中的位置
  const currentMonoIndex = monoCards.indexOf(originalCard);
  if (currentMonoIndex === -1) return;
  
  // 找到同一行的另一張 Mono card
  // 由於每行有兩張卡片，我們需要找到與當前卡片配對的那一張
  let firstCard, secondCard;
  
  // 檢查是否為奇數位置的卡片（每行的第一張）
  if (currentMonoIndex % 2 === 0) {
    // 當前是奇數位置，需要與下一張合併
    if (currentMonoIndex + 1 < monoCards.length) {
      firstCard = originalCard;
      secondCard = monoCards[currentMonoIndex + 1];
    }
  } else {
    // 當前是偶數位置，需要與上一張合併
    if (currentMonoIndex - 1 >= 0) {
      firstCard = monoCards[currentMonoIndex - 1];
      secondCard = originalCard;
    }
  }
  
  if (firstCard && secondCard) {
    // 從兩個 Mono card 的標題重建 Stereo 標題
    const firstTitle = firstCard.querySelector('.text-xs.tracking-wider').textContent.trim();
    const secondTitle = secondCard.querySelector('.text-xs.tracking-wider').textContent.trim();
    
    // 解析標題以重建 Stereo 格式
    const stereoTitle = reconstructOutputStereoTitle(firstTitle, secondTitle);
    const outputRange = reconstructOutputRange(firstTitle, secondTitle);
    
    // 創建 Stereo card
    const stereoCard = createOutputStereoCard(stereoTitle, outputRange, 'Stereo');
    
    // 獲取第一張卡片在容器中的位置
    const firstCardIndex = Array.from(container.children).indexOf(firstCard);
    
    // 移除兩個 Mono card
    firstCard.remove();
    secondCard.remove();
    
    // 在原始位置插入 Stereo card
    if (firstCardIndex >= 0 && firstCardIndex < container.children.length) {
      container.insertBefore(stereoCard, container.children[firstCardIndex]);
    } else {
      container.appendChild(stereoCard);
    }

    // 重新綁定事件
    bindOutputModeChangeEvents();
    bindOutputManagementApiEvents();  // 綁定新卡片的 enabled toggle API 呼叫事件
  }
}

// 從兩個 Output Mono 標題重建 Stereo 標題
function reconstructOutputStereoTitle(title1, title2) {
  // 解析第一個標題 (例如: "Output 1" 或 "Pre-Out 9")
  const match1 = title1.match(/^(.+?)\s+(\d+)$/);
  if (!match1) return title1;
  
  const baseName = match1[1]; // "Output" 或 "Pre-Out"
  const number1 = match1[2];  // "1" 或 "9"
  
  // 解析第二個標題 (例如: "Output 2" 或 "Pre-Out 10")
  const match2 = title2.match(/^(.+?)\s+(\d+)$/);
  if (!match2) return title1;
  
  const number2 = match2[2];  // "2" 或 "10"
  
  // 重建 Stereo 標題格式
  return `${baseName} ${number1} & ${number2}`;
}

// 從兩個 Output Mono 標題重建輸出範圍
function reconstructOutputRange(title1, title2) {
  // 解析第一個標題
  const match1 = title1.match(/\d+/);
  const match2 = title2.match(/\d+/);
  
  if (match1 && match2) {
    const num1 = parseInt(match1[0]);
    const num2 = parseInt(match2[0]);
    return `${Math.min(num1, num2)}-${Math.max(num1, num2)}`;
  }
  
  return "1-2"; // 預設值
}

// 創建 Output Mono card
function createOutputMonoCard(outputNumber, mode) {
  const card = document.createElement('div');
  card.className = 'w-[calc(50%-0.5rem)] card bg-base-100 border border-base-300 shadow-md min-w-[320px] output-card';
  card.setAttribute('data-output', outputNumber.toString());
  
  // 判斷是 Output 還是 Pre-Out
  const isPreOut = outputNumber >= 9;
  const baseName = isPreOut ? 'Pre-Out' : 'Output';
  const outputName = `${baseName} ${outputNumber}`;
  
  card.innerHTML = `
    <div class="card-body">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${outputName}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${outputName}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24 output-mode-select">
              <option>Mono</option>
              <option>Stereo</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 創建 Output Stereo card
function createOutputStereoCard(title, outputRange, mode) {
  const card = document.createElement('div');
  card.className = 'w-full card bg-base-100 border border-base-300 shadow-md min-w-[320px] output-card';
  card.setAttribute('data-output', outputRange);
  
  card.innerHTML = `
    <div class="card-body">
      <div class="grid grid-cols-[1fr_auto] items-start gap-0">
        <div class="flex flex-col gap-4 ">
          <div class="text-xs tracking-wider text-base-content/70 uppercase">${title}</div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Name</span>
            <input class="input input-bordered input-xs max-w-48" type="text" value="${title}">
          </div>
          <div class="flex items-center gap-3">
            <span class="w-10 text-sm">Mode</span>
            <select class="select select-bordered select-xs w-24 output-mode-select">
              <option>Stereo</option>
              <option>Mono</option>
            </select>
          </div>
        </div>
        <div class="flex flex-col justify-between items-center h-full">
          <div class="flex items-center gap-2">
            <span class="text-xs font-medium">Enabled</span>
            <input class="toggle toggle-success toggle-sm" type="checkbox" checked="">
          </div>
        </div>
      </div>
    </div>
  `;
  
  return card;
}

// 檢查是否為 Output Mono card
function isOutputMonoCard(card) {
  const titleElement = card.querySelector('.text-xs.tracking-wider');
  if (!titleElement) return false;
  
  const title = titleElement.textContent.trim();
  const hasOutputNumber = /\d+$/.test(title);
  const hasOutputData = card.hasAttribute('data-output');
  const isSingleOutput = !title.includes('&');
  
  return hasOutputNumber && hasOutputData && isSingleOutput;
}

// 綁定 Clear Profile 按鈕事件
function bindClearProfileButtonEvents(card) {
  const clearProfileButton = card.querySelector('.load-profile-panel .btn-error');
  if (clearProfileButton) {
    // 移除舊的事件監聽器（如果有的話）
    clearProfileButton.removeEventListener('click', clearProfileButton.clearProfileHandler);
    
    // 添加新的事件監聽器
    clearProfileButton.clearProfileHandler = function() {
      // 找到同一個 card 內的參數面板和載入配置面板
      const modelPanels = card.querySelectorAll('.model-panel');
      const parameterPanels = card.querySelectorAll('.parameter-panel');
      const loadProfilePanel = card.querySelector('.load-profile-panel');
      
      if (parameterPanels.length > 0 && loadProfilePanel) {
        // 顯示Model面板
        modelPanels.forEach(panel => {
          panel.classList.remove('hidden');
        });

        // 顯示參數面板
        parameterPanels.forEach(panel => {
          panel.classList.remove('hidden');
        });
        
        // 隱藏載入配置面板
        loadProfilePanel.classList.add('hidden');
      }
    };
    
    clearProfileButton.addEventListener('click', clearProfileButton.clearProfileHandler);
  }
}

// 根據選擇的 Model 更新載入配置面板中的項目顯示
function updateLoadProfileItems(loadProfilePanel, selectedModel) {
  // 找到載入配置面板中所有帶有 data-models 屬性的項目
  const items = loadProfilePanel.querySelectorAll('[data-models]');
  
  items.forEach(item => {
    const models = item.getAttribute('data-models');
    if (models) {
      const modelList = models.split(',');
      
      // 檢查選擇的 Model 是否在 data-models 列表中
      if (modelList.includes(selectedModel)) {
        // 顯示項目
        item.style.display = '';
      } else {
        // 隱藏項目
        item.style.display = 'none';
      }
    }
  });
}

// 更新載入配置面板中的 model-description
function updateLoadProfileModelDescription(card, selectedModel) {
  const loadProfilePanel = card.querySelector('.load-profile-panel');
  if (!loadProfilePanel) return;
  
  const modelDescriptionDiv = loadProfilePanel.querySelector('.model-description');
  if (!modelDescriptionDiv) return;
  
  // 定義 Model 說明對應關係
  const modelDescriptionMap = {
    'Ci160RR-THX': {
      title: 'Ci160RR-THX',
      description: '6.5" round in-ceiling speaker with THX Ultra2 certification'
    },
    'Ci200QR': {
      title: 'Ci200QR',
      description: '8" round in-ceiling speaker'
    },
    'Ci200QR-THX': {
      title: 'Ci200QR-THX',
      description: '8" round in-ceiling speaker with THX Select certification'
    },
    'Ci250RRb-THX': {
      title: 'Ci250RRb-THX',
      description: '10" round in-ceiling subwoofer with THX Select performance'
    },
    'Ci3120RLb-THX': {
      title: 'Ci3120RLb-THX',
      description: '12" rectangular in-wall subwoofer with THX Ultra2 performance'
    },
    'Ci3160RLM-THX': {
      title: 'Ci3160RLM-THX',
      description: 'Three-way rectangular in-wall speaker with THX Ultra2 certification'
    },
    'Ci5160RLM-THX': {
      title: 'Ci5160RLM-THX',
      description: 'Flagship three-way in-wall speaker with THX Ultra2 certification'
    },
    'Ci5160REFM-THX': {
      title: 'Ci5160REFM-THX',
      description: 'Flagship three-way in-wall speaker with THX Ultra2 certification'
    },
    'CiSL160Q': {
      title: 'CiSL160Q',
      description: 'Weather-resistant outdoor speaker'
    }
  };
  
  const modelInfo = modelDescriptionMap[selectedModel];
  if (modelInfo) {
    // 更新標題（第一個 div）
    const titleDiv = modelDescriptionDiv.querySelector('.font-bold.text-lg');
    if (titleDiv) {
      titleDiv.textContent = modelInfo.title;
    }
    
    // 更新描述（第二個 p 標籤）
    const descriptionP = modelDescriptionDiv.querySelector('p.text-sm.text-base-content\\/70');
    if (descriptionP) {
      descriptionP.textContent = modelInfo.description;
    }
  }
}

// 重置載入配置面板中的 model-description
function resetLoadProfileModelDescription(card) {
  const loadProfilePanel = card.querySelector('.load-profile-panel');
  if (!loadProfilePanel) return;
  
  const modelDescriptionDiv = loadProfilePanel.querySelector('.model-description');
  if (!modelDescriptionDiv) return;
  
  // 重置標題
  const titleDiv = modelDescriptionDiv.querySelector('.font-bold.text-lg');
  if (titleDiv) {
    titleDiv.textContent = 'Select a model';
  }
  
  // 重置描述
  const descriptionP = modelDescriptionDiv.querySelector('p.text-sm.text-base-content\\/70');
  if (descriptionP) {
    descriptionP.textContent = 'Please select a model to view details';
  }
}
