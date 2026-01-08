/******************************************************************************
 Copyright (c) 2025  weichih
 All rights reserved.

 [Module Name]: ADAU1467.h
 [Date]:        14-July-2025
 [Comment]:
   ADAU1467 function.
 [Reversion History]:
*******************************************************************************/
/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx.h"

#ifndef __ADAU1467_H__
#define __ADAU1467_H__

	#ifdef _ADAU1467_C_
		#define _ADAU1467_EXEC_
	#else
		#define _ADAU1467_EXEC_  extern
	#endif


_ADAU1467_EXEC_ void ADAU1467_VolumeTask(void);


#endif

