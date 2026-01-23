
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

#include "stm32h7xx.h"
#include "stm32h7xx_hal_dma.h"
#include "stm32h7xx_hal_uart.h"
#include "stm32h7xx_hal_spi.h"

#include "DMA.h"

#include "NeonRTOS.h"

#define DMA_IRQ_NVIC_PRIORITY 5
#define DMA_IRQ_NVIC_SUB_PRIORITY 0

#define DMA_WAIT_ALLOCATED_TIMEOUT  1000
#define DMA_WAIT_TRANSFER_TIMEOUT   1000

#define DMA_MUTEX_LOCK(a, b)        if (NeonRTOS_LockObjLock(&DMA_Access_Mutex[a], b)!=NeonRTOS_OK) {return hwDMA_MutexTimeout;}
#define DMA_MUTEX_UNLOCK(a)         NeonRTOS_LockObjUnlock(&DMA_Access_Mutex[a]);

#define BDMA_CHANNEL_START    hwDMA_Index_16
#define BDMA_CHANNEL_END      hwDMA_Index_23

static NeonRTOS_LockObj_t DMA_Access_Mutex[hwDMA_Index_MAX] = {NULL};
static DMA_HandleTypeDef g_dma[hwDMA_Index_MAX];
static bool DMA_Channel_Init_Status[hwDMA_Index_MAX] = {false};
static hwDMA_Peripheral_Direction DMA_Channel_Direction[hwDMA_Index_MAX];

static DMA_HandleTypeDef g_dma[hwDMA_Index_MAX];

static DMA_TypeDef * DMA_Map_Soc_Base(hwDMA_Index index)
{
    switch(index)
    {
        case hwDMA_Index_0:
        case hwDMA_Index_1:
        case hwDMA_Index_2:
        case hwDMA_Index_3:
        case hwDMA_Index_4:
        case hwDMA_Index_5:
        case hwDMA_Index_6:
        case hwDMA_Index_7:
                return DMA1;
        case hwDMA_Index_8:
        case hwDMA_Index_9:
        case hwDMA_Index_10:
        case hwDMA_Index_11:
        case hwDMA_Index_12:
        case hwDMA_Index_13:
        case hwDMA_Index_14:
        case hwDMA_Index_15:
                return DMA2;
        default:
                break;
    }
    return NULL;
}

static BDMA_TypeDef * BDMA_Map_Soc_Base(hwDMA_Index index)
{
    switch(index)
    {
        case hwDMA_Index_16:
        case hwDMA_Index_17:
        case hwDMA_Index_18:
        case hwDMA_Index_19:
        case hwDMA_Index_20:
        case hwDMA_Index_21:
        case hwDMA_Index_22:
        case hwDMA_Index_23:
                return BDMA;
        default:
                break;
    }
    return NULL;
}

static DMA_Stream_TypeDef * DMA_Map_Soc_Stream_Base(hwDMA_Index index)
{
    switch(index)
    {
        case hwDMA_Index_0: return DMA1_Stream0;
        case hwDMA_Index_1: return DMA1_Stream1;
        case hwDMA_Index_2: return DMA1_Stream2;
        case hwDMA_Index_3: return DMA1_Stream3;
        case hwDMA_Index_4: return DMA1_Stream4;
        case hwDMA_Index_5: return DMA1_Stream5;
        case hwDMA_Index_6: return DMA1_Stream6;
        case hwDMA_Index_7: return DMA1_Stream7;
        case hwDMA_Index_8: return DMA2_Stream0;
        case hwDMA_Index_9: return DMA2_Stream1;
        case hwDMA_Index_10: return DMA2_Stream2;
        case hwDMA_Index_11: return DMA2_Stream3;
        case hwDMA_Index_12: return DMA2_Stream4;
        case hwDMA_Index_13: return DMA2_Stream5;
        case hwDMA_Index_14: return DMA2_Stream6;
        case hwDMA_Index_15: return DMA2_Stream7;
        default: break;
    }
    return NULL;
}

static BDMA_Channel_TypeDef * BDMA_Map_Soc_Channel_Base(hwDMA_Index index)
{
    switch(index)
    {
        case hwDMA_Index_16: return BDMA_Channel0;
        case hwDMA_Index_17: return BDMA_Channel1;
        case hwDMA_Index_18: return BDMA_Channel2;
        case hwDMA_Index_19: return BDMA_Channel3;
        case hwDMA_Index_20: return BDMA_Channel4;
        case hwDMA_Index_21: return BDMA_Channel5;
        case hwDMA_Index_22: return BDMA_Channel6;
        case hwDMA_Index_23: return BDMA_Channel7;
        default: break;
    }
    return NULL;
}

static void DMA_IRQ_Handler(hwDMA_Index index)
{
        if(index>=hwDMA_Index_MAX)
        {
                return;
        }

        HAL_DMA_IRQHandler(&g_dma[index]);
}

void DMA1_Stream0_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_0); }
void DMA1_Stream1_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_1); }
void DMA1_Stream2_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_2); }
void DMA1_Stream3_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_3); }
void DMA1_Stream4_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_4); }
void DMA1_Stream5_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_5); }
void DMA1_Stream6_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_6); }
void DMA1_Stream7_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_7); }

void DMA2_Stream0_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_8); }
void DMA2_Stream1_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_9); }
void DMA2_Stream2_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_10); }
void DMA2_Stream3_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_11); }
void DMA2_Stream4_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_12); }
void DMA2_Stream5_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_13); }
void DMA2_Stream6_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_14); }
void DMA2_Stream7_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_15); }

void BDMA_Channel0_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_16); }
void BDMA_Channel1_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_17); }
void BDMA_Channel2_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_18); }
void BDMA_Channel3_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_19); }
void BDMA_Channel4_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_20); }
void BDMA_Channel5_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_21); }
void BDMA_Channel6_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_22); }
void BDMA_Channel7_IRQHandler(void){ DMA_IRQ_Handler(hwDMA_Index_23); }

hwDMA_OpResult DMA_Channel_Init(hwDMA_Index channel)
{
        if(channel>=hwDMA_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(DMA_Channel_Init_Status[channel]==true)
        {
                return hwDMA_OK;
        }

        if(NeonRTOS_LockObjCreate(&DMA_Access_Mutex[channel])!=NeonRTOS_OK)
        {
                return hwDMA_MemoryError; 
        }
        NeonRTOS_LockObjUnlock(&DMA_Access_Mutex[channel]);

        switch(channel)
        {
                case hwDMA_Index_0:
                case hwDMA_Index_1:
                case hwDMA_Index_2:
                case hwDMA_Index_3:
                case hwDMA_Index_4:
                case hwDMA_Index_5:
                case hwDMA_Index_6:
                case hwDMA_Index_7:
                        __HAL_RCC_DMA1_CLK_ENABLE();
                        break;
                case hwDMA_Index_8:
                case hwDMA_Index_9:
                case hwDMA_Index_10:
                case hwDMA_Index_11:
                case hwDMA_Index_12:
                case hwDMA_Index_13:
                case hwDMA_Index_14:
                case hwDMA_Index_15:
                        __HAL_RCC_DMA2_CLK_ENABLE();
                        break;
                case hwDMA_Index_16:
                case hwDMA_Index_17:
                case hwDMA_Index_18:
                case hwDMA_Index_19:
                case hwDMA_Index_20:
                case hwDMA_Index_21:
                case hwDMA_Index_22:
                case hwDMA_Index_23:
                        __HAL_RCC_BDMA_CLK_ENABLE();
                        break;
        }

        switch(channel)
        {
                case hwDMA_Index_0:
                        HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
                        break;
                case hwDMA_Index_1:
                        HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);
                        break;
                case hwDMA_Index_2:
                        HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);
                        break;
                case hwDMA_Index_3:
                        HAL_NVIC_SetPriority(DMA1_Stream3_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream3_IRQn);
                        break;
                case hwDMA_Index_4:
                        HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);
                        break;
                case hwDMA_Index_5:
                        HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
                        break;
                case hwDMA_Index_6:
                        HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);
                        break;
                case hwDMA_Index_7:
                        HAL_NVIC_SetPriority(DMA1_Stream7_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA1_Stream7_IRQn);
                        break;
                case hwDMA_Index_8:
                        HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
                        break;
                case hwDMA_Index_9:
                        HAL_NVIC_SetPriority(DMA2_Stream1_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream1_IRQn);
                        break;
                case hwDMA_Index_10:
                        HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
                        break;
                case hwDMA_Index_11:
                        HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream3_IRQn);
                        break;
                case hwDMA_Index_12:
                        HAL_NVIC_SetPriority(DMA2_Stream4_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream4_IRQn);
                        break;
                case hwDMA_Index_13:
                        HAL_NVIC_SetPriority(DMA2_Stream5_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream5_IRQn);
                        break;
                case hwDMA_Index_14:
                        HAL_NVIC_SetPriority(DMA2_Stream6_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream6_IRQn);
                        break;
                case hwDMA_Index_15:
                        HAL_NVIC_SetPriority(DMA2_Stream7_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(DMA2_Stream7_IRQn);
                        break;
                case hwDMA_Index_16:
                        HAL_NVIC_SetPriority(BDMA_Channel0_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel0_IRQn);
                        break;
                case hwDMA_Index_17:
                        HAL_NVIC_SetPriority(BDMA_Channel1_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel1_IRQn);
                        break;
                case hwDMA_Index_18:
                        HAL_NVIC_SetPriority(BDMA_Channel2_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel2_IRQn);
                        break;
                case hwDMA_Index_19:
                        HAL_NVIC_SetPriority(BDMA_Channel3_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel3_IRQn);
                        break;
                case hwDMA_Index_20:
                        HAL_NVIC_SetPriority(BDMA_Channel4_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel4_IRQn);
                        break;
                case hwDMA_Index_21:
                        HAL_NVIC_SetPriority(BDMA_Channel5_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel5_IRQn);
                        break;
                case hwDMA_Index_22:
                        HAL_NVIC_SetPriority(BDMA_Channel6_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel6_IRQn);
                        break;
                case hwDMA_Index_23:
                        HAL_NVIC_SetPriority(BDMA_Channel7_IRQn, DMA_IRQ_NVIC_PRIORITY, DMA_IRQ_NVIC_SUB_PRIORITY);
                        HAL_NVIC_EnableIRQ(BDMA_Channel7_IRQn);
                        break;
        }

        DMA_Channel_Init_Status[channel] = true;

        return hwDMA_OK;
}

hwDMA_OpResult DMA_Channel_DeInit(hwDMA_Index channel)
{
        if(channel>=hwDMA_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(DMA_Channel_Init_Status[channel]==false)
        {
                return hwDMA_OK;
        }

        HAL_DMA_DeInit(&g_dma[channel]);

        switch(channel)
        {
                case hwDMA_Index_0:
                        HAL_NVIC_DisableIRQ(DMA1_Stream0_IRQn);
                        break;
                case hwDMA_Index_1:
                        HAL_NVIC_DisableIRQ(DMA1_Stream1_IRQn);
                        break;
                case hwDMA_Index_2:
                        HAL_NVIC_DisableIRQ(DMA1_Stream2_IRQn);
                        break;
                case hwDMA_Index_3:
                        HAL_NVIC_DisableIRQ(DMA1_Stream3_IRQn);
                        break;
                case hwDMA_Index_4:
                        HAL_NVIC_DisableIRQ(DMA1_Stream4_IRQn);
                        break;
                case hwDMA_Index_5:
                        HAL_NVIC_DisableIRQ(DMA1_Stream5_IRQn);
                        break;
                case hwDMA_Index_6:
                        HAL_NVIC_DisableIRQ(DMA1_Stream6_IRQn);
                        break;
                case hwDMA_Index_7:
                        HAL_NVIC_DisableIRQ(DMA1_Stream7_IRQn);
                        break;
                case hwDMA_Index_8:
                        HAL_NVIC_DisableIRQ(DMA2_Stream0_IRQn);
                        break;
                case hwDMA_Index_9:
                        HAL_NVIC_DisableIRQ(DMA2_Stream1_IRQn);
                        break;
                case hwDMA_Index_10:
                        HAL_NVIC_DisableIRQ(DMA2_Stream2_IRQn);
                        break;
                case hwDMA_Index_11:
                        HAL_NVIC_DisableIRQ(DMA2_Stream3_IRQn);
                        break;
                case hwDMA_Index_12:
                        HAL_NVIC_DisableIRQ(DMA2_Stream4_IRQn);
                        break;
                case hwDMA_Index_13:
                        HAL_NVIC_DisableIRQ(DMA2_Stream5_IRQn);
                        break;
                case hwDMA_Index_14:
                        HAL_NVIC_DisableIRQ(DMA2_Stream6_IRQn);
                        break;
                case hwDMA_Index_15:
                        HAL_NVIC_DisableIRQ(DMA2_Stream7_IRQn);
                        break;
                case hwDMA_Index_16:
                        HAL_NVIC_DisableIRQ(BDMA_Channel0_IRQn);
                        break;
                case hwDMA_Index_17:
                        HAL_NVIC_DisableIRQ(BDMA_Channel1_IRQn);
                        break;
                case hwDMA_Index_18:
                        HAL_NVIC_DisableIRQ(BDMA_Channel2_IRQn);
                        break;
                case hwDMA_Index_19:
                        HAL_NVIC_DisableIRQ(BDMA_Channel3_IRQn);
                        break;
                case hwDMA_Index_20:
                        HAL_NVIC_DisableIRQ(BDMA_Channel4_IRQn);
                        break;
                case hwDMA_Index_21:
                        HAL_NVIC_DisableIRQ(BDMA_Channel5_IRQn);
                        break;
                case hwDMA_Index_22:
                        HAL_NVIC_DisableIRQ(BDMA_Channel6_IRQn);
                        break;
                case hwDMA_Index_23:
                        HAL_NVIC_DisableIRQ(BDMA_Channel7_IRQn);
                        break;
        }

        NeonRTOS_LockObjDelete(&DMA_Access_Mutex[channel]);

        return hwDMA_OK;
}

hwDMA_OpResult DMA_Config_SPI(hwDMA_Index channel, hwDMA_Peripheral_Direction dir, hwSPI_Index index)
{
        if(dir>=hwDMA_Peripheral_Direction_MAX || index>=hwSPI_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(channel>=hwDMA_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(index>=hwSPI_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(DMA_Channel_Init_Status[channel]==false)
        {
                return hwDMA_NotInit;
        }

        DMA_Stream_TypeDef* dma_soc_stream_base = NULL;
        DMA_Stream_TypeDef* bdma_soc_channel_base = NULL;

        if(channel<BDMA_CHANNEL_START)
        {
                dma_soc_stream_base = DMA_Map_Soc_Stream_Base(channel);
                if(dma_soc_stream_base==NULL)
                {
                        return hwDMA_InvalidParameter;
                }
                g_dma[channel].Instance = dma_soc_stream_base;
        }
        else if(channel>=BDMA_CHANNEL_START && channel<=BDMA_CHANNEL_END)
        {
                bdma_soc_channel_base = BDMA_Map_Soc_Channel_Base(channel);
                if(bdma_soc_channel_base==NULL)
                {
                        return hwDMA_InvalidParameter;
                }
                g_dma[channel].Instance = bdma_soc_channel_base;
        }

        if(dma_soc_stream_base==NULL && bdma_soc_channel_base==NULL)
        {
                return hwDMA_InvalidParameter;
        }

        g_dma[channel].Init.FIFOMode            = DMA_FIFOMODE_ENABLE;
        g_dma[channel].Init.FIFOThreshold       = DMA_FIFO_THRESHOLD_FULL;
        g_dma[channel].Init.MemBurst            = DMA_MBURST_SINGLE;
        g_dma[channel].Init.PeriphBurst         = DMA_PBURST_SINGLE;
        switch(dir)
        {
                case hwDMA_Peripheral_Direction_TX:
                        g_dma[channel].Init.Direction = DMA_MEMORY_TO_PERIPH;
                        switch(index)
                        {
                                case hwSPI_Index_0:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI1_TX;
                                        break;
                                case hwSPI_Index_1:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI2_TX;
                                        break;
                                case hwSPI_Index_2:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI3_TX;
                                        break;
                                case hwSPI_Index_3:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI4_TX;
                                        break;
                                case hwSPI_Index_4:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI5_TX;
                                        break;
                                case hwSPI_Index_5:
                                        g_dma[channel].Init.Request   = BDMA_REQUEST_SPI6_TX;
                                        break;
                        }
                        break;
                case hwDMA_Peripheral_Direction_RX:
                        g_dma[channel].Init.Direction = DMA_PERIPH_TO_MEMORY;
                        switch(index)
                        {
                                case hwSPI_Index_0:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI1_RX;
                                        break;
                                case hwSPI_Index_1:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI2_RX;
                                        break;
                                case hwSPI_Index_2:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI3_RX;
                                        break;
                                case hwSPI_Index_3:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI4_RX;
                                        break;
                                case hwSPI_Index_4:
                                        g_dma[channel].Init.Request   = DMA_REQUEST_SPI5_RX;
                                        break;
                                case hwSPI_Index_5:
                                        g_dma[channel].Init.Request   = BDMA_REQUEST_SPI6_RX;
                                        break;
                        }
                        break;
        }
        g_dma[channel].Init.PeriphInc           = DMA_PINC_DISABLE;
        g_dma[channel].Init.MemInc              = DMA_MINC_ENABLE;
        g_dma[channel].Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
        g_dma[channel].Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
        g_dma[channel].Init.Mode                = DMA_NORMAL;
        g_dma[channel].Init.Priority            = DMA_PRIORITY_HIGH;
        HAL_DMA_Init(&g_dma[channel]);

        switch(dir)
        {
                case hwDMA_Peripheral_Direction_TX:
                        __HAL_LINKDMA(&g_spi[index], hdmatx, g_dma[channel]);
                        break;
                case hwDMA_Peripheral_Direction_RX:
                        __HAL_LINKDMA(&g_spi[index], hdmarx, g_dma[channel]);
                        break;
        }

        DMA_Channel_Direction[channel] = dir;

        return hwDMA_OK;
}

hwDMA_OpResult DMA_Transfer_SPI(hwDMA_Index channel, hwSPI_Index index, uint8_t* buf, size_t len)
{
        if(DMA_Channel_Direction[channel]>=hwDMA_Peripheral_Direction_MAX || index>=hwSPI_Index_MAX || buf==NULL)
        {
                return hwDMA_InvalidParameter;
        }

        if(channel>=hwDMA_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(index>=hwSPI_Index_MAX)
        {
                return hwDMA_InvalidParameter;
        }

        if(DMA_Channel_Init_Status[channel]==false)
        {
                return hwDMA_NotInit;
        }

        hwDMA_OpResult op_status = hwDMA_OK;
        
        DMA_MUTEX_LOCK(channel, DMA_WAIT_ALLOCATED_TIMEOUT);

        switch(DMA_Channel_Direction[channel])
        {
                case hwDMA_Peripheral_Direction_TX:
                        SCB_CleanDCache_by_Addr((uint32_t *)buf, len);
                        HAL_SPI_Transmit_DMA(&g_spi[index], buf, len);
                        break;
                case hwDMA_Peripheral_Direction_RX:
                        SCB_InvalidateDCache_by_Addr((uint32_t *)buf, len);
                        HAL_SPI_Receive_DMA(&g_spi[index], buf, len);
                        break;
        }

        while (HAL_SPI_GetState(&g_spi[index]) != HAL_SPI_STATE_READY) { }
        
        HAL_SPI_DMAStop(&g_spi[index]);

        DMA_MUTEX_UNLOCK(channel);
        
        return op_status;
}
