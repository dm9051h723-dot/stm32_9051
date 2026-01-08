#include "System.h"

__weak void CommonDspJob(void);

CommonLoadBufferStatus_e CheckCommonLoadDspBuffer(void);

CommonLoadBufferStatus_e GetCommonLoadDspBuffer(unsigned char *pWriteDspBuffer,unsigned int WriteDspBufferLen,unsigned char *pPacketLen);


int SetInputChannel(InputChannel_e Channel,Mode_e Mode,double TrimdB , Enable_e Enabled );

int SetZone(ZoneIndex Zone,unsigned char Mode, unsigned char Volume,Enable_e Enabled,InputSel_e InputSels,OutputSel_e OutputSels) ;


int SetOutputPinkNoise(OutputChannel_e Channel,Mode_e Mode,Enable_e Enabled );
int SetOutputPolarity(OutputChannel_e Channel,Mode_e Mode,unsigned char Polarity ) ;
int SetOutputLimiter(OutputChannel_e Channel,Mode_e Mode,Enable_e Enabled , double LimiterdB );
int SetOutputDelay(OutputChannel_e Channel,Mode_e Mode , unsigned char Delay ) ;
int SetOutputTrim(OutputChannel_e Channel,Mode_e Mode , double Trim ) ;
int SetOutputHighPass(OutputChannel_e Channel, Enable_e Enabled ,Mode_e Mode , double Freq , Order_e Order , HPLP_FilterShape_e Shape) ;
int SetOutputLowPass(OutputChannel_e Channel, Enable_e Enabled ,Mode_e Mode , double Freq , Order_e Order , HPLP_FilterShape_e Shape) ;
int SetOutputEQ(OutputChannel_e Channel, Enable_e Enabled ,Mode_e Mode , EQs_e eq,EQ_Shape_e Type,double Freq , double Gain, double Q ) ;

int SetOutputEnable(OutputChannel_e Channel, Enable_e enabled ,Mode_e Mode ) ;

int JobPer20ms();

int DspPowerOnInit(void);
int DspPowerOffProcess(void) ;
