
#ifndef SPI_MASTER_H
#define SPI_MASTER_H

#include "SPI_Index.h"
#include "SPI_Master_Clock.h"

#ifdef	__cplusplus
extern "C" {
#endif

typedef enum hwSpi_Master_OpMode_t
{
  hwSpi_Master_OpMode_Polarity0_Phase0 = 0,
  hwSpi_Master_OpMode_Polarity0_Phase1 = 1,
  hwSpi_Master_OpMode_Polarity1_Phase0 = 2,
  hwSpi_Master_OpMode_Polarity1_Phase1 = 3,
  hwSpi_Master_OpMode_MAX = 4,
}hwSpi_Master_OpMode;
typedef enum hwSpi_Master_OpResult_t
{
  hwSpi_Master_OK = 0,
  hwSpi_Master_NotInit = -1,
  hwSpi_Master_InvalidParameter = -2,
  hwSpi_Master_MemoryError = -3,
  hwSpi_Master_MutexTimeout = -4,
  hwSpi_Master_SlaveTimeout = -5,
  hwSpi_Master_Unsupport = -6,
}hwSpi_Master_OpResult;

hwSpi_Master_OpResult SPI_Master_DummyByte(hwSpi_Master_Index index);
hwSpi_Master_OpResult SPI_Master_WriteByte(hwSpi_Master_Index index, uint8_t dat);
hwSpi_Master_OpResult SPI_Master_ReadByte(hwSpi_Master_Index index, uint8_t* dat);
hwSpi_Master_OpResult SPI_Master_TransferByte(hwSpi_Master_Index index, uint8_t wr_dat, uint8_t* rd_dat);
hwSpi_Master_OpResult SPI_Master_Init(hwSpi_Master_Index index, uint32_t clock_rate_hz, hwSpi_Master_OpMode opMode);
hwSpi_Master_OpResult SPI_Master_DeInit(hwSpi_Master_Index index);
hwSpi_Master_OpResult SPI_Change_Frequency(hwSpi_Master_Index index, uint32_t clock_rate_hz);
hwSpi_Master_OpResult SPI_Change_Mode(hwSpi_Master_Index index, hwSpi_Master_OpMode opMode);

#ifdef  __cplusplus
}
#endif // __cplusplus

#endif //SPI_MASTER_H