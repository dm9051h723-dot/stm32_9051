// ================= ADAU1467 Software Safeload (SPI) =================
// 將此檔交給外包工程師：只需實作 spi_write() 與 delay_us() 即可。
// ===================================================================

#include <stdint.h>
#include <string.h>
#include <math.h>

#include "adau1467_safeload.h"
#include "CiAmplifierPOCv02_20250902_IC_1_PARAM.h"

#include "ADAU1647.h"

#include "Delay/Delay.h"
#include "GPIO/GPIO.h"
#include "SPI/SPI_Master.h"

#define ADAU1467_ADDR   0x00
#define VOLUME_TABLE_SIZE  101

typedef struct {
    int32_t b2;
    int32_t b1;
    int32_t b0;
    int32_t a2;
    int32_t a1;
} BiquadCoeffs_t;

static const float VolumeTable[101] = {
    0.00316226482391357f, 0.003349640794727553f, 0.003548119489820974f, 0.003758358786967009f, 0.003981055545647601f,
    0.004216947916864926f, 0.004466817789817781f, 0.004731493383552669f, 0.005011851992179859f, 0.005308822892753732f,
    0.005623390021133423f, 0.005956649899482726f, 0.006309569001471304f, 0.006683468797356231f, 0.007079456504393720f,
    0.007498918705946637f, 0.007943271928839262f, 0.008413969924005698f, 0.008912503685149637f, 0.009440600633973480f,
    0.009999990463256836f, 0.0105925202369690f, 0.0112201571464539f, 0.0118850469589233f, 0.0125892758369446f,
    0.0133352279663086f, 0.0141253471374512f, 0.0149623751640320f, 0.0158489346504211f, 0.0167880654335022f,
    0.0177828073501587f, 0.0188364982604980f, 0.0199525952339172f, 0.0211349129676819f, 0.0223872065544128f,
    0.0237137079238892f, 0.0251188874244690f, 0.0266072506904606f, 0.0281838178634644f, 0.0298538208007813f,
    0.0316227674484253f, 0.0334965586662292f, 0.0354813337326050f, 0.0375837683677673f, 0.0398107171058655f,
    0.0421696305274963f, 0.0446683764457703f, 0.0473151206970215f, 0.0501187443733215f, 0.0530884265899658f,
    0.0562341213226318f, 0.0595661997795105f, 0.0630957484245300f, 0.0668343901634216f, 0.0707945823669434f,
    0.0749894380569458f, 0.0794328451156616f, 0.0841395258903503f, 0.0891250967979431f, 0.0944060683250427f,
    0.100000023841858f, 0.105925381183624f, 0.112201869487762f, 0.118850231170654f, 0.125892519950867f,
    0.133352160453796f, 0.141253769397736f, 0.149623572826385f, 0.158489346504211f, 0.167880415916443f,
    0.177827954292297f, 0.188364923000336f, 0.199526250362396f, 0.211348891258240f, 0.223872125148773f,
    0.237137377262115f, 0.251188635826111f, 0.266072511672974f, 0.281838297843933f, 0.298538267612457f,
    0.316227793693542f, 0.334965467453003f, 0.354813396930695f, 0.375837385654449f, 0.398107171058655f,
    0.421696484088898f, 0.446683585643768f, 0.473151266574860f, 0.501187205314636f, 0.530884444713593f,
    0.562341332435608f, 0.595662117004395f, 0.630957365036011f, 0.668343901634216f, 0.707945764064789f,
    0.749894201755524f, 0.794328212738037f, 0.841395139694214f, 0.891250908374786f, 0.944060862064362f,
    1.000000000000000f
};

void ADAU1647_Init(void)
{
    DSP_Init();
}

int ADAU1647_Set_Zone_Volume(ADAU1647_Zone_Index index, uint8_t volume)
{
	uint8_t tmp[4];
	uint32_t word;
	
	if(volume<0 || volume>=VOLUME_TABLE_SIZE) return;

	word = MOD_ZONE1_ZONE1_VOLUME_ALG0_SLEW_MODE_FIXPT;

	be32(word,tmp);
	DSP_WriteBytes(ADAU1467_ADDR, MOD_ZONE1_ZONE1_VOLUME_ALG0_SLEW_MODE_ADDR, tmp, 4);

    word = float_to_8p24(VolumeTable[volume]);

	DSP_SafeloadWrite(MOD_ZONE1_ZONE1_VOLUME_ALG0_TARGET_ADDR, &word, 4);
}

void ADAU1647_Set_Peaking_EQ(ADAU1647_Zone_Index index, float fc, float gain_db, float Q)
{
    const float fs = 48000.0f;
    float omega_0 = 2.0f * M_PI * fc / fs;
    
    // **修正：根據 ADI 演算法，A 的計算公式為 10^(G/40)**
    float A = powf(10.0f, gain_db / 40.0f);
    
    // **修正：根據 ADI 演算法，alpha 的計算公式包含 sqrt(A)**
    float alpha = sinf(omega_0) / (2.0f * Q) * sqrtf(A);
    
    float beta = cosf(omega_0);

    // **根據 ADI 演算法計算 b 係數**
    float b0_float = 1.0f + alpha * A;
    float b1_float = -2.0f * beta;
    float b2_float = 1.0f - alpha * A;
    
    // **根據 ADI 演算法計算 a 係數**
    float a0_float = 1.0f + alpha / A;
    float a1_float = -2.0f * beta;
    float a2_float = 1.0f - alpha / A;
    
    // **正規化係數，將所有係數除以 a0**
    BiquadCoeffs_t coeffs;
    coeffs.b0 = float_to_8_24(b0_float / a0_float);
    coeffs.b1 = float_to_8_24(b1_float / a0_float);
    coeffs.b2 = float_to_8_24(b2_float / a0_float);
    coeffs.a1 = float_to_8_24(a1_float / a0_float);
    coeffs.a2 = float_to_8_24(a2_float / a0_float);

	DSP_SafeloadWrite(MOD_OUTPUT5_OUTPUT5_GENERALEQ_ALG0_STAGE2_B0_ADDR, (int32_t*)&coeffs, 5);
}

void ADAU1647_Set_Low_Shelf_EQ(ADAU1647_Zone_Index index, float fc, float gain_db)
{
    const float fs = 48000.0f;
    
    // Low Shelf 演算法通常不使用 Q 值，而是將其內建在公式中
    float omega_0 = 2.0f * M_PI * fc / fs;
    
    // 根據 ADI 演算法，A 的計算公式為 10^(G/40)
    float A = powf(10.0f, gain_db / 40.0f);
    
    // 根據您提供的 Low Shelf 演算法計算係數
    float alpha = sinf(omega_0) / 2.0f;
    float beta = cosf(omega_0);

    // 根據正確的 Low Shelf 公式計算 b 係數
    float b0_float = A * ((A + 1.0f) - (A - 1.0f) * beta + 2.0f * sqrtf(A) * alpha);
    float b1_float = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * beta);
    float b2_float = A * ((A + 1.0f) - (A - 1.0f) * beta - 2.0f * sqrtf(A) * alpha);
    
    // 根據正確的 Low Shelf 公式計算 a 係數
    float a0_float = (A + 1.0f) + (A - 1.0f) * beta + 2.0f * sqrtf(A) * alpha;
    float a1_float = -2.0f * ((A - 1.0f) + (A + 1.0f) * beta);
    float a2_float = (A + 1.0f) + (A - 1.0f) * beta - 2.0f * sqrtf(A) * alpha;
    
    BiquadCoeffs_t coeffs;
    
    // 正規化係數，將所有係數除以 a0_float
    coeffs.b0 = float_to_8_24(b0_float / a0_float);
    coeffs.b1 = float_to_8_24(b1_float / a0_float);
    coeffs.b2 = float_to_8_24(b2_float / a0_float);
    coeffs.a1 = float_to_8_24(a1_float / a0_float);
    coeffs.a2 = float_to_8_24(a2_float / a0_float);

	DSP_SafeloadWrite(MOD_OUTPUT5_OUTPUT5_GENERALEQ_ALG0_STAGE3_B0_ADDR, (int32_t*)&coeffs, 5);
}

void ADAU1647_Set_High_Shelf_EQ(ADAU1647_Zone_Index index, float fc, float gain_db)
{
    const float fs = 48000.0f;
    
    // **修正：根據您提供的 High Shelf 演算法計算係數**
    float A = powf(10.0f, gain_db / 40.0f);
    float omega_0 = 2.0f * M_PI * fc / fs;
    float alpha = sinf(omega_0) / 2.0f;
    float beta = cosf(omega_0);
    
    float b0_float = A * ((A + 1.0f) + (A - 1.0f) * beta + 2.0f * sqrtf(A) * alpha);
    float b1_float = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * beta);
    float b2_float = A * ((A + 1.0f) + (A - 1.0f) * beta - 2.0f * sqrtf(A) * alpha);
    
    float a0_float = (A + 1.0f) - (A - 1.0f) * beta + 2.0f * sqrtf(A) * alpha;
    float a1_float = 2.0f * ((A - 1.0f) - (A + 1.0f) * beta);
    float a2_float = (A + 1.0f) - (A - 1.0f) * beta - 2.0f * sqrtf(A) * alpha;
    
    BiquadCoeffs_t coeffs;
    
    // **正規化係數，將所有係數除以 a0_float**
    coeffs.b0 = float_to_8_24(b0_float / a0_float);
    coeffs.b1 = float_to_8_24(b1_float / a0_float);
    coeffs.b2 = float_to_8_24(b2_float / a0_float);
    coeffs.a1 = float_to_8_24(a1_float / a0_float);
    coeffs.a2 = float_to_8_24(a2_float / a0_float);

	DSP_SafeloadWrite(MOD_OUTPUT5_OUTPUT5_GENERALEQ_ALG0_STAGE4_B0_ADDR, (int32_t*)&coeffs, 5);
}

void ADAU1647_Set_EQ_Low_Pass(ADAU1647_Zone_Index index, float fc)
{
    const float fs = 48000.0f;
    
    // **修正：根據您提供的 General 2nd Order Low Pass 演算法計算係數**
    float C = tanf(M_PI * fc / fs);
    float D = 1.0f + 1.41421356f * C + C * C;
    
    BiquadCoeffs_t coeffs;
    
    coeffs.b0 = float_to_8_24((C * C) / D);
    coeffs.b1 = float_to_8_24((2.0f * C * C) / D);
    coeffs.b2 = float_to_8_24((C * C) / D);
    coeffs.a1 = float_to_8_24((2.0f * (C * C - 1.0f)) / D);
    coeffs.a2 = float_to_8_24((1.0f - 1.41421356f * C + C * C) / D);

	DSP_SafeloadWrite(MOD_OUTPUT5_OUTPUT5_GENERALEQ_ALG0_STAGE0_B0_ADDR, (int32_t*)&coeffs, 5);
}

void ADAU1647_Set_EQ_High_Pass(ADAU1647_Zone_Index index, float fc)
{
    const float fs = 48000.0f;
    
    // **修正：根據您提供的 General 2nd Order High Pass 演算法計算係數**
    float C = tanf(M_PI * fc / fs);
    float D = 1.0f + 1.41421356f * C + C * C;
    
    BiquadCoeffs_t coeffs;
    
    coeffs.b0 = float_to_8_24(1.0f / D);
    coeffs.b1 = float_to_8_24(-2.0f / D);
    coeffs.b2 = float_to_8_24(1.0f / D);
    coeffs.a1 = float_to_8_24((2.0f * (C * C - 1.0f)) / D);
    coeffs.a2 = float_to_8_24((1.0f - 1.41421356f * C + C * C) / D);

	DSP_SafeloadWrite(MOD_OUTPUT5_OUTPUT5_GENERALEQ_ALG0_STAGE1_B0_ADDR, (int32_t*)&coeffs, 5);
}
