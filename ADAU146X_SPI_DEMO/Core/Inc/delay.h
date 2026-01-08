
/******************************************************************************
 Copyright (c) 2025  weichih
 All rights reserved.

 [Module Name]: Delay.h
 [Date]:        14-July-2025
 [Comment]:
   Delay function.
 [Reversion History]:
*******************************************************************************/
/* Includes ------------------------------------------------------------------*/


#ifndef __DELAY_H__
#define __DELAY_H__

	#ifdef _DELAY_C_
		#define _DELAY_EXEC_
	#else
		#define _DELAY_EXEC_  extern
	#endif

_DELAY_EXEC_ void Delay_Ms(u16 time);
_DELAY_EXEC_ void Delay_us(u16 cnt);
_DELAY_EXEC_ void DelayLoop(u32 nCount);
_DELAY_EXEC_ void Delay_NMS(u16 Delay_Times);


#endif   /*!__DELAY_H__ */


