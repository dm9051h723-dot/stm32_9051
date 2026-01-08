/******************************************************************************
 Copyright (c) 2025 weichih
 All rights reserved.

 [Module Name]: Delay.c
 [Date]:        14-July-2017
 [Comment]:
   Delay function.
 [Reversion History]:
*******************************************************************************/
#define _DELAY_C_
/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "stm32h7xx_hal.h"
#include "stm32h7xx.h"
#include "stm32h7xx_hal_conf.h"
#include "delay.h"  //weichih100310 add Hi Pro config head file



void Delay_Ms( u16 time )
{
	HAL_Delay(time);
}

void Delay_us(u16 cnt)
{
	if(!cnt) return;
	
    do
	{
      DelayLoop(SystemCoreClock/1000000);   
 	}while( --cnt );
}



void DelayLoop(u32 nCount)
{
  for(; nCount != 0; nCount--){__NOP();};
}


void Delay_NMS(u16 Delay_Times)
{
	 HAL_Delay(Delay_Times);
}



