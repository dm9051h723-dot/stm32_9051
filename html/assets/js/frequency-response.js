// 頻率響應計算函數庫
// 直接從 main.js 複製的函數實作

// 等待 main.js 載入後，將函數暴露到全域
function exposeMainJSFunctions() {
  // 檢查 main.js 是否已載入
  if (typeof window.wS === 'function' && typeof window.ES === 'function') {
    // 將函數暴露到全域
    window.FrequencyResponse = {
      // 主要函數
      generateFilters: window.wS,
      calculateResponse: window.ES,
      calculateTotalResponse: window.MS,
      
      // 濾波器係數計算函數
      calculateButterworthLowpass: window.SS,
      calculateButterworthHighpass: window._S,
      calculateLinkwitzRileyLowpass: window.yS,
      calculateLinkwitzRileyHighpass: window.vS,
      
      // 基本濾波器函數
      calculateSimpleLowpass: window.sf,
      calculateSimpleHighpass: window.lf,
      calculateLowpassEQ: window.Io,
      calculateHighpassEQ: window.tr,
      
      // EQ 濾波器函數
      calculatePeakingFilter: window.pS,
      calculateLowShelf: window.bS,
      calculateHighShelf: window.xS,
      
      // 輔助函數
      calculateButterworthOrder: calculateButterworthOrder,
      
      // 我們的備用函數
      generateFiltersFromParameters: generateFiltersFromParameters,
      calculateFilterResponse: calculateFilterResponse
    };
    
    // console.log('Main.js functions exposed to window.FrequencyResponse');
  } else {
    // 如果 main.js 還沒載入，等待一下再試
    setTimeout(exposeMainJSFunctions, 100);
  }
}

// 在 DOM 載入後開始檢查
document.addEventListener('DOMContentLoaded', function() {
  exposeMainJSFunctions();
});

// 也立即檢查一次（以防 DOM 已經載入）
exposeMainJSFunctions();

// 如果 main.js 函數無法存取，使用備用的實作
// 這些是從 main.js 直接複製的函數

// 峰值 EQ 濾波器係數計算 (從 main.js 的 pS 函數)
function calculatePeakingFilter(sampleRate, frequency, gain, q) {
    const pi = Math.PI;
    const w0 = Math.tan(pi * frequency / sampleRate);
    const w0Squared = w0 * w0;
    const A = Math.pow(10, gain / 20);
    const alpha = q * pi * frequency / (sampleRate * w0);
    const alphaSqrt = alpha / Math.sqrt(A);
    const alphaSqrtA = alpha * Math.sqrt(A);
    
    const b0 = w0Squared + w0 / alphaSqrt + 1;
    const b1 = 2 * w0Squared - 2;
    const b2 = w0Squared - w0 / alphaSqrt + 1;
    const a0 = w0Squared + w0 / alphaSqrtA + 1;
    const a1 = 2 * w0Squared - 2;
    const a2 = w0Squared - w0 / alphaSqrtA + 1;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: 1
    };
}

// 低通 EQ 濾波器係數計算 (從 main.js 的 Io 函數)
function calculateLowpassEQ(sampleRate, frequency, q) {
    const w0 = Math.tan(Math.PI * frequency / sampleRate);
    const w0Squared = w0 * w0;
    const b0 = 1;
    const b1 = 2;
    const b2 = 1;
    const a0 = w0Squared + w0 / q + 1;
    const a1 = 2 * w0Squared - 2;
    const a2 = w0Squared - w0 / q + 1;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: w0Squared
    };
}

// 高通 EQ 濾波器係數計算 (從 main.js 的 tr 函數)
function calculateHighpassEQ(sampleRate, frequency, q) {
    const w0 = Math.tan(Math.PI * frequency / sampleRate);
    const w0Squared = w0 * w0;
    const b0 = 1;
    const b1 = -2;
    const b2 = 1;
    const a0 = w0Squared + w0 / q + 1;
    const a1 = 2 * w0Squared - 2;
    const a2 = w0Squared - w0 / q + 1;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: 1
    };
}

// 低架濾波器係數計算 (從 main.js 的 bS 函數)
function calculateLowShelf(sampleRate, frequency, gain, q) {
    const pi = Math.PI;
    const A = Math.pow(10, -gain / 80);
    const w0 = Math.tan(pi * frequency / sampleRate);
    const alpha = w0 * A;
    const beta = w0 / A;
    const alphaSquared = alpha * alpha;
    const betaSquared = beta * beta;
    const qFactor = q * pi * frequency / (sampleRate * w0);
    
    const b0 = betaSquared + beta / qFactor + 1;
    const b1 = 2 * betaSquared - 2;
    const b2 = betaSquared - beta / qFactor + 1;
    const a0 = alphaSquared + alpha / qFactor + 1;
    const a1 = 2 * alphaSquared - 2;
    const a2 = alphaSquared - alpha / qFactor + 1;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: 1
    };
}

// 高架濾波器係數計算 (從 main.js 的 xS 函數)
function calculateHighShelf(sampleRate, frequency, gain, q) {
    const pi = Math.PI;
    const A = Math.pow(10, gain / 80);
    const w0 = Math.tan(pi * frequency / sampleRate);
    const alpha = w0 * A;
    const beta = w0 / A;
    const alphaSquared = alpha * alpha;
    const betaSquared = beta * beta;
    const qFactor = q * pi * frequency / (sampleRate * w0);
    
    const b0 = betaSquared + beta / qFactor + 1;
    const b1 = 2 * betaSquared - 2;
    const b2 = betaSquared - beta / qFactor + 1;
    const a0 = alphaSquared + alpha / qFactor + 1;
    const a1 = 2 * alphaSquared - 2;
    const a2 = alphaSquared - alpha / qFactor + 1;
    const gainFactor = alphaSquared / betaSquared;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: gainFactor
    };
}

// 簡單低通濾波器係數計算 (從 main.js 的 sf 函數)
function calculateSimpleLowpass(sampleRate, frequency) {
    const w0 = Math.tan(Math.PI * frequency / sampleRate);
    const b0 = 1;
    const b1 = 1;
    const b2 = 0;
    const a0 = w0 + 1;
    const a1 = w0 - 1;
    const a2 = 0;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: w0
    };
}

// 簡單高通濾波器係數計算 (從 main.js 的 lf 函數)
function calculateSimpleHighpass(sampleRate, frequency) {
    const w0 = Math.tan(Math.PI * frequency / sampleRate);
    const b0 = 1;
    const b1 = -1;
    const b2 = 0;
    const a0 = w0 + 1;
    const a1 = w0 - 1;
    const a2 = 0;
    
    return {
        b: [b0, b1, b2],
        a: [a0, a1, a2],
        gain: 1
    };
}

// Butterworth 濾波器階數計算輔助函數 (從 main.js 的 Di 函數)
function calculateButterworthOrder(frequency, order, lowpassFunc, highpassFunc) {
    const filters = [];
    
    const addLowpass = () => {
        const filter = lowpassFunc();
        filters.push({
            b: filter.b,
            a: filter.a,
            gain: filter.gain
        });
    };
    
    const addHighpass = (q) => {
        const filter = highpassFunc(q);
        filters.push({
            b: filter.b,
            a: filter.a,
            gain: filter.gain
        });
    };
    
    switch (order) {
        case 1:
            addLowpass();
            break;
        case 2:
            addHighpass(0.7071);
            break;
        case 3:
            addHighpass(1);
            addLowpass();
            break;
        case 4:
            addHighpass(1.3065);
            addHighpass(0.5412);
            break;
        case 5:
            addHighpass(1.6181);
            addHighpass(0.618);
            addLowpass();
            break;
        case 6:
            addHighpass(1.932);
            addHighpass(0.7071);
            addHighpass(0.5176);
            break;
        case 7:
            addHighpass(2.2472);
            addHighpass(0.8019);
            addHighpass(0.555);
            addLowpass();
            break;
        case 8:
            addHighpass(2.5628);
            addHighpass(0.9);
            addHighpass(0.6014);
            addHighpass(0.5098);
            break;
        default:
            throw new Error("Butterworth: Only orders up to 8 are supported");
    }
    
    return filters;
}

// Linkwitz-Riley 低通濾波器 (從 main.js 的 yS 函數)
function calculateLinkwitzRileyLowpass(sampleRate, frequency, order) {
    const roundedOrder = Math.round(order);
    if (roundedOrder % 2 !== 0) {
        throw new Error("Linkwitz-Riley lowpass: Order must be even");
    }
    
    const halfOrder = roundedOrder / 2;
    const firstStage = calculateButterworthOrder(sampleRate, halfOrder, 
        () => calculateSimpleLowpass(sampleRate, frequency),
        (q) => calculateLowpassEQ(sampleRate, frequency, q)
    );
    const secondStage = calculateButterworthOrder(sampleRate, halfOrder,
        () => calculateSimpleLowpass(sampleRate, frequency),
        (q) => calculateLowpassEQ(sampleRate, frequency, q)
    );
    
    return [...firstStage, ...secondStage];
}

// Linkwitz-Riley 高通濾波器 (從 main.js 的 vS 函數)
function calculateLinkwitzRileyHighpass(sampleRate, frequency, order) {
    const roundedOrder = Math.round(order);
    if (roundedOrder % 2 !== 0) {
        throw new Error("Linkwitz-Riley highpass: Order must be even");
    }
    
    const halfOrder = roundedOrder / 2;
    const firstStage = calculateButterworthOrder(sampleRate, halfOrder,
        () => calculateSimpleHighpass(sampleRate, frequency),
        (q) => calculateHighpassEQ(sampleRate, frequency, q)
    );
    const secondStage = calculateButterworthOrder(sampleRate, halfOrder,
        () => calculateSimpleHighpass(sampleRate, frequency),
        (q) => calculateHighpassEQ(sampleRate, frequency, q)
    );
    
    return [...firstStage, ...secondStage];
}

// Butterworth 低通濾波器 (從 main.js 的 SS 函數)
function calculateButterworthLowpass(sampleRate, frequency, order) {
    return calculateButterworthOrder(frequency, order,
        () => calculateSimpleLowpass(sampleRate, frequency),
        (q) => calculateLowpassEQ(sampleRate, frequency, q)
    );
}

// Butterworth 高通濾波器 (從 main.js 的 _S 函數)
function calculateButterworthHighpass(sampleRate, frequency, order) {
    return calculateButterworthOrder(frequency, order,
        () => calculateSimpleHighpass(sampleRate, frequency),
        (q) => calculateHighpassEQ(sampleRate, frequency, q)
    );
}

// 計算單個濾波器的頻率響應 (從 main.js 的 ES 函數)
function calculateFilterResponse(frequency, filter, sampleRate) {
    const omega = 2 * Math.PI * frequency / sampleRate;
    const cosOmega = Math.cos(omega);
    const sinOmega = Math.sin(omega);
    
    const { b, a, gain } = filter;
    
    // 計算分子（b 係數）
    const realNumerator = b[0] + b[1] * cosOmega + b[2] * (cosOmega * cosOmega - sinOmega * sinOmega);
    const imagNumerator = b[1] * sinOmega + b[2] * 2 * cosOmega * sinOmega;
    
    // 計算分母（a 係數）
    const realDenominator = a[0] + a[1] * cosOmega + a[2] * (cosOmega * cosOmega - sinOmega * sinOmega);
    const imagDenominator = a[1] * sinOmega + a[2] * 2 * cosOmega * sinOmega;
    
    // 計算幅度
    const magnitudeNumerator = Math.sqrt(realNumerator * realNumerator + imagNumerator * imagNumerator);
    const magnitudeDenominator = Math.sqrt(realDenominator * realDenominator + imagDenominator * imagDenominator);
    
    const magnitude = gain * (magnitudeNumerator / magnitudeDenominator);
    return 20 * Math.log10(magnitude);
}

// 計算多個濾波器的總頻率響應 (從 main.js 的 MS 函數)
function calculateTotalFrequencyResponse(filters, sampleRate = 48000, numPoints = 50) {
    const response = [];
    
    // 生成對數頻率點（20Hz 到 20kHz）
    const frequencies = Array.from({ length: numPoints }, (_, i) => {
        const logMin = Math.log10(20);
        const logMax = Math.log10(20000);
        return Math.pow(10, logMin + (logMax - logMin) * (i / (numPoints - 1)));
    });
    
    // 計算每個頻率點的總響應
    for (const frequency of frequencies) {
        let totalResponse = 0;
        
        for (const filter of filters) {
            totalResponse += calculateFilterResponse(frequency, filter, sampleRate);
        }
        
        response.push({
            frequency: Math.round(frequency),
            levelDb: Math.round(totalResponse * 10) / 10
        });
    }
    
    return response;
}

// 根據參數生成濾波器陣列 (從 main.js 的 wS 函數)
function generateFiltersFromParameters(parameters, sampleRate = 48000) {
    const filters = [];
    
    // 高通濾波器
    if (parameters.highpass && parameters.highpass.enabled) {
        const { frequency, order, shape } = parameters.highpass;
        if (shape === 'linkwitz-riley') {
            filters.push(...calculateLinkwitzRileyHighpass(sampleRate, frequency, order));
        } else {
            filters.push(...calculateButterworthHighpass(sampleRate, frequency, order));
        }
    }
    
    // 低通濾波器
    if (parameters.lowpass && parameters.lowpass.enabled) {
        const { frequency, order, shape } = parameters.lowpass;
        if (shape === 'linkwitz-riley') {
            filters.push(...calculateLinkwitzRileyLowpass(sampleRate, frequency, order));
        } else {
            filters.push(...calculateButterworthLowpass(sampleRate, frequency, order));
        }
    }
    
    // EQ 濾波器
    ['eq1', 'eq2', 'eq3', 'eq4', 'eq5'].forEach(eqKey => {
        const eq = parameters[eqKey];
        if (eq && eq.enabled) {
            switch (eq.type) {
                case 'peaking':
                    filters.push(calculatePeakingFilter(sampleRate, eq.frequency, eq.gain, eq.q));
                    break;
                case 'lowshelf':
                    filters.push(calculateLowShelf(sampleRate, eq.frequency, eq.gain, eq.q));
                    break;
                case 'highshelf':
                    filters.push(calculateHighShelf(sampleRate, eq.frequency, eq.gain, eq.q));
                    break;
                case 'eqLowpass':
                    filters.push(calculateLowpassEQ(sampleRate, eq.frequency, eq.q));
                    break;
                case 'eqHighpass':
                    filters.push(calculateHighpassEQ(sampleRate, eq.frequency, eq.q));
                    break;
            }
        }
    });
    
    return filters;
}

// 如果 main.js 函數無法存取，使用備用實作
if (!window.FrequencyResponse) {
    // console.log('Setting up backup FrequencyResponse implementation...');
    window.FrequencyResponse = {
        calculatePeakingFilter,
        calculateLowpassEQ,
        calculateHighpassEQ,
        calculateLowShelf,
        calculateHighShelf,
        calculateSimpleLowpass,
        calculateSimpleHighpass,
        calculateButterworthLowpass,
        calculateButterworthHighpass,
        calculateLinkwitzRileyLowpass,
        calculateLinkwitzRileyHighpass,
        calculateFilterResponse,
        calculateTotalFrequencyResponse,
        generateFiltersFromParameters
    };
    // console.log('Backup FrequencyResponse setup complete');
} else {
    // console.log('Main.js FrequencyResponse functions available');
} 