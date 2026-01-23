
#ifndef DMA_H
#define DMA_H

#include "DMA_Index.h"

#include "UART/UART.h"
//#include "I2C/I2C_Master.h"
#include "SPI/SPI_Master.h"

typedef enum hwDMA_Peripheral_Direction_t
{
  hwDMA_Peripheral_Direction_RX = 0,
  hwDMA_Peripheral_Direction_TX,
  hwDMA_Peripheral_Direction_MAX
}hwDMA_Peripheral_Direction;

typedef enum hwDMA_OpMode_t
{
  hwDMA_Mode_NotInit = -1,
  hwDMA_Mode_Idle = 0,
  hwDMA_Mode_OneShout = 1,
  hwDMA_Mode_Period = 2,
}hwDMA_OpMode_t;

typedef enum hwDMA_OpResult_t
{
  hwDMA_OK = 0,
  hwDMA_NotInit = -1,
  hwDMA_InvalidParameter = -2,
  hwDMA_MemoryError = -3,
  hwDMA_MutexTimeout = -4,
  hwDMA_XferTimeout = -5,
  hwDMA_Unsupport = -6,
}hwDMA_OpResult;

hwDMA_OpResult DMA_Channel_Init(hwDMA_Index channel);
hwDMA_OpResult DMA_Channel_DeInit(hwDMA_Index channel);

hwDMA_OpResult DMA_Config_SPI(hwDMA_Index channel, hwDMA_Peripheral_Direction dir, hwSPI_Index index);
hwDMA_OpResult DMA_Transfer_SPI(hwDMA_Index channel, hwSPI_Index index, uint8_t* buf, size_t len);

#endif //DMA_H