// 頻率響應圖表系統
class FrequencyResponseChart {
  constructor(canvasId, zoneId) {
    this.canvas = document.getElementById(canvasId);
    this.ctx = this.canvas.getContext('2d');
    this.width = this.canvas.width;
    this.height = this.canvas.height;
    this.zoneId = zoneId; // 新增：儲存 zone ID
    
    // 圖表設定
    this.freqMin = 20;  // 20 Hz
    this.freqMax = 20000;  // 20 kHz
    this.gainMin = -24;  // -24 dB
    this.gainMax = 12;   // 12 dB
    
    // 儲存參數
    this.parameters = {
      highpass: { enabled: false, frequency: 80, order: 2, shape: 'butterworth' },
      lowpass: { enabled: false, frequency: 2000, order: 2, shape: 'butterworth' },
      eq1: { enabled: false, type: 'peaking', frequency: 1000, gain: 3, q: 1 },
      eq2: { enabled: false, type: 'peaking', frequency: 1000, gain: 3, q: 1 },
      eq3: { enabled: false, type: 'peaking', frequency: 1000, gain: 3, q: 1 },
      eq4: { enabled: false, type: 'peaking', frequency: 1000, gain: 3, q: 1 },
      eq5: { enabled: false, type: 'peaking', frequency: 1000, gain: 3, q: 1 }
    };
    
    // 滑鼠懸停相關
    this.isHovering = false;
    this.hoverPoint = null;
    this.tooltip = null;
    
    this.init();
  }
  
  init() {
    this.setupCanvas();
    this.drawGrid();
    this.updateParameters();
    this.draw();
    this.setupMouseEvents();
  }
  
  setupCanvas() {
    // 設定 canvas 為高 DPI 顯示
    const dpr = window.devicePixelRatio || 1;
    const rect = this.canvas.getBoundingClientRect();
    
    // 如果 canvas 被隱藏，getBoundingClientRect 會返回 0 尺寸
    // 在這種情況下，使用 CSS 樣式中的尺寸
    let width, height;
    if (rect.width === 0 || rect.height === 0) {
      // 從 CSS 樣式中獲取尺寸
      const computedStyle = window.getComputedStyle(this.canvas);
      width = parseFloat(computedStyle.width);
      height = parseFloat(computedStyle.height);
      // console.log(`Canvas hidden, using CSS dimensions: ${width} x ${height}`);
    } else {
      width = rect.width;
      height = rect.height;
    }
    
    this.canvas.width = width * dpr;
    this.canvas.height = height * dpr;
    this.ctx.scale(dpr, dpr);
    
    this.width = width;
    this.height = height;
  }
  
  // 更新參數
  updateParameters() {
    // 先重設所有參數為預設值
    Object.keys(this.parameters).forEach(param => {
      Object.keys(this.parameters[param]).forEach(key => {
        if (typeof this.parameters[param][key] === 'boolean') {
          this.parameters[param][key] = false;
        } else if (typeof this.parameters[param][key] === 'number') {
          if (key === 'order') this.parameters[param][key] = 2;
          else if (key === 'frequency') this.parameters[param][key] = 1000;
          else if (key === 'gain') this.parameters[param][key] = 3;
          else if (key === 'q') this.parameters[param][key] = 1;
        } else if (typeof this.parameters[param][key] === 'string') {
          if (key === 'shape') this.parameters[param][key] = 'butterworth';
          else if (key === 'type') this.parameters[param][key] = 'peaking';
        }
      });
    });

    // 只抓取當前 zone 的 input/select
    const allInputs = document.querySelectorAll(`[data-zone="${this.zoneId}"][data-parameter]`);
    allInputs.forEach(input => {
      const param = input.getAttribute('data-parameter');
      const type = input.getAttribute('data-parameter-type');
      if (!this.parameters[param]) return;

      if (input.type === 'checkbox') {
        this.parameters[param].enabled = input.checked;
      } else if (input.tagName === 'SELECT') {
        if (type) {
          if (type === 'order') {
            // 只轉數字，不限制值
            let val = parseInt(input.value, 10);
            if (isNaN(val)) val = 2;
            this.parameters[param][type] = val;
          } else {
            this.parameters[param][type] = input.value;
          }
        }
      } else if (input.type === 'number') {
        if (type) {
          let val = parseFloat(input.value);
          if (type === 'order') {
            val = parseInt(input.value, 10);
            if (isNaN(val)) val = 2;
          }
          if (!isNaN(val)) {
            this.parameters[param][type] = val;
          }
        }
      }
    });
    // 除錯
    // console.log(`Zone ${this.zoneId} parameters:`, this.parameters);
  }
  
  // 繪製網格
  drawGrid() {
    this.ctx.clearRect(0, 0, this.width, this.height);
    
    // 設定內縮邊距
    const marginLeft = 50;   // 左邊距（為Y軸標籤留空間）
    const marginBottom = 30; // 下邊距（為X軸標籤留空間）
    const marginTop = 20;    // 上邊距
    const marginRight = 20;  // 右邊距
    
    // 計算實際繪圖區域
    this.plotX = marginLeft;
    this.plotY = marginTop;
    this.plotWidth = this.width - marginLeft - marginRight;
    this.plotHeight = this.height - marginTop - marginBottom;
    
    // 設定網格樣式
    this.ctx.strokeStyle = '#e5e7eb';
    this.ctx.lineWidth = 1;
    
    // 垂直線（頻率）
    const freqSteps = [20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000];
    freqSteps.forEach(freq => {
      const x = this.plotX + this.freqToX(freq);
      this.ctx.beginPath();
      this.ctx.moveTo(x, this.plotY);
      this.ctx.lineTo(x, this.plotY + this.plotHeight);
      this.ctx.stroke();
      
      // 頻率標籤（在下方）
      this.ctx.fillStyle = '#6b7280';
      this.ctx.font = '10px Arial';
      this.ctx.textAlign = 'center';
      this.ctx.fillText(this.formatFreq(freq), x, this.plotY + this.plotHeight + 15);
    });
    
    // 水平線（增益）
    for (let gain = this.gainMin; gain <= this.gainMax; gain += 6) {
      const y = this.plotY + this.gainToY(gain);
      this.ctx.beginPath();
      this.ctx.moveTo(this.plotX, y);
      this.ctx.lineTo(this.plotX + this.plotWidth, y);
      this.ctx.stroke();
      
      // 增益標籤（在左邊）
      this.ctx.fillStyle = '#6b7280';
      this.ctx.font = '10px Arial';
      this.ctx.textAlign = 'right';
      this.ctx.fillText(`${gain}dB`, this.plotX - 5, y + 3);
    }
  }
  
  // 頻率轉換為 X 座標
  freqToX(freq) {
    return (Math.log10(freq) - Math.log10(this.freqMin)) / 
           (Math.log10(this.freqMax) - Math.log10(this.freqMin)) * this.plotWidth;
  }
  
  // 增益轉換為 Y 座標
  gainToY(gain) {
    return (this.gainMax - gain) / (this.gainMax - this.gainMin) * this.plotHeight;
  }
  
  // 格式化頻率顯示
  formatFreq(freq) {
    if (freq >= 1000) {
      return `${freq / 1000}k`;
    }
    return freq.toString();
  }
  
  // 將參數轉換為 main.js 格式
  convertToMainJSFormat() {
    const filters = [];
    
    // 高通濾波器
    if (this.parameters.highpass && this.parameters.highpass.enabled) {
      const { frequency, order, shape } = this.parameters.highpass;
      filters.push({
        isEnabled: true,
        params: {
          type: 'highpass',
          frequency: frequency,
          order: order,
          slopeShape: shape
        }
      });
    }
    
    // 低通濾波器
    if (this.parameters.lowpass && this.parameters.lowpass.enabled) {
      const { frequency, order, shape } = this.parameters.lowpass;
      filters.push({
        isEnabled: true,
        params: {
          type: 'lowpass',
          frequency: frequency,
          order: order,
          slopeShape: shape
        }
      });
    }
    
    // EQ 濾波器
    ['eq1', 'eq2', 'eq3', 'eq4', 'eq5'].forEach(eqKey => {
      const eq = this.parameters[eqKey];
      if (eq && eq.enabled) {
        filters.push({
          isEnabled: true,
          params: {
            type: eq.type,
            frequency: eq.frequency,
            gain: eq.gain,
            q: eq.q
          }
        });
      }
    });
    
    return filters;
  }
  
  // 計算總響應 - 使用我們自己的實作
  calculateTotalResponse(freq) {
    // 使用我們的頻率響應函數庫
    if (window.FrequencyResponse && window.FrequencyResponse.generateFiltersFromParameters) {
      const filters = window.FrequencyResponse.generateFiltersFromParameters(this.parameters);
      let totalGain = 0;
      
      for (const filter of filters) {
        totalGain += window.FrequencyResponse.calculateFilterResponse(freq, filter, 48000);
      }
      
      return totalGain;
    }
    
    // 備用計算方法（如果函數庫未載入）
    return 0;
  }
  
  // 繪製頻率響應曲線
  draw() {
    this.updateParameters();
    // 設定曲線樣式
    this.ctx.strokeStyle = 'oklch(45% .24 277.023)';
    this.ctx.lineWidth = 3;
    this.ctx.lineCap = 'round';
    this.ctx.lineJoin = 'round';
    // 計算響應點
    const points = [];
    const freqPoints = 1000;
    for (let i = 0; i <= freqPoints; i++) {
      const freq = this.freqMin * Math.pow(this.freqMax / this.freqMin, i / freqPoints);
      let gain = this.calculateTotalResponse(freq);
      // 超出範圍時貼著邊界走
      if (gain > this.gainMax) gain = this.gainMax;
      if (gain < this.gainMin) gain = this.gainMin;
      const x = this.plotX + this.freqToX(freq);
      const y = this.plotY + this.gainToY(gain);
      points.push({ x, y, gain });
    }
    // 0dB 的 y 座標
    const y0 = this.plotY + this.gainToY(0);
    // 填色：從左到右完整填滿
    this.ctx.save();
    this.ctx.beginPath();
    // 先從左下（0dB線）開始
    this.ctx.moveTo(points[0].x, y0);
    // 沿著曲線（或邊界）往右
    points.forEach((point) => {
      this.ctx.lineTo(point.x, point.y);
    });
    // 再從最右邊回到0dB線
    this.ctx.lineTo(points[points.length - 1].x, y0);
    this.ctx.closePath();
    this.ctx.fillStyle = 'oklch(45% .24 277.023 / 0.2)';
    this.ctx.fill();
    this.ctx.restore();
    // 繪製曲線邊框（只畫在範圍內）
    this.ctx.beginPath();
    let lastValidPoint = null;
    points.forEach((point, index) => {
      const isInRange = point.gain > this.gainMin && point.gain < this.gainMax;
      if (isInRange) {
        if (lastValidPoint === null) {
          this.ctx.moveTo(point.x, point.y);
        } else {
          const lastGain = lastValidPoint.gain;
          if (lastGain > this.gainMin && lastGain < this.gainMax) {
            this.ctx.lineTo(point.x, point.y);
          } else {
            this.ctx.moveTo(point.x, point.y);
          }
        }
        lastValidPoint = point;
      } else {
        lastValidPoint = point;
      }
    });
    this.ctx.stroke();
    // 懸停點
    if (this.isHovering && this.hoverPoint) {
      this.ctx.fillStyle = 'oklch(45% .24 277.023)';
      this.ctx.beginPath();
      this.ctx.arc(this.hoverPoint.x, this.hoverPoint.y, 4, 0, 2 * Math.PI);
      this.ctx.fill();
    }
  }
  
  // 重新繪製
  redraw() {
    this.drawGrid();
    this.draw();
  }
  
  setupMouseEvents() {
    this.canvas.addEventListener('mousemove', (e) => {
      this.handleMouseMove(e);
    });
    
    this.canvas.addEventListener('mouseleave', () => {
      this.isHovering = false;
      this.hoverPoint = null;
      this.hideTooltip();
      this.redraw();
    });
  }
  
  handleMouseMove(e) {
    const rect = this.canvas.getBoundingClientRect();
    const x = e.clientX - rect.left;
    const y = e.clientY - rect.top;
    
    // 檢查是否在繪圖區域內
    if (x < this.plotX || x > this.plotX + this.plotWidth || 
        y < this.plotY || y > this.plotY + this.plotHeight) {
      this.isHovering = false;
      this.hoverPoint = null;
      this.hideTooltip();
      return;
    }
    
    // 轉換為繪圖座標
    const plotX = x - this.plotX;
    const plotY = y - this.plotY;
    
    // 檢查是否在曲線附近
    const freq = this.xToFreq(plotX);
    const expectedGain = this.calculateTotalResponse(freq);
    const expectedY = this.gainToY(expectedGain);
    
    // 如果滑鼠在曲線附近（5像素範圍內）
    if (Math.abs(plotY - expectedY) < 5) {
      this.isHovering = true;
      this.hoverPoint = { x, y, freq, gain: expectedGain };
      this.showTooltip(e.clientX, e.clientY, freq, expectedGain);
    } else {
      this.isHovering = false;
      this.hoverPoint = null;
      this.hideTooltip();
    }
  }
  
  showTooltip(mouseX, mouseY, freq, gain) {
    if (!this.tooltip) {
      this.tooltip = document.createElement('div');
      this.tooltip.style.cssText = `
        position: fixed;
        background: rgba(0, 0, 0, 0.8);
        color: white;
        padding: 8px 12px;
        border-radius: 4px;
        font-size: 12px;
        font-family: monospace;
        pointer-events: none;
        z-index: 1000;
        white-space: pre-line;
      `;
      document.body.appendChild(this.tooltip);
    }
    
    this.tooltip.textContent = `${freq.toFixed(1)} Hz\n${gain.toFixed(1)} dB`;
    this.tooltip.style.left = (mouseX + 10) + 'px';
    this.tooltip.style.top = (mouseY - 10) + 'px';
    this.tooltip.style.display = 'block';
  }
  
  hideTooltip() {
    if (this.tooltip) {
      this.tooltip.style.display = 'none';
    }
  }
  
  xToFreq(x) {
    return Math.pow(10, Math.log10(this.freqMin) + 
      (Math.log10(this.freqMax) - Math.log10(this.freqMin)) * (x / this.plotWidth));
  }
}

// 初始化圖表
document.addEventListener('DOMContentLoaded', function() {
  // 等待頻率響應函數庫載入
  const checkFrequencyResponse = () => {
    if (window.FrequencyResponse && window.FrequencyResponse.generateFiltersFromParameters) {
      // console.log('FrequencyResponse available, initializing charts...');
      
      // 儲存所有圖表實例
      window.chartInstances = {};
      
      // 為每個 output 卡片創建圖表實例
      const outputCards = document.querySelectorAll('.card.bg-base-100');
      // console.log(`Found ${outputCards.length} output cards`);
      
      outputCards.forEach((card, index) => {
        const zoneId = (index + 1).toString();
        const canvasId = `frequencyChart-${zoneId}`;
        
        // 檢查是否有對應的 canvas
        const canvas = document.getElementById(canvasId);
        // console.log(`Looking for canvas ${canvasId}:`, canvas);
        
        if (canvas) {
          // console.log(`Canvas ${canvasId} dimensions: ${canvas.width} x ${canvas.height}`);
          // console.log(`Canvas ${canvasId} style:`, canvas.style.cssText);
          // console.log(`Canvas ${canvasId} parent display:`, canvas.parentElement.style.display);
          
          // 創建圖表實例
          const chart = new FrequencyResponseChart(canvasId, zoneId);
          window.chartInstances[zoneId] = chart;
          
          // console.log(`Created chart for Zone ${zoneId}`);
        } else {
          console.error(`Canvas ${canvasId} not found for Zone ${zoneId}`);
        }
      });
      
      // console.log('All chart instances:', window.chartInstances);
      
      // 監聽參數變化 - 只更新當前顯示的圖表
      const parameterInputs = document.querySelectorAll('input[data-parameter], select[data-parameter]');
      parameterInputs.forEach(input => {
        input.addEventListener('change', () => {
          updateCurrentChart();
        });
        input.addEventListener('input', () => {
          updateCurrentChart();
        });
      });
      
      // 監聽視窗大小變化
      window.addEventListener('resize', () => {
        Object.values(window.chartInstances).forEach(chart => {
          chart.setupCanvas();
          chart.redraw();
        });
      });
      
      // 初始化顯示第一個圖表
      if (Object.keys(window.chartInstances).length > 0) {
        // 初始化所有圖表，但只顯示第一個
        Object.values(window.chartInstances).forEach((chart, index) => {
          chart.redraw();
          // console.log(`Initialized chart ${index + 1}`);
        });
        // console.log('All charts initialized');
      }
      
    } else {
      // 如果函數庫還沒載入，等待一下再試
      setTimeout(checkFrequencyResponse, 100);
    }
  };
  
  // 更新當前顯示的圖表
  function updateCurrentChart() {
    if (!window.chartInstances) {
      // console.log('No chart instances available');
      return;
    }
    
    // 檢查當前頁面類型
    const currentPage = document.body.getAttribute('data-page');
    // console.log('Current page:', currentPage);
    
    if (currentPage === 'output') {
      // 在 output 頁面，找到當前顯示的卡片
      const visibleCard = document.querySelector('.card.bg-base-100[style*="block"]') || 
                         document.querySelector('.card.bg-base-100:not([style*="none"])');
      
      // console.log('Visible card:', visibleCard);
      
      if (visibleCard) {
        // 找到卡片的索引來確定 zone ID
        const allCards = document.querySelectorAll('.card.bg-base-100');
        const cardIndex = Array.from(allCards).indexOf(visibleCard);
        const zoneId = (cardIndex + 1).toString();
        
        // console.log(`Card index: ${cardIndex}, Zone ID: ${zoneId}`);
        
        const chart = window.chartInstances[zoneId];
        if (chart) {
          // console.log(`Found chart for Zone ${zoneId}, canvas:`, chart.canvas);
          // console.log(`Canvas dimensions: ${chart.canvas.width} x ${chart.canvas.height}`);
          // console.log(`Canvas style display:`, chart.canvas.style.display);
          // console.log(`Canvas parent display:`, chart.canvas.parentElement.style.display);
          
          // 重新設置 canvas 尺寸，因為隱藏的 canvas 尺寸會變成 0
          chart.setupCanvas();
          
          chart.redraw();
          // console.log(`Updated chart for Zone ${zoneId}`);
        } else {
          console.error(`Chart for Zone ${zoneId} not found`);
          // console.log('Available charts:', Object.keys(window.chartInstances));
        }
      } else {
        // console.log('No visible card found');
        // 如果找不到顯示的卡片，更新第一個圖表
        const firstChart = window.chartInstances['1'];
        if (firstChart) {
          firstChart.redraw();
          // console.log('Updated first chart (fallback)');
        }
      }
    } else {
      // 在其他頁面，更新所有圖表
      Object.values(window.chartInstances).forEach(chart => {
        chart.redraw();
      });
      // console.log('Updated all charts');
    }
  }
  
  // 暴露到全域，讓 app.js 可以調用
  window.updateCurrentChart = updateCurrentChart;
  
  checkFrequencyResponse();
});
