
#ifndef SPI_MASTER_PIN_STM32H7xx_H
#define SPI_MASTER_PIN_STM32H7xx_H

#include "SPI/SPI_Index.h"

#include "GPIO/GPIO.h"

#if defined(CONFIG_SPI0_MASTER_MOSI_ALT0)
#define SPI0_MASTER_MOSI		           hwGPIO_Pin_B5
#define SPI0_MASTER_MOSI_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI0_MASTER_MOSI_ALT1)
#define SPI0_MASTER_MOSI		           hwGPIO_Pin_D7
#define SPI0_MASTER_MOSI_AF                GPIO_AF5_SPI1
#else
#define SPI0_MASTER_MOSI		           hwGPIO_Pin_A7
#define SPI0_MASTER_MOSI_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI0_MASTER_MISO_ALT0)
#define SPI0_MASTER_MISO		           hwGPIO_Pin_B4
#define SPI0_MASTER_MISO_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI0_MASTER_MISO_ALT1)
#define SPI0_MASTER_MISO		           hwGPIO_Pin_G9
#define SPI0_MASTER_MISO_AF                GPIO_AF5_SPI1
#else
#define SPI0_MASTER_MISO		           hwGPIO_Pin_A6
#define SPI0_MASTER_MISO_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI0_MASTER_SCLK_ALT0)
#define SPI0_MASTER_SCLK		           hwGPIO_Pin_B3
#define SPI0_MASTER_SCLK_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI0_MASTER_SCLK_ALT1)
#define SPI0_MASTER_SCLK		           hwGPIO_Pin_G11
#define SPI0_MASTER_SCLK_AF                GPIO_AF5_SPI1
#else
#define SPI0_MASTER_SCLK		           hwGPIO_Pin_A5
#define SPI0_MASTER_SCLK_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI0_MASTER_CS_ALT0)
#define SPI0_MASTER_CS		               hwGPIO_Pin_A15
#define SPI0_MASTER_CS_AF                  GPIO_AF5_SPI1
#elif defined(CONFIG_SPI0_MASTER_CS_ALT1)
#define SPI0_MASTER_CS		               hwGPIO_Pin_G10
#define SPI0_MASTER_CS_AF                  GPIO_AF5_SPI1
#else
#define SPI0_MASTER_CS   		           hwGPIO_Pin_A4
#define SPI0_MASTER_CS_AF                  GPIO_AF5_SPI1
#endif

#if defined(CONFIG_SPI1_MASTER_MOSI_ALT)
#define SPI1_MASTER_MOSI		           hwGPIO_Pin_C1
#define SPI1_MASTER_MOSI_AF                GPIO_AF5_SPI1
#else
#define SPI1_MASTER_MOSI		           hwGPIO_Pin_B15
#define SPI1_MASTER_MOSI_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI1_MASTER_MOSI_ALT)
#define SPI1_MASTER_MOSI		           hwGPIO_Pin_C2
#define SPI1_MASTER_MOSI_AF                GPIO_AF5_SPI1
#else
#define SPI1_MASTER_MISO		           hwGPIO_Pin_B14
#define SPI1_MASTER_MISO_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI1_MASTER_SCLK_ALT0)
#define SPI1_MASTER_SCLK		           hwGPIO_Pin_A9
#define SPI1_MASTER_SCLK_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI1_MASTER_SCLK_ALT1)
#define SPI1_MASTER_SCLK		           hwGPIO_Pin_A12
#define SPI1_MASTER_SCLK_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI1_MASTER_SCLK_ALT2)
#define SPI1_MASTER_SCLK		           hwGPIO_Pin_B10
#define SPI1_MASTER_SCLK_AF                GPIO_AF5_SPI1
#elif defined(CONFIG_SPI1_MASTER_SCLK_ALT3)
#define SPI1_MASTER_SCLK		           hwGPIO_Pin_D3
#define SPI1_MASTER_SCLK_AF                GPIO_AF5_SPI1
#else
#define SPI1_MASTER_SCLK		           hwGPIO_Pin_B13
#define SPI1_MASTER_SCLK_AF                GPIO_AF5_SPI1
#endif
#if defined(CONFIG_SPI1_MASTER_CS_ALT0)
#define SPI1_MASTER_CS		               hwGPIO_Pin_A11
#define SPI1_MASTER_CS_AF                  GPIO_AF5_SPI1
#elif defined(CONFIG_SPI1_MASTER_CS_ALT1)
#define SPI1_MASTER_CS		               hwGPIO_Pin_B4
#define SPI1_MASTER_CS_AF                  GPIO_AF5_SPI1
#elif defined(CONFIG_SPI1_MASTER_CS_ALT2)
#define SPI1_MASTER_CS		               hwGPIO_Pin_B9
#define SPI1_MASTER_CS_AF                  GPIO_AF5_SPI1
#else
#define SPI1_MASTER_CS   		           hwGPIO_Pin_B12 
#define SPI1_MASTER_CS_AF                  GPIO_AF5_SPI1
#endif

#if defined(CONFIG_SPI2_MASTER_MOSI_ALT0)
#define SPI2_MASTER_MOSI		           hwGPIO_Pin_B2
#define SPI2_MASTER_MOSI_AF                GPIO_AF7_SPI2
#elif defined(CONFIG_SPI2_MASTER_SCLK_ALT1)
#define SPI2_MASTER_MOSI		           hwGPIO_Pin_B5
#define SPI2_MASTER_MOSI_AF                GPIO_AF7_SPI2
#elif defined(CONFIG_SPI2_MASTER_SCLK_ALT2)
#define SPI2_MASTER_MOSI		           hwGPIO_Pin_D6
#define SPI2_MASTER_MOSI_AF                GPIO_AF5_SPI2
#else
#define SPI2_MASTER_MOSI		           hwGPIO_Pin_C12
#define SPI2_MASTER_MOSI_AF                GPIO_AF6_SPI2
#endif
#if defined(CONFIG_SPI2_MASTER_MISO_ALT)
#define SPI2_MASTER_MISO		           hwGPIO_Pin_B4
#define SPI2_MASTER_MISO_AF                GPIO_AF6_SPI2
#else
#define SPI2_MASTER_MISO		           hwGPIO_Pin_C11
#define SPI2_MASTER_MISO_AF                GPIO_AF6_SPI2
#endif
#if defined(CONFIG_SPI2_MASTER_SCLK_ALT)
#define SPI2_MASTER_SCLK		           hwGPIO_Pin_B3
#define SPI2_MASTER_SCLK_AF                GPIO_AF6_SPI2
#else
#define SPI2_MASTER_SCLK		           hwGPIO_Pin_C10
#define SPI2_MASTER_SCLK_AF                GPIO_AF6_SPI2
#endif
#if defined(CONFIG_SPI2_MASTER_CS_ALT)
#define SPI2_MASTER_CS   		           hwGPIO_Pin_A4
#define SPI2_MASTER_CS_AF                  GPIO_AF6_SPI2
#else
#define SPI2_MASTER_CS		               hwGPIO_Pin_A15
#define SPI2_MASTER_CS_AF                  GPIO_AF6_SPI2
#endif

#if defined(CONFIG_SPI3_MASTER_MOSI_ALT)
#define SPI3_MASTER_MOSI		           hwGPIO_Pin_E6
#define SPI3_MASTER_MOSI_AF                GPIO_AF5_SPI4
#else
#define SPI3_MASTER_MOSI		           hwGPIO_Pin_E14
#define SPI3_MASTER_MOSI_AF                GPIO_AF5_SPI4
#endif
#if defined(CONFIG_SPI3_MASTER_MISO_ALT)
#define SPI3_MASTER_MISO		           hwGPIO_Pin_E5
#define SPI3_MASTER_MISO_AF                GPIO_AF5_SPI4
#else
#define SPI3_MASTER_MISO		           hwGPIO_Pin_E13
#define SPI3_MASTER_MISO_AF                GPIO_AF5_SPI4
#endif
#if defined(CONFIG_SPI3_MASTER_SCLK_ALT)
#define SPI3_MASTER_SCLK		           hwGPIO_Pin_E2
#define SPI3_MASTER_SCLK_AF                GPIO_AF5_SPI4
#else
#define SPI3_MASTER_SCLK		           hwGPIO_Pin_E12
#define SPI3_MASTER_SCLK_AF                GPIO_AF5_SPI4
#endif
#if defined(CONFIG_SPI3_MASTER_CS_ALT)
#define SPI3_MASTER_CS   		           hwGPIO_Pin_E4
#define SPI3_MASTER_CS_AF                  GPIO_AF5_SPI4
#else
#define SPI3_MASTER_CS		               hwGPIO_Pin_E11
#define SPI3_MASTER_CS_AF                  GPIO_AF5_SPI4
#endif

#if defined(CONFIG_SPI4_MASTER_MOSI_ALT0)
#define SPI4_MASTER_MOSI		           hwGPIO_Pin_F11
#define SPI4_MASTER_MOSI_AF                GPIO_AF5_SPI5
#else
#define SPI4_MASTER_MOSI		           hwGPIO_Pin_F9
#define SPI4_MASTER_MOSI_AF                GPIO_AF5_SPI5
#endif
#define SPI4_MASTER_MISO		           hwGPIO_Pin_F8
#define SPI4_MASTER_MISO_AF                GPIO_AF5_SPI5
#define SPI4_MASTER_SCLK		           hwGPIO_Pin_F7
#define SPI4_MASTER_SCLK_AF                GPIO_AF5_SPI5
#define SPI4_MASTER_CS		               hwGPIO_Pin_F6
#define SPI4_MASTER_CS_AF                  GPIO_AF5_SPI5

#if defined(CONFIG_SPI5_MASTER_MOSI_ALT0)
#define SPI5_MASTER_MOSI		           hwGPIO_Pin_A7
#define SPI5_MASTER_MOSI_AF                GPIO_AF8_SPI6
#elif defined(CONFIG_SPI5_MASTER_MOSI_ALT1)
#define SPI5_MASTER_MOSI		           hwGPIO_Pin_B5
#define SPI5_MASTER_MOSI_AF                GPIO_AF8_SPI6
#else
#define SPI5_MASTER_MOSI		           hwGPIO_Pin_G14
#define SPI5_MASTER_MOSI_AF                GPIO_AF5_SPI6
#endif
#if defined(CONFIG_SPI5_MASTER_MISO_ALT0)
#define SPI5_MASTER_MISO		           hwGPIO_Pin_A6
#define SPI5_MASTER_MISO_AF                GPIO_AF8_SPI6
#elif defined(CONFIG_SPI5_MASTER_MOSI_ALT1)
#define SPI5_MASTER_MISO		           hwGPIO_Pin_B4
#define SPI5_MASTER_MISO_AF                GPIO_AF8_SPI6
#else
#define SPI5_MASTER_MISO		           hwGPIO_Pin_G12
#define SPI5_MASTER_MISO_AF                GPIO_AF5_SPI6
#endif
#if defined(CONFIG_SPI5_MASTER_SCLK_ALT0)
#define SPI5_MASTER_SCLK		           hwGPIO_Pin_A5
#define SPI5_MASTER_SCLK_AF                GPIO_AF8_SPI6
#elif defined(CONFIG_SPI5_MASTER_SCLK_ALT1)
#define SPI5_MASTER_SCLK		           hwGPIO_Pin_B3
#define SPI5_MASTER_SCLK_AF                GPIO_AF8_SPI6
#elif defined(CONFIG_SPI5_MASTER_SCLK_ALT2)
#define SPI5_MASTER_SCLK		           hwGPIO_Pin_C12
#define SPI5_MASTER_SCLK_AF                GPIO_AF5_SPI6
#else
#define SPI5_MASTER_SCLK		           hwGPIO_Pin_G13
#define SPI5_MASTER_SCLK_AF                GPIO_AF5_SPI6
#endif
#if defined(CONFIG_SPI5_MASTER_CS_ALT0)
#define SPI5_MASTER_CS   		           hwGPIO_Pin_A4
#define SPI5_MASTER_CS_AF                  GPIO_AF8_SPI6
#elif defined(CONFIG_SPI5_MASTER_CS_ALT1)
#define SPI5_MASTER_CS   		           hwGPIO_Pin_A15
#define SPI5_MASTER_CS_AF                  GPIO_AF7_SPI6
#elif defined(CONFIG_SPI5_MASTER_CS_ALT2)
#define SPI5_MASTER_CS   		           hwGPIO_Pin_A0
#define SPI5_MASTER_CS_AF                  GPIO_AF5_SPI6
#else
#define SPI5_MASTER_CS		               hwGPIO_Pin_G8
#define SPI5_MASTER_CS_AF                  GPIO_AF5_SPI6
#endif

typedef struct { 
    hwGPIO_Pin miso_pin;
    uint32_t miso_af;
    hwGPIO_Pin mosi_pin;
    uint32_t mosi_af;
    hwGPIO_Pin sclk_pin;
    uint32_t sclk_af;
    hwGPIO_Pin cs_pin; // 可為 NC
    uint32_t cs_af;
} SPI_Pin_Def;

SPI_Pin_Def SPI_Pin_Def_List[hwSPI_Index_MAX] = 
{
    {
        .miso_pin = SPI0_MASTER_MOSI,
        .miso_af = SPI0_MASTER_MOSI_AF,
        .mosi_pin = SPI0_MASTER_MISO,
        .mosi_af = SPI0_MASTER_MISO_AF,
        .sclk_pin = SPI0_MASTER_SCLK,
        .sclk_af = SPI0_MASTER_SCLK_AF,
        .cs_pin = SPI0_MASTER_CS,
        .cs_af = SPI0_MASTER_CS_AF,
    },
    {
        .miso_pin = SPI1_MASTER_MOSI,
        .miso_af = SPI1_MASTER_MOSI_AF,
        .mosi_pin = SPI1_MASTER_MISO,
        .mosi_af = SPI1_MASTER_MISO_AF,
        .sclk_pin = SPI1_MASTER_SCLK,
        .sclk_af = SPI1_MASTER_SCLK_AF,
        .cs_pin = SPI1_MASTER_CS,
        .cs_af = SPI1_MASTER_CS_AF,
    },
    {
        .miso_pin = SPI2_MASTER_MOSI,
        .miso_af = SPI2_MASTER_MOSI_AF,
        .mosi_pin = SPI2_MASTER_MISO,
        .mosi_af = SPI2_MASTER_MISO_AF,
        .sclk_pin = SPI2_MASTER_SCLK,
        .sclk_af = SPI2_MASTER_SCLK_AF,
        .cs_pin = SPI2_MASTER_CS,
        .cs_af = SPI2_MASTER_CS_AF,
    },
    {
        .miso_pin = SPI3_MASTER_MOSI,
        .miso_af = SPI3_MASTER_MOSI_AF,
        .mosi_pin = SPI3_MASTER_MISO,
        .mosi_af = SPI3_MASTER_MISO_AF,
        .sclk_pin = SPI3_MASTER_SCLK,
        .sclk_af = SPI3_MASTER_SCLK_AF,
        .cs_pin = SPI3_MASTER_CS,
        .cs_af = SPI3_MASTER_CS_AF,
    },
    {
        .miso_pin = SPI4_MASTER_MOSI,
        .miso_af = SPI4_MASTER_MOSI_AF,
        .mosi_pin = SPI4_MASTER_MISO,
        .mosi_af = SPI4_MASTER_MISO_AF,
        .sclk_pin = SPI4_MASTER_SCLK,
        .sclk_af = SPI4_MASTER_SCLK_AF,
        .cs_pin = SPI4_MASTER_CS,
        .cs_af = SPI4_MASTER_CS_AF,
    },
    {
        .miso_pin = SPI5_MASTER_MOSI,
        .miso_af = SPI5_MASTER_MOSI_AF,
        .mosi_pin = SPI5_MASTER_MISO,
        .mosi_af = SPI5_MASTER_MISO_AF,
        .sclk_pin = SPI5_MASTER_SCLK,
        .sclk_af = SPI5_MASTER_SCLK_AF,
        .cs_pin = SPI5_MASTER_CS,
        .cs_af = SPI5_MASTER_CS_AF,
    },
};

#endif //SPI_MASTER_PIN_STM32H7xx_H