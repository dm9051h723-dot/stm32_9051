
//#include "que.h"
//#include "tab.h"
//#include "function.h"
//#include "filterdesign.h"

#if  defined ( __GNUC__ )
#ifndef __weak
#define __weak   __attribute__((weak))
#endif /* __weak */
#endif


#define SIGMASTUDIOTYPE_FIXPOINT_CONVERT(x) ((long)((double)x*(double) (1<<24)))

#define SIGMASTUDIOTYPE_8_24_CONVERT(x) SIGMASTUDIOTYPE_FIXPOINT_CONVERT(x)


#define FS 48000

#define False 0
#define True  1

#define false 0
#define true  1

#define Mute_Volume_dB		-144

#define InputTrimMaxVolume 	+6 //dB
#define InputTrimMinVolume 	-24 //dB

#define OutputTrimMaxVolume +12 //dB
#define OutputTrimMinVolume -12 //dB

#define NumofEQ				5

#define DspJobPeriod	20	//ms

#define MaxDspTransferSize	64   // in byte
#define CommonLoadQueSize	256//512
#define CommonLoadQueSizeMask	(CommonLoadQueSize-1)


typedef enum _CommonLoadBufferStatus_e_
{
	CLB_ERR=-1,     //return error
	CLB_NO_DATA=0,  //return no common load data
	CLB_EXIT_DSP_DATA=1,  //return exit common load data	
}CommonLoadBufferStatus_e;


typedef enum _FilterShape_e_ {
    ButterWorth =0,
    LinkWitz

}FilterShape_e;

typedef enum _FilterType_e_ {
    LowPass=0 ,
    HighPass
}FilterType_e;


typedef enum ZoneIndex_e 
{
 	ZONE1 = 0,
	ZONE2,
	ZONE3,
	ZONE4,
	ZONE5,
	ZONE6,
	ZONE7,
	ZONE8,
	MaxZoneNumber,
	PINK_NOISE=MaxZoneNumber,

	STEREO_ZONE1_5=ZONE1,
 	STEREO_ZONE2_6=ZONE2,
 	STEREO_ZONE3_7=ZONE3,
 	STEREO_ZONE4_8=ZONE4,
 	
}ZoneIndex  ;

typedef enum _Enable_e
{
	Enabled=1,
    Disabled=0,
}Enable_e;

typedef enum _Mode_e
{

	MONO_TYPE=1,
	STEREO_TYPE=2,
	
}Mode_e;




typedef enum _InputChannel_e 
{ 
	Analog1=0,
	Analog2,
	Analog3,
	Analog4,
	Analog5,
	Analog6,
	Analog7,
	Analog8,
	Digital9,
	Digital10,
	Digital11,
	Digital12,
	Digital13,
	Digital14,
	Digital15,
	Digital16, 
	MaxInputChannels,

	Stereo_Input_Channel_Analog_1_2=Analog1,
 	Stereo_Input_Channel_Analog_3_4=Analog3,
 	Stereo_Input_Channel_Analog_5_6=Analog5,
 	Stereo_Input_Channel_Analog_7_8=Analog7,

 	Stereo_Input_Channel_Digital_9_10=Digital9,
 	Stereo_Input_Channel_Digital_11_12=Digital11,
 	Stereo_Input_Channel_Digital_13_14=Digital13,
 	Stereo_Input_Channel_Digital_15_16=Digital15,
 	
}InputChannel_e;

typedef enum _OutputChannel_e_ 
{
	Output1=0, 
	Output2,
	Output3,
	Output4,
	Output5,
	Output6,
	Output7,
	Output8,
	PreOut9,
	PreOut10, 
	MaxOutputChannels,

    Stereo_Output_Channel_1_2=Output1,
 	Stereo_Output_Channel_3_4=Output3,
 	Stereo_Output_Channel_5_6=Output5,
 	Stereo_Output_Channel_7_8=Output7,
 	
}OutputChannel_e ;



typedef enum _HPLP_FilterShape_e_ 
{
	Butterworth=0, 
	Linkwitz_Riley,
}HPLP_FilterShape_e ;

typedef enum _EQ_Shape_e_ 
{
	Peaking=0,
	LowShelf,
	HighShelf,
	EQLowPass,
	EQHighPass 
}EQ_Shape_e;

typedef enum _EQs_e_ 
{ 
	EQ1=0,
	EQ2,
	EQ3,
	EQ4,
	EQ5,
}EQs_e ;

typedef enum _Order_e_ 
{ 
	SECOND_ORDER=2,
	FORETH_ORDER=4,
}Order_e ;

typedef enum _InputSel_e_ 
{ 
	INPUT_SEL_ANALOG1=(0x01UL<<0),
	INPUT_SEL_ANALOG2=(0x01UL<<1),
	INPUT_SEL_ANALOG3=(0x01UL<<2),
	INPUT_SEL_ANALOG4=(0x01UL<<3),
	INPUT_SEL_ANALOG5=(0x01UL<<4),
	INPUT_SEL_ANALOG6=(0x01UL<<5),
	INPUT_SEL_ANALOG7=(0x01UL<<6),
	INPUT_SEL_ANALOG8=(0x01UL<<7),
	INPUT_SEL_DIGITAL9=(0x01UL<<8),
	INPUT_SEL_DIGITAL10=(0x01UL<<9),
	INPUT_SEL_DIGITAL11=(0x01UL<<10),
	INPUT_SEL_DIGITAL12=(0x01UL<<11),
	INPUT_SEL_DIGITAL13=(0x01UL<<12),
	INPUT_SEL_DIGITAL14=(0x01UL<<13),
	INPUT_SEL_DIGITAL15=(0x01UL<<14),
	INPUT_SEL_DIGITAL16=(0x01UL<<15),
}InputSel_e ;

typedef enum _OutputSel_e_
{
	OUTPUT_SEL_CHANNEL1=(0x01UL<<0),
	OUTPUT_SEL_CHANNEL2=(0x01UL<<1),
	OUTPUT_SEL_CHANNEL3=(0x01UL<<2),
	OUTPUT_SEL_CHANNEL4=(0x01UL<<3),
	OUTPUT_SEL_CHANNEL5=(0x01UL<<4),
	OUTPUT_SEL_CHANNEL6=(0x01UL<<5),
	OUTPUT_SEL_CHANNEL7=(0x01UL<<6),
	OUTPUT_SEL_CHANNEL8=(0x01UL<<7),
	OUTPUT_SEL_CHANNEL9=(0x01UL<<8),
	OUTPUT_SEL_CHANNEL10=(0x01UL<<9),
}OutputSel_e;






