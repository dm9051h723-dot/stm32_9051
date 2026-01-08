#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "pinmap.h"
#include "gpio_api.h"
#include "spi_api.h"
//#include "spi_ex_api.h"

#include "NeonRTOS.h"

#include "SPI_Pin.h"
#include "SPI_Master_Clock.h"

#include "SPI_Master.h"

#define SPI_MASTER_MUTEX_ACCESS_TIMEOUT     500
#define SPI_MASTER_OP_TIMEOUT               3000

NeonRTOS_LockObj_t spi_master_access_mutex[hwSpi_Master_Index_MAX];
#define SPI_MASTER_MUTEX_LOCK(a, b)  if (NeonRTOS_LockObjLock(&spi_master_access_mutex[a], b)!=NeonRTOS_OK) {return hwSpi_Master_MutexTimeout;}
#define SPI_MASTER_MUTEX_UNLOCK(a)   NeonRTOS_LockObjUnlock(&spi_master_access_mutex[a]);

static spi_t spi_master[hwSpi_Master_Index_MAX];

static bool Spi_Master_Init_Status[hwSpi_Master_Index_MAX] = {false};

hwSpi_Master_OpResult SPI_Master_Init(hwSpi_Master_Index index, uint32_t clock_rate_hz, hwSpi_Master_OpMode opMode)
{
        if(opMode>=hwSpi_Master_OpMode_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }

        if(Spi_Master_Init_Status[index]==true)
        {
                return hwSpi_Master_OK;
        }

        switch(index)
        {
#ifdef SPI0_MASTER_MAX_CLK_FREQ
        case hwSpi_Master_Index_0:
            if(clock_rate_hz>SPI0_MASTER_MAX_CLK_FREQ)
            {
                  return hwSpi_Master_InvalidParameter;
            }
            break;
#endif //SPI0_MASTER_MAX_CLK_FREQ
#ifdef SPI1_MASTER_MAX_CLK_FREQ
        case hwSpi_Master_Index_1:
            if(clock_rate_hz>SPI1_MASTER_MAX_CLK_FREQ)
            {
                  return hwSpi_Master_InvalidParameter;
            }
            break;
#endif //SPI1_MASTER_MAX_CLK_FREQ
        }

	NeonRTOS_LockObjCreate(&spi_master_access_mutex[index]); // initialize mutex to 0 - binary semaphore
	if (spi_master_access_mutex[index] == NULL)
	{
		return hwSpi_Master_MemoryError;
	}
	NeonRTOS_LockObjUnlock(&spi_master_access_mutex[index]);

        spi_init(&spi_master[index], GPIO_Map_Soc_Pin(SPI_MOSI_Pins[index]), GPIO_Map_Soc_Pin(SPI_MISO_Pins[index]), GPIO_Map_Soc_Pin(SPI_SCLK_Pins[index]), GPIO_Map_Soc_Pin(SPI_CS_Pins[index]));
        
        spi_frequency(&spi_master[index], clock_rate_hz);
        spi_format(&spi_master[index], 8, opMode, 0);
        
        Spi_Master_Init_Status[index] = true;

        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Master_DeInit(hwSpi_Master_Index index)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }

        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_OK;
        }

        spi_free(&spi_master[index]);

        if (spi_master_access_mutex[index] != NULL)
        {
                NeonRTOS_LockObjDelete(&spi_master_access_mutex[index]);
                spi_master_access_mutex[index] = NULL;
        }

        Spi_Master_Init_Status[index] = false;

        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Change_Frequency(hwSpi_Master_Index index, uint32_t clock_rate_hz)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }

        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }

        switch(index)
        {
#ifdef SPI0_MASTER_MAX_CLK_FREQ
        case hwSpi_Master_Index_0:
            if(clock_rate_hz>SPI0_MASTER_MAX_CLK_FREQ)
            {
                  return hwSpi_Master_InvalidParameter;
            }
            break;
#endif //SPI0_MASTER_MAX_CLK_FREQ
#ifdef SPI1_MASTER_MAX_CLK_FREQ
        case hwSpi_Master_Index_1:
            if(clock_rate_hz>SPI1_MASTER_MAX_CLK_FREQ)
            {
                  return hwSpi_Master_InvalidParameter;
            }
            break;
#endif //SPI1_MASTER_MAX_CLK_FREQ
        }
        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        spi_frequency(&spi_master[index], clock_rate_hz);
        
        SPI_MASTER_MUTEX_UNLOCK(index);
        
        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Change_Mode(hwSpi_Master_Index index, hwSpi_Master_OpMode opMode)
{
        if(opMode>=hwSpi_Master_OpMode_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }

        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }

        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        hwSpi_Master_OpResult op_status = hwSpi_Master_Unsupport;
        
        spi_format(&spi_master[index], 8, opMode, 0);
        
        SPI_MASTER_MUTEX_UNLOCK(index);
        
        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Master_WriteByte(hwSpi_Master_Index index, uint8_t dat)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }

        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        spi_master_write(&spi_master[index], dat);
        
        SPI_MASTER_MUTEX_UNLOCK(index);

        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Master_ReadByte(hwSpi_Master_Index index, uint8_t* dat)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(dat==NULL)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }
        
        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        *dat = spi_master_write(&spi_master[index], 0);

        SPI_MASTER_MUTEX_UNLOCK(index);
        
        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Master_TransferByte(hwSpi_Master_Index index, uint8_t wr_dat, uint8_t* rd_dat)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(rd_dat==NULL)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }

        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        *rd_dat = spi_master_write(&spi_master[index], wr_dat);

        SPI_MASTER_MUTEX_UNLOCK(index);

        return hwSpi_Master_OK;
}

hwSpi_Master_OpResult SPI_Master_DummyByte(hwSpi_Master_Index index)
{
        if(index>=hwSpi_Master_Index_MAX)
        {
              return hwSpi_Master_InvalidParameter;
        }
        
        if(Spi_Master_Init_Status[index]==false)
        {
                return hwSpi_Master_NotInit;
        }
        
        SPI_MASTER_MUTEX_LOCK(index, SPI_MASTER_MUTEX_ACCESS_TIMEOUT);

        spi_master_write(&spi_master[index], 0);

        SPI_MASTER_MUTEX_UNLOCK(index);

        return hwSpi_Master_OK;
}
