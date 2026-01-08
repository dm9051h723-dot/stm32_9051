/**
 * DSP Amplifier API Module
 * 與後端 HTTP API 的連接層
 */

const DSP_API = {
  // API Base URL (empty for same origin)
  baseUrl: '',

  // 通用錯誤處理
  handleError(error, context) {
    console.error(`[DSP_API] ${context}:`, error);
    // 可以在這裡加入 toast 通知
  },

  // 通用 fetch 包裝
  async request(url, options = {}) {
    try {
      const response = await fetch(this.baseUrl + url, {
        headers: {
          'Content-Type': 'application/json',
          ...options.headers
        },
        ...options
      });

      if (!response.ok) {
        throw new Error(`HTTP ${response.status}: ${response.statusText}`);
      }

      return await response.json();
    } catch (error) {
      this.handleError(error, `${options.method || 'GET'} ${url}`);
      throw error;
    }
  },

  // ==================== Power API ====================

  async getPower() {
    return this.request('/DSP/Power');
  },

  async setPower(powerOn) {
    return this.request('/DSP/Power', {
      method: 'POST',
      body: JSON.stringify({ power: powerOn })
    });
  },

  // ==================== Input API ====================

  async getAllInputs() {
    return this.request('/DSP/Input');
  },

  async getInput(channel) {
    return this.request(`/DSP/Input/${channel}`);
  },

  async setInput(channel, { mode, trim, enabled }) {
    return this.request(`/DSP/Input/${channel}`, {
      method: 'POST',
      body: JSON.stringify({ mode, trim, enabled: enabled ? 1 : 0 })
    });
  },

  // ==================== Zone API ====================

  async getAllZones() {
    return this.request('/DSP/Zone');
  },

  async getZone(zone) {
    return this.request(`/DSP/Zone/${zone}`);
  },

  async setZone(zone, { mode, volume, enabled, inputSels, outputSels }) {
    return this.request(`/DSP/Zone/${zone}`, {
      method: 'POST',
      body: JSON.stringify({
        mode,
        volume,
        enabled: enabled ? 1 : 0,
        inputSels,
        outputSels
      })
    });
  },

  async setZoneVolume(zone, volume) {
    // 先取得目前 zone 狀態
    const current = await this.getZone(zone);
    if (current && current.data) {
      return this.setZone(zone, {
        ...current.data,
        volume
      });
    }
    // 如果取不到，只更新 volume
    return this.request(`/DSP/Zone/${zone}`, {
      method: 'POST',
      body: JSON.stringify({ volume })
    });
  },

  // ==================== Output API ====================

  async getAllOutputs() {
    return this.request('/DSP/Output');
  },

  async getOutput(channel) {
    return this.request(`/DSP/Output/${channel}`);
  },

  async setOutputTrim(channel, mode, trim) {
    return this.request(`/DSP/Output/${channel}/Trim`, {
      method: 'POST',
      body: JSON.stringify({ mode, trim })
    });
  },

  async setOutputDelay(channel, mode, delay) {
    return this.request(`/DSP/Output/${channel}/Delay`, {
      method: 'POST',
      body: JSON.stringify({ mode, delay })
    });
  },

  async setOutputPolarity(channel, mode, polarity) {
    return this.request(`/DSP/Output/${channel}/Polarity`, {
      method: 'POST',
      body: JSON.stringify({ mode, polarity })
    });
  },

  async setOutputPinkNoise(channel, mode, enabled) {
    return this.request(`/DSP/Output/${channel}/PinkNoise`, {
      method: 'POST',
      body: JSON.stringify({ mode, enabled: enabled ? 1 : 0 })
    });
  },

  async setOutputLimiter(channel, mode, enabled, threshold) {
    return this.request(`/DSP/Output/${channel}/Limiter`, {
      method: 'POST',
      body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, threshold })
    });
  },

  async setOutputHighPass(channel, mode, enabled, freq, order, shape) {
    return this.request(`/DSP/Output/${channel}/HighPass`, {
      method: 'POST',
      body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, freq, order, shape })
    });
  },

  async setOutputLowPass(channel, mode, enabled, freq, order, shape) {
    return this.request(`/DSP/Output/${channel}/LowPass`, {
      method: 'POST',
      body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, freq, order, shape })
    });
  },

  async setOutputEQ(channel, mode, eqIndex, enabled, type, freq, gain, q) {
    return this.request(`/DSP/Output/${channel}/EQ/${eqIndex}`, {
      method: 'POST',
      body: JSON.stringify({ mode, enabled: enabled ? 1 : 0, type, freq, gain, q })
    });
  },

  // ==================== Settings API ====================

  async saveSettings() {
    return this.request('/DSP/Settings/Save', {
      method: 'POST'
    });
  },

  async resetSettings() {
    return this.request('/DSP/Settings/Reset', {
      method: 'POST'
    });
  }
};

// 導出給其他模組使用
if (typeof module !== 'undefined' && module.exports) {
  module.exports = DSP_API;
}
