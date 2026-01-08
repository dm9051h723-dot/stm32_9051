
#ifndef SPI_MASTER_INDEX_H
#define SPI_MASTER_INDEX_H

#define SPI_DEFAULT_INDEX

#ifdef DEVICE_RTL8710AF
#undef SPI_DEFAULT_INDEX
typedef enum hwSpi_Master_Index_t
{
  hwSpi_Master_Index_0 = 0,
  hwSpi_Master_Index_MAX,
}hwSpi_Master_Index;
#endif //DEVICE_RTL8710AF

#ifdef DEVICE_RTL8195AM
#undef SPI_DEFAULT_INDEX
typedef enum hwSpi_Master_Index_t
{
  hwSpi_Master_Index_0 = 0,
  hwSpi_Master_Index_1,
  hwSpi_Master_Index_MAX,
}hwSpi_Master_Index;
#endif //DEVICE_RTL8195AM

#ifdef STM32F207xx
#undef SPI_DEFAULT_INDEX
typedef enum hwSpi_Master_Index_t
{
  hwSpi_Master_Index_0 = 0,
  hwSpi_Master_Index_1,
  hwSpi_Master_Index_2,
  hwSpi_Master_Index_MAX,
}hwSpi_Master_Index;
#endif //STM32F207xx

#ifdef STM32H723xx
#undef SPI_DEFAULT_INDEX
typedef enum hwSpi_Master_Index_t
{
  hwSpi_Master_Index_0 = 0,
  hwSpi_Master_Index_1,
  hwSpi_Master_Index_2,
  hwSpi_Master_Index_3,
  hwSpi_Master_Index_4,
  hwSpi_Master_Index_5,
  hwSpi_Master_Index_MAX,
}hwSpi_Master_Index;
#endif //STM32H723xx

#ifdef SPI_DEFAULT_INDEX
typedef enum hwSpi_Master_Index_t
{
  hwSpi_Master_Index_0 = 0,
  hwSpi_Master_Index_MAX = 1,
}hwSpi_Master_Index;
#endif //SPI_DEFAULT_INDEX

#endif //SPI_MASTER_INDEX_H