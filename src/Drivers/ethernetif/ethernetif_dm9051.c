
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "stm32h723xx.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_rcc_ex.h"
#include "stm32h7xx_ll_bus.h"
#include "stm32h7xx_ll_exti.h"
#include "stm32h7xx_ll_dma.h"
#include "stm32h7xx_ll_dmamux.h" 
#include "stm32h7xx_ll_spi.h"
#include "stm32h7xx_ll_system.h"

#include "lwip/timeouts.h"
#include "lwip/etharp.h"
#include "lwip/netif.h"
#include "lwip/igmp.h"

#include "UART/UART.h"

#include "ethernetif.h"

#include "NeonRTOS.h"

#define DM9051_ID 0x90510A46

#define DM9061_SPI_INDEX hwSpi_Master_Index_4
#define DM9061_SPI_CLOCK 25000000

#define DM9051_NCR             	(0x00)
#define DM9051_NSR             	(0x01)
#define DM9051_TCR              (0x02)
#define DM9051_RCR              (0x05)
#define DM9051_BPTR             (0x08)
#define DM9051_FCTR             (0x09)
#define DM9051_FCR              (0x0A)
#define DM9051_EPCR             (0x0B)
#define DM9051_EPAR             (0x0C)
#define DM9051_EPDRL            (0x0D)
#define DM9051_EPDRH            (0x0E)
#define DM9051_PAR              (0x10)
#define DM9051_MAR              (0x16)
#define DM9051_GPCR	       		(0x1E)
#define DM9051_GPR              (0x1f)
#define DM9051_TRPAL            (0x22)
#define DM9051_TRPAH            (0x23)
#define DM9051_RWPAL            (0x24)
#define DM9051_RWPAH            (0x25)

#define DM9051_VIDL             (0x28)
#define DM9051_VIDH             (0x29)
#define DM9051_PIDL             (0x2A)
#define DM9051_PIDH             (0x2B)

#define DM9051_CHIPR            (0x2C)
#define DM9051_TCR2             (0x2D)
#define DM9051_OTCR             (0x2E)
#define DM9051_SMCR             (0x2F)

#define DM9051_INTCR			0x39
#define DM9051_PPCR				0x3D

#define DM9051_INTR			    (0x39)
#define DM9051_MPCR	       		(0x55)

#define DM9051_MRRL             0x74 //0xF4
#define DM9051_MRRH             0x75 //0xF5
#define DM9051_MWRL             0x7A //0xFA
#define DM9051_MWRH             0x7B //0xFB
#define DM9051_TXPLL            0x7C //0xFC
#define DM9051_TXPLH            0x7D //0xFD
#define DM9051_ISR             	0x7E //0xFE
#define DM9051_IMR             	0x7F //0xFF

#define DM9051_MRCMDX           (0x70)
#define DM9051_MRCMDX1          (0x71)
#define DM_SPI_MRCMDX			(0x70)
#define DM_SPI_MRCMD			(0x72)
#define DM_SPI_MWCMD			(0x78)

#define DM_SPI_RD				(0x00)
#define DM_SPI_WR				(0x80)

#define DM9051_ATCR             (0x30)
#define DM9051_NLEDCR           (0x57)
#define DM9051_BCASTCR          (0X53)
#define DM9051_INTCKCR          (0x54)

/* DM9051 PHY register list */
#define DM9051_PHY_REG_BMCR     (0x00) /* Basic Mode Control Register */
#define DM9051_PHY_REG_BMSR     (0x01) /* Basic Mode Status Register */
#define DM9051_PHY_REG_PHYID1   (0x02) /* PHY ID Identifier Register #1 */
#define DM9051_PHY_REG_PHYID2   (0x03) /* PHY ID Identifier Register #2 */
#define DM9051_PHY_REG_ANAR     (0x04) /* Auto-Negotiation Advertisement Register */
#define DM9051_PHY_REG_ANLPAR   (0x05) /* Auto-Negotiation Link Partner Ability Register */
#define DM9051_PHY_REG_ANER     (0x06) /* Auto-Negotiation Expansion Register */
#define DM9051_PHY_REG_DSCR     (0x10) /* DAVICOM Specified Configuration Register  */
#define DM9051_PHY_REG_DSCSR    (0x11) /* DAVICOM Specified Configuration and Status Register  */
#define DM9051_PHY_REG_10BTCSR  (0x12) /* 10BASE-T Configuration/Status */
#define DM9051_PHY_REG_PWDOR    (0x13) /* Power Down Control Register */
#define DM9051_PHY_REG_SCR      (0x14) /* Specified Config Register */
#define DM9051_PHY_REG_PSCR     (0x1D) /* Power Saving Control Register */

/********* register define *********/
#define DM9051_NCR_REG_RESET    (0x01)
#define NCR_DEFAULT		        (0x00)						// Disable Wakeup

//0x01
#define NSR_SPEED           (1 << 7)
#define NSR_LINKST          (1 << 6)
#define NSR_WAKEST          (1 << 5)
#define NSR_TX2END          (1 << 3)
#define NSR_TX1END          (1 << 2)
#define NSR_RXOV            (1 << 1)
#define NSR_RXRDY           (1 << 0)
//#define NSR_CLR_STATUS        (NSR_WAKEST | NSR_TX2END | NSR_TX1END)
#define NSR_CLR_STATUS      (NSR_WAKEST)

/* 0x02 */
#define TCR_TJDIS           (1 << 6)
#define TCR_EXCECM          (1 << 5)
#define TCR_PAD_DIS2        (1 << 4)
#define TCR_CRC_DIS2        (1 << 3)
#define TCR_PAD_DIS1        (1 << 2)
#define TCR_CRC_DIS1        (1 << 1)
#define TCR_TXREQ           (1 << 0)		//Start TX
#define TCR_DEFAULT		    (0x00)

//0x05
#define RCR_WTDIS           (1 << 6)
#define RCR_DIS_LONG        (1 << 5)
#define RCR_DIS_CRC         (1 << 4)
#define RCR_ALL	            (1 << 3)
#define RCR_RUNT            (1 << 2)
#define RCR_PRMSC           (1 << 1)
#define RCR_RXEN            (1 << 0)
#define RCR_RX_DISABLE      (RCR_DIS_LONG | RCR_DIS_CRC) // #define RCR_RX_DISABLE 0x30
#define RCR_DEFAULT		    (RCR_DIS_LONG | RCR_DIS_CRC | RCR_RXEN)

#define BPTR_DEFAULT	    (0x3f)
#define FCTR_DEAFULT	    (0x38)
#define FCR_DEFAULT		    (0x28)
#define SMCR_DEFAULT	    (0x00)

//0x0A
#define FCR_FLOW_ENABLE		 0x29
//0x1E
#define GPCR_GEP_CNTL       (1<<0)
//0x39
#define INTCR_POL       	(1<<0)
//0x3D
//#define PPCR_SETTING		 0x00 (Trouble in the way)
//#define PPCR_SETTING		 0x01 (default)
//#define PPCR_SETTING		 0x02 (TO BE TRY ONCE LATER)
//#define PPCR_SETTING		 0x08 (Using now, To work to)
#define PPCR_SETTING		 0x08
//0x55
#define MPCR_RSTTX          (1<<1)
#define MPCR_RSTRX          (1<<0)
//0xFE
#define ISR_LNKCHGS         (1<<5)
#define ISR_ROOS            (1<<3)
#define ISR_ROS             (1<<2)
#define ISR_PTS             (1<<1)
#define ISR_PRS             (1<<0)
#define ISR_CLR_STATUS      (ISR_LNKCHGS | ISR_ROOS | ISR_ROS | ISR_PTS)
#define ISR_CLR_RX_STATUS   (ISR_PRS)

//0xFF
#define IMR_PAR             (1<<7)
#define IMR_LNKCHGI         (1<<5)
#define IMR_ROOI            (1<<3)
#define IMR_ROI             (1<<2)
#define IMR_PTM             (1<<1)
#define IMR_PRM             (1<<0)
#define DM9051_IMR_OFF      (IMR_PAR)
#define DM9051_IMR_SET      (IMR_PAR | IMR_ROOI | IMR_ROI | IMR_PRM | IMR_LNKCHGI)

//Const
#define DM9051_PKT_RDY		0x01	/* Packet ready to receive */
#define DM9051_PKT_MAX		1536	/* Received packet max size */

#define DM9051_REG_RESET     (0x01)
#define DM9051_TCR2_SET      (0x90)	//one packet
#define DM9051_BPTR_SET      (0x37)
#define DM9051_FCTR_SET      (0x38)
#define DM9051_FCR_SET       (0x28)
#define DM9051_TCR_SET       (0x01)

/*
 * dm9000 Ethernet
 */
//#define DM9000_NSR             0x01
#define DM9000_TCR             0x02
#define DM9000_RSR             0x06
#define DM9000_BPTR            0x08
#define DM9000_EPCR            0x0B
#define DM9000_EPAR            0x0C
#define DM9000_EPDRL           0x0D
#define DM9000_EPDRH           0x0E
#define DM9000_MAR             0x16
#define DM9000_GPR             0x1F
#define DM9000_SMCR            0x2F

//0x00
#define NCR_WAKEEN          (1<<6)
#define NCR_FDX             (1<<3)
#define NCR_RST	            (1<<0)

//0x06
#define RSR_RF              (1<<7)
#define RSR_MF              (1<<6)
#define RSR_LCS             (1<<5)
#define RSR_RWTO            (1<<4)
#define RSR_PLE             (1<<3)
#define RSR_AE              (1<<2)
#define RSR_CE              (1<<1)
#define RSR_FOE             (1<<0)
//0x0B
#define EPCR_WEP			(1<<4) //=0x10
#define EPCR_EPOS           (1<<3)
#define EPCR_ERPRR          (1<<2)
#define EPCR_ERPRW          (1<<1)
#define EPCR_ERRE           (1<<0)

#define DM9051_ID           (0x90510A46)    /* DM9051A ID */

#define SPIx                 SPI5
#define DMAx_TX_STREAM       DMA1, LL_DMA_STREAM_1   /* 你可選用任意空閒 stream */
#define DMAx_RX_STREAM       DMA1, LL_DMA_STREAM_2
#define DMAMUX_TX_CH         DMAMUX1_Channel1
#define DMAMUX_RX_CH         DMAMUX1_Channel2
#define DMAMUX_REQ_SPIx_TX   LL_DMAMUX_REQ_SPI5_TX
#define DMAMUX_REQ_SPIx_RX   LL_DMAMUX_REQ_SPI5_RX

#ifdef __cplusplus
extern "C" {
#endif

/* Interrupt priority */
#ifndef ETH_TIM_IRQ_PRIO
  #define ETH_TIM_IRQ_PRIO       15 // Warning: it should be lower prio (higher value) than Systick
#endif
#ifndef ETH_TIM_IRQ_SUBPRIO
  #define ETH_TIM_IRQ_SUBPRIO    0
#endif

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Network interface name */
#define IFNAME0 'e'
#define IFNAME1 '0'

//#define DM9051_TX_DUMP
//#define DM9051_RX_DUMP
//#define DM9051_DUMP_RAW

#ifdef ETH_INPUT_USE_IT
#define DM9051_IRQn EXTI9_5_IRQn
#define DM9051_IRQ_Pin GPIO_PIN_6
#define DM9051_IRQ_Port GPIOE
#endif //ETH_INPUT_USE_IT
          
#define DM9051_RST_Pin GPIO_PIN_1
#define DM9051_CS_Pin  GPIO_PIN_3
#define DM9051_RST_Port GPIOG
#define DM9051_CS_Port  GPIOE

#define DM9051_CS_LOW()     HAL_GPIO_WritePin(DM9051_CS_Port, DM9051_CS_Pin, RESET)
#define DM9051_CS_HIGH()    HAL_GPIO_WritePin(DM9051_CS_Port, DM9051_CS_Pin, SET)

#ifdef ETH_INPUT_USE_IT
#define DM9051_TASK_STACK_SIZE 2048
#define DM9051_TASK_PRIORITY   tskIDLE_PRIORITY + 2
void DM9051_Task(void *pValue);
static NeonRTOS_SyncObj_t dm9051_sync;
#endif //ETH_INPUT_USE_IT

struct netif* pNetif = NULL;
static SPI_HandleTypeDef hspi_dm9051;

static DMA_HandleTypeDef hdma_spi5_tx;
static DMA_HandleTypeDef hdma_spi5_rx;
static NeonRTOS_SyncObj_t hdma_spi5_tx_sync;
static NeonRTOS_SyncObj_t hdma_spi5_rx_sync;

void DM9051_HAL_Init()
{
#ifdef ETH_INPUT_USE_IT
    NeonRTOS_ReturnVal_e ret;

    ret = NeonRTOS_SyncObjCreate(&dm9051_sync);
    if (ret != NeonRTOS_OK) {
        printf("Failed to create DM9051_Sync\n");
        return;
    }
    NeonRTOS_SyncObjClear(&dm9051_sync);

    // 創建 NeonRTOS 網絡任務
    ret = NeonRTOS_TaskCreate(
        DM9051_Task,                 // 任務入口函數
        "DM9051_Task",               // 任務名稱
        DM9051_TASK_STACK_SIZE,     // 堆疊大小
        NULL,                        // 任務參數
        DM9051_TASK_PRIORITY,       // 任務優先級
        NULL                            // 任務句柄
    );

    if (ret != NeonRTOS_OK) {
        NeonRTOS_SyncObjDelete(&dm9051_sync);
        printf("Failed to create DM9051_Task\n");
        return;
    }
#endif //ETH_INPUT_USE_IT

    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

#ifdef ETH_INPUT_USE_IT
    GPIO_InitTypeDef g_irq = {0};
    g_irq.Pin       = DM9051_IRQ_Pin;   // E6
    g_irq.Mode      = GPIO_MODE_INPUT;
    g_irq.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(DM9051_IRQ_Port, &g_irq);
    
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTE, LL_SYSCFG_EXTI_LINE6); // 正確對應 PortE：是 LL_SYSCFG_EXTI_PORTx
    LL_EXTI_EnableIT_0_31(DM9051_IRQ_Pin);
    LL_EXTI_EnableRisingTrig_0_31(DM9051_IRQ_Pin);

    HAL_NVIC_SetPriority(DM9051_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DM9051_IRQn);
#endif //ETH_INPUT_USE_IT

    GPIO_InitTypeDef g_rst = {0};
    g_rst.Pin       = DM9051_RST_Pin;   // G1
    g_rst.Mode      = GPIO_MODE_OUTPUT_PP;
    g_rst.Pull      = GPIO_PULLUP;            /* 依硬體決定 PullUp/Down */
    g_rst.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(DM9051_RST_Port, &g_rst);

    GPIO_InitTypeDef g_cs = {0};
    g_cs.Pin       = DM9051_CS_Pin;   // E3
    g_cs.Mode      = GPIO_MODE_OUTPUT_PP;
    g_cs.Pull      = GPIO_PULLUP;            /* 依硬體決定 PullUp/Down */
    g_cs.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(DM9051_CS_Port, &g_cs);

    GPIO_InitTypeDef g_spi = {0};
    g_spi.Pin       = GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;   // PF7-SCK, PF8-MISO, PF9-MOSI
    g_spi.Mode      = GPIO_MODE_AF_PP;
    g_spi.Pull      = GPIO_NOPULL;            /* 依硬體決定 PullUp/Down */
    g_spi.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    g_spi.Alternate = GPIO_AF5_SPI5;
    HAL_GPIO_Init(GPIOF, &g_spi);

    /* (1) 開周邊時鐘 —— 若 CubeMX 已自動開，這段可刪 */
    __HAL_RCC_SPI5_CLK_ENABLE();               /* 假設用 SPI2 */

    /* (2) 填 SPI 參數 */
    hspi_dm9051.Instance  = SPI5;
    hspi_dm9051.Init.Mode = SPI_MODE_MASTER;
    hspi_dm9051.Init.Direction     = SPI_DIRECTION_2LINES;
    hspi_dm9051.Init.DataSize      = SPI_DATASIZE_8BIT;
    hspi_dm9051.Init.CLKPolarity   = SPI_POLARITY_LOW;   /* CPOL=0 */
    hspi_dm9051.Init.CLKPhase      = SPI_PHASE_1EDGE;     /* CPHA=1 */
    hspi_dm9051.Init.NSS           = SPI_NSS_SOFT;        /* 用軟 CS */
    hspi_dm9051.Init.FirstBit      = SPI_FIRSTBIT_MSB;
    hspi_dm9051.Init.TIMode        = SPI_TIMODE_DISABLE;
    hspi_dm9051.Init.CRCCalculation= SPI_CRCCALCULATION_DISABLE;

    /* bitrate = fPCLK / Prescaler。以 160 MHz → 20 MHz 為例 */
    hspi_dm9051.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;

    HAL_SPI_Init(&hspi_dm9051);
    
    __HAL_SPI_DISABLE(&hspi_dm9051);                    // 先停
    MODIFY_REG(SPI5->CFG1, SPI_CFG1_FTHLV, 0);          // FTHLV = 0 → 臨界值 1 byte
    __HAL_SPI_ENABLE(&hspi_dm9051);                     // 再開

    /* 只做一次 */
    static uint8_t inited = 0;
    if (inited) return;
    inited = 1;

    /* 1) 開 DMA & DMAMUX 時鐘 --------------------------------------- */
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);
    //__HAL_RCC_DMAMUX1_CLK_ENABLE(); 
    
    /* ------ TX (Stream1) ------ */
    hdma_spi5_tx.Instance                 = DMA1_Stream1;
    hdma_spi5_tx.Init.FIFOMode            = DMA_FIFOMODE_ENABLE;
    hdma_spi5_tx.Init.FIFOThreshold       = DMA_FIFO_THRESHOLD_FULL;
    hdma_spi5_tx.Init.MemBurst            = DMA_MBURST_SINGLE;
    hdma_spi5_tx.Init.PeriphBurst         = DMA_PBURST_SINGLE;
    hdma_spi5_tx.Init.Request             = DMA_REQUEST_SPI5_TX;
    hdma_spi5_tx.Init.Direction           = DMA_MEMORY_TO_PERIPH;
    hdma_spi5_tx.Init.PeriphInc           = DMA_PINC_DISABLE;
    hdma_spi5_tx.Init.MemInc              = DMA_MINC_ENABLE;
    hdma_spi5_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi5_tx.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
    hdma_spi5_tx.Init.Mode                = DMA_NORMAL;
    hdma_spi5_tx.Init.Priority            = DMA_PRIORITY_HIGH;
    HAL_DMA_Init(&hdma_spi5_tx);

    /* ------ RX (Stream2) ------ */
    hdma_spi5_rx.Instance                 = DMA1_Stream2;
    hdma_spi5_rx.Init.FIFOMode            = DMA_FIFOMODE_ENABLE;
    hdma_spi5_rx.Init.FIFOThreshold       = DMA_FIFO_THRESHOLD_FULL;
    hdma_spi5_rx.Init.MemBurst            = DMA_MBURST_SINGLE;
    hdma_spi5_rx.Init.PeriphBurst         = DMA_PBURST_SINGLE;
    hdma_spi5_rx.Init.Request             = DMA_REQUEST_SPI5_RX;
    hdma_spi5_rx.Init.Direction           = DMA_PERIPH_TO_MEMORY;
    hdma_spi5_rx.Init.PeriphInc           = DMA_PINC_DISABLE;
    hdma_spi5_rx.Init.MemInc              = DMA_MINC_ENABLE;
    hdma_spi5_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi5_rx.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
    hdma_spi5_rx.Init.Mode                = DMA_NORMAL;
    hdma_spi5_rx.Init.Priority            = DMA_PRIORITY_HIGH;
    /* 其餘設定同上 */
    HAL_DMA_Init(&hdma_spi5_rx);

    /* 掛進 SPI handle --------------------------------------------------*/
    __HAL_LINKDMA(&hspi_dm9051, hdmatx, hdma_spi5_tx);
    __HAL_LINKDMA(&hspi_dm9051, hdmarx, hdma_spi5_rx);

    /* ---------- 3. 開 NVIC ---------- */
    HAL_NVIC_SetPriority(SPI5_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(SPI5_IRQn);

    HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);

    HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);

    __HAL_SPI_CLEAR_OVRFLAG(&hspi_dm9051);
}

/* ---------- 4. IRQHandler (放在 stm32h7xx_it.c) ---------- */
#ifdef ETH_INPUT_USE_IT
void DM9051_Task(void *pValue) {
    while (1) {
        if(NeonRTOS_SyncObjWait(&dm9051_sync, NEONRT_WAIT_FOREVER)==NeonRTOS_OK)
        {
            ethernetif_input(pNetif);
            HAL_NVIC_EnableIRQ(DM9051_IRQn);
        }
    }
}

void EXTI9_5_IRQHandler(void)
{
    // 1. 先檢查是否為此 EXTI 線觸發
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_6) != RESET)
    {
        // 2. 清除 EXTI 中斷標誌
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_6);

        HAL_NVIC_DisableIRQ(DM9051_IRQn);
        // 3. 執行實際處理
            //low_level_input(pNetif);
        NeonRTOS_SyncObjSignalFromISR(&dm9051_sync);
    }
}
#endif //ETH_INPUT_USE_IT

void DMA1_Stream1_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_spi5_tx);   /* TX 完成 / 錯誤 */
}

void DMA1_Stream2_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_spi5_rx);   /* RX 完成 / 錯誤 */
}

void SPI5_IRQHandler(void)
{
    HAL_SPI_IRQHandler(&hspi_dm9051);
}

void DM9051_Hardware_Reset()
{
    HAL_GPIO_WritePin(DM9051_RST_Port, DM9051_RST_Pin, RESET);
    NeonRTOS_Sleep(2);
    HAL_GPIO_WritePin(DM9051_RST_Port, DM9051_RST_Pin, SET);
    NeonRTOS_Sleep(2);
}

uint8_t DM9051_Read_Reg(uint8_t reg)
{
    uint8_t rx = 0;
    uint8_t dummy = 0xFF;

    DM9051_CS_LOW();
    HAL_SPI_Transmit(&hspi_dm9051, &reg, 1, HAL_MAX_DELAY);
    HAL_SPI_TransmitReceive(&hspi_dm9051, &dummy, &rx, 1, HAL_MAX_DELAY);
    DM9051_CS_HIGH();

    return rx;
}

void DM9051_Write_Reg(uint8_t reg, uint8_t val)
{
    DM9051_CS_LOW();
    reg |= DM_SPI_WR;
    HAL_SPI_Transmit(&hspi_dm9051, &reg, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&hspi_dm9051, &val, 1, HAL_MAX_DELAY);
    DM9051_CS_HIGH();
}

/*------------------------- Read FIFO -------------------------*/
void DM9051_Read_Mem(uint8_t *buf, uint16_t len)
{
    const uint8_t cmd = DM_SPI_MRCMD;            /* 0x72 */

    DM9051_CS_LOW();

    HAL_SPI_Transmit(&hspi_dm9051, &cmd, 1, HAL_MAX_DELAY);

    if (len <= 4) {
        /* ─────≤ FIFO 深度：改走 blocking───── */
        static uint8_t dummy = 0xFF;
        for (uint16_t i = 0; i < len; i++)          /* clock out len 個 0xFF */
        {
            HAL_SPI_TransmitReceive(&hspi_dm9051, &dummy, &buf[i], 1, HAL_MAX_DELAY);
        }
    } else {
        uint8_t* dummy_buf = mem_Malloc(len);
        if(dummy_buf==NULL)
        {
            DM9051_CS_HIGH();
            return;
        }
        memset(dummy_buf, 0xff, len);
        /* Read 之前：Tx 緩衝 Clean；Rx 緩衝 Invalidate */
        SCB_CleanDCache_by_Addr((uint32_t *)dummy_buf, len);
        SCB_InvalidateDCache_by_Addr((uint32_t *)buf,     len);
        /* ─────> 4 byte：才用 DMA───── */
        HAL_SPI_TransmitReceive_DMA(&hspi_dm9051, dummy_buf, buf, len);
        while (HAL_SPI_GetState(&hspi_dm9051) != HAL_SPI_STATE_READY) { }

        HAL_SPI_DMAStop(&hspi_dm9051);              /* 關 DMA + 清 HAL 狀態 */

        mem_Free(dummy_buf);
    }

    DM9051_CS_HIGH();
}

void DM9051_Write_Mem(const uint8_t *buf, uint16_t len)
{
    const uint8_t cmd = DM_SPI_MWCMD | DM_SPI_WR;/* 0x7A */

    DM9051_CS_LOW();
    
    HAL_SPI_Transmit(&hspi_dm9051, &cmd, 1, HAL_MAX_DELAY);

    if (len <= 4) {
        /* ─────≤ FIFO 深度：改走 blocking───── */
        for (uint16_t i = 0; i < len; i++)          /* clock out len 個 0xFF */
            HAL_SPI_Transmit(&hspi_dm9051, &buf[i], 1, HAL_MAX_DELAY);
    } else {
        SCB_CleanDCache_by_Addr((uint32_t *)buf, len);
        HAL_SPI_Transmit_DMA(&hspi_dm9051, buf, len);
        while (HAL_SPI_GetState(&hspi_dm9051) != HAL_SPI_STATE_READY) { }

        HAL_SPI_DMAStop(&hspi_dm9051);              /* 關 DMA + 清 HAL 狀態 */
    }

    DM9051_CS_HIGH();
}

static uint8_t macaddress[6] = { MAC_ADDR0, MAC_ADDR1, MAC_ADDR2, MAC_ADDR3, MAC_ADDR4, MAC_ADDR5 };

static bool ETH_Init = false;

#if defined(DM9051_RX_DUMP) ||  defined(DM9051_TX_DUMP)
static void packet_dump(const char * msg, const struct pbuf* p)
{
#ifdef DM9051_DUMP_RAW    
    const struct pbuf* q;
    uint32_t i,j;
    uint8_t *ptr;

    UART_Printf("%s %d byte\n", msg, p->tot_len);

    i=0;
    for(q=p; q != NULL; q= q->next)
    {
        ptr = q->payload;

        for(j=0; j<q->len; j++)
        {
            if( (i%8) == 0 )
            {
                UART_Printf("  ");
            }
            if( (i%16) == 0 )
            {
                UART_Printf("\r\n");
            }
            UART_Printf("%02X ", *ptr);

            i++;
            ptr++;
        }
    }

    UART_Printf("\n\n");
#else /* DM9051_DUMP_RAW */
    uint8_t header[6 + 6 + 2];
    uint16_t type;

    pbuf_copy_partial(p, header, sizeof(header), 0);
    type = (header[12] << 8) | header[13];

    UART_Printf("%02X:%02X:%02X:%02X:%02X:%02X <== %02X:%02X:%02X:%02X:%02X:%02X ",
               header[0], header[1], header[2], header[3], header[4], header[5],
               header[6], header[7], header[8], header[9], header[10], header[11]);

    switch (type)
    {
    case 0x0800:
        UART_Printf("IPv4. ");
        break;

    case 0x0806:
        UART_Printf("ARP.  ");
        break;

    case 0x86DD:
        UART_Printf("IPv6. ");
        break;

    default:
        UART_Printf("%04X. ", type);
        break;
    }

    UART_Printf("%s %d byte. \n", msg, p->tot_len);
#endif /* DM9051_DUMP_RAW */
}
#else
#define packet_dump(...)
#endif /* dump */

static void DM9051_Soft_Reset()
{
    NeonRTOS_Sleep(2); // delay 2 ms any need before NCR_RST (20170510)
    DM9051_Write_Reg(DM9051_NCR, DM9051_NCR_REG_RESET);
    NeonRTOS_Sleep(2);
    DM9051_Write_Reg(DM9051_NCR, 0);

    /* Setup DM9051 Registers */
    DM9051_Write_Reg(DM9051_NCR, NCR_DEFAULT);
    DM9051_Write_Reg(DM9051_IMR, DM9051_IMR_OFF);
    DM9051_Write_Reg(DM9051_TCR, TCR_DEFAULT);
    DM9051_Write_Reg(DM9051_BPTR, BPTR_DEFAULT);
    DM9051_Write_Reg(DM9051_FCTR, FCTR_DEAFULT);
    DM9051_Write_Reg(DM9051_FCR, FCR_DEFAULT);

    //DM9051_Write_Reg(DM9051_INTCR, (0<<1) | (1<<0)); /* [1] 0:push-pull. [0] 0:active high, 1:active low. */
    DM9051_Write_Reg(DM9051_INTCR, 0x00);
    DM9051_Write_Reg(DM9051_INTCKCR, 0x81);

    /* Clear status */
    DM9051_Write_Reg(DM9051_NSR, NSR_CLR_STATUS);
    DM9051_Write_Reg(DM9051_ISR, ISR_CLR_STATUS);

    /* edit */
#ifdef DM9051_FLOWCONTROL_EN
    DM9051_Write_Reg(DM9051_FCR, FCR_FLOW_ENABLE); /* Flow Control */
#else
    DM9051_Write_Reg(DM9051_FCR, 0x00); /* Flow Control */
#endif
    DM9051_Write_Reg(DM9051_PPCR, PPCR_SETTING); /* Fully Pause Packet Count */
    DM9051_Write_Reg(DM9051_NLEDCR, 0x81);       //set led model
    DM9051_Write_Reg(DM9051_ATCR, 0x80);         //set TX auto_send
    DM9051_Write_Reg(DM9051_BCASTCR, 0xC0);      //set rec broadcast packet

    for (int i = 0; i < 6; i++) {
        DM9051_Write_Reg(DM9051_PAR + i, macaddress[i]);
    }
    
    DM9051_Write_Reg(DM9051_RCR, RCR_DEFAULT);
}

#define DM9051_PHY              (0x40)    /* PHY address 0x01 */
static void DM9051_PHY_Write(uint16_t reg, uint16_t value)
{
    /* Fill the phyxcer register into REG_0C */
    DM9051_Write_Reg(DM9051_EPAR, DM9051_PHY | reg);

    /* Fill the written data into REG_0D & REG_0E */
    DM9051_Write_Reg(DM9051_EPDRL, (value & 0xff));
    DM9051_Write_Reg(DM9051_EPDRH, ((value >> 8) & 0xff));
    DM9051_Write_Reg(DM9051_EPCR, 0xa); /* Issue phyxcer write command */

    while (DM9051_Read_Reg(DM9051_EPCR) & 0x1)
    {
        NeonRTOS_Sleep(1);
    }; //Wait complete

    DM9051_Write_Reg(DM9051_EPCR, 0x0); /* Clear phyxcer write command */
}

static uint16_t DM9051_PHY_Read(uint32_t reg)
{
    uint16_t value;

    /* Fill the phyxcer register into REG_0C */
    DM9051_Write_Reg(DM9051_EPAR, DM9051_PHY | reg);
    DM9051_Write_Reg(DM9051_EPCR, 0xc); /* Issue phyxcer read command */

    while (DM9051_Read_Reg(DM9051_EPCR) & 0x1)
    {
        NeonRTOS_Sleep(1);
    }; //Wait complete

    DM9051_Write_Reg(DM9051_EPCR, 0x0); /* Clear phyxcer read command */
    value = (DM9051_Read_Reg(DM9051_EPDRH) << 8) | DM9051_Read_Reg(DM9051_EPDRL);

    return value;
}

static void DM9051_PHY_Mode_Set()
{
    uint16_t phy_reg4 = 0x01e1, phy_reg0 = 0x1200;

    DM9051_PHY_Write(20, 0x0200); /* Disable NWAY powersaver */

#ifdef DM9051_FLOWCONTROL_EN
    DM9051_PHY_Write(4, phy_reg4 | 0x0400); /* Set PHY media mode */
#else
    DM9051_PHY_Write(4, phy_reg4); /* Set PHY media mode */
#endif /* DM9051_FLOWCONTROL_EN */
    DM9051_PHY_Write(0, phy_reg0); /* RE_START NWAY */
}

/* polynomial: 0xEDB88320L */
static uint32_t DM9051_CRC32_LE(const uint8_t *data, size_t length)
{
    uint32_t crc = 0xffffffff;

    int i;
    while (length--)
    {
        crc ^= *data++;
        for (i = 0; i < 8; i++)
        {
            crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320L : 0);
        }
    }
    return crc;
}

static void DM9051_Chip_Reset()
{
    //dbg_log("++\n");
    DM9051_Soft_Reset();

    DM9051_Write_Reg(DM9051_IMR, DM9051_IMR_SET);
}

/* ethernet device interface */
/* Transmit packet. */
static err_t low_level_output(struct netif *netif, struct pbuf *p)
{
    void *tmp_buf = NULL;

#ifdef DM9051_TX_DUMP
    packet_dump(__FUNCTION__, p);
#endif /* DM9051_TX_DUMP */

    {
        uint32_t retry = 0;
        uint8_t nsr_reg = 0;

        // wait for sending complete
        while (1)
        {
            nsr_reg = DM9051_Read_Reg(DM9051_NSR) & (NSR_TX1END | NSR_TX2END);
            if(nsr_reg != 0)
            {
                break;
            }

            retry++;
            if (retry > 10)
            {
                UART_Printf("wait for send complete timeout, retry=%d, abort!\n", retry);
                return ERR_TIMEOUT;
            }

            NeonRTOS_Sleep(1);
        }

        if (retry > 2)
        {
            UART_Printf("TX wait %d.", retry);
        }

        if ((NSR_TX1END | NSR_TX2END) == nsr_reg)
        {
            DM9051_Write_Reg(DM9051_MPCR, 0x02); //reset tx point
        }
    }

    if (p->tot_len != p->len)
    {
        //UART_Printf("[%s L%d], tot_len:len ==> %d:%d\n", __FUNCTION__, __LINE__, p->tot_len, p->len);

        tmp_buf = (void *)mem_Malloc(p->tot_len);
        if (!tmp_buf)
        {
            UART_Printf("[%s L%d], no memory for pbuf, len=%d.\n", __FUNCTION__, __LINE__, p->tot_len);
            return ERR_MEM;
        }

        pbuf_copy_partial(p, tmp_buf, p->tot_len, 0);
    }

    //Write data to FIFO
    DM9051_Write_Reg(DM9051_TXPLL, p->tot_len & 0xff);
    DM9051_Write_Reg(DM9051_TXPLH, (p->tot_len >> 8) & 0xff);

    if (tmp_buf)
    {
        DM9051_Write_Mem(tmp_buf, p->tot_len);
    }
    else
    {
        DM9051_Write_Mem(p->payload, p->tot_len);
    }

    // start send cmd
    DM9051_Write_Reg(DM9051_TCR, TCR_TXREQ);

    if (tmp_buf)
    {
        mem_Free(tmp_buf);
    }

    return ERR_OK;
}

/* recv packet. */
static void low_level_input(struct netif *netif)
{
    uint8_t isr_reg;
    uint8_t nsr_reg;
    struct pbuf *p = NULL;

    DM9051_Write_Reg(DM9051_IMR, DM9051_IMR_OFF); // Disable all interrupts
    isr_reg = DM9051_Read_Reg(DM9051_ISR);
    DM9051_Write_Reg(DM9051_ISR, (isr_reg & ISR_CLR_STATUS));  // Clear ISR status
    //UART_Printf("isr_reg=0x%x", isr_reg);

    // Receive Overflow Counter Overflow
    if (isr_reg & ISR_ROOS)
    {
        UART_Printf("dm9051_chip_reset Receive Overflow Counter Overflow\n");
        DM9051_Chip_Reset();
        return;
    }

    // Receive Overflow
    if (isr_reg & ISR_ROS)
    {
        UART_Printf("Receive_FIFO Overflow\n");
        DM9051_Write_Reg(DM9051_MPCR, 0x01); //reset rx point
    }

    // transmit
    if (isr_reg & ISR_PTS)
    {
        //UART_Printf("ISR_PTS\n");
    }

    if (isr_reg & ISR_PRS)
    {
        uint16_t rx_status, rx_len;
        uint8_t ReceiveData[4];
        uint8_t rx_bytes[2];

        while(1)
        {
            /* Check packet ready or not                                                                              */
            nsr_reg = DM9051_Read_Reg(DM9051_NSR) & NSR_RXRDY;
            if (nsr_reg)
            {
                rx_bytes[0] = DM9051_Read_Reg(DM9051_MRCMDX);
                rx_bytes[1] = DM9051_Read_Reg(DM9051_MRCMDX1);

                if (rx_bytes[1] != DM9051_PKT_RDY)
                {
                    UART_Printf("NSR %02X, RCMDX %02X: rx error, dm9051_chip_rx_fifo_reset\n", nsr_reg, rx_bytes[1]);
                    DM9051_Write_Reg(DM9051_MPCR, 0x01); //reset rx point
                    DM9051_Write_Reg(DM9051_ISR, ISR_CLR_RX_STATUS);
                    break;
                }
            }
            else
            {
                DM9051_Write_Reg(DM9051_ISR, ISR_CLR_RX_STATUS);
                break;
            }

            DM9051_Read_Mem(ReceiveData, 4);

            rx_status = ReceiveData[0] + (ReceiveData[1] << 8);
            rx_len = ReceiveData[2] + (ReceiveData[3] << 8);

            if ((rx_status & 0x3900) || rx_len < 12)
            {
                //UART_Printf("rx_status = %04X. rx_len = %04X.\n", rx_status, rx_len);
            }
            else
            {
                //UART_Printf("rx_status = %04X. rx_len = %04X.\n", rx_status, rx_len);
            }

            /* allocate buffer           */
            p = pbuf_alloc(PBUF_LINK, rx_len, PBUF_POOL);
            if (p != NULL)
            {
    #ifdef DM9051_PACKET_CNT_EN
                eth->rx_count++;
    #endif /* DM9051_PACKET_CNT_EN */
                DM9051_Read_Mem((u8_t *)p->payload, rx_len);
            }
            else
            {
                UART_Printf("DM9051 rx: no pbuf.\n");

    #if (DM9051_NO_PBUF_LEVEL >= 2)
                //keep data in dm9051 fifo
                uint16_t wRx_point;

                wRx_point = (DM9051_Read_Reg(DM9051_MRRH) << 8);
                wRx_point |= DM9051_Read_Reg(DM9051_MRRL);

                wRx_point -= 04;
                if (wRx_point < 0x0c00)
                {
                    wRx_point += 0x3400;
                }

                DM9051_Write_Reg(DM9051_MRRL, wRx_point & 0xff);
                DM9051_Write_Reg(DM9051_MRRH, (wRx_point >> 8) & 0xff);
    #elif (DM9051_NO_PBUF_LEVEL == 1)
                // jump one packet
                uint16_t wRx_point;

                wRx_point = (DM9051_Read_Reg(DM9051_MRRH) << 8);
                wRx_point |= DM9051_Read_Reg(DM9051_MRRL);

                wRx_point += rx_len;
                if (wRx_point > 0x3fff)
                {
                    wRx_point -= 0x3400;
                }

                DM9051_Write_Reg(DM9051_MRRL, wRx_point & 0xff);
                DM9051_Write_Reg(DM9051_MRRH, (wRx_point >> 8) & 0xff);
    #else
                //clean rx fifo data
                DM9051_Write_Reg(DM9051_MPCR, 0x01); //reset rx point
                DM9051_Write_Reg(DM9051_ISR, ISR_CLR_RX_STATUS);
    #endif
            }
            
            /* entry point to the LwIP stack */
            err_t err;
            if(p)
            {
                err = netif->input(p, netif);
            }

            #ifdef DM9051_RX_DUMP
                if(p)
                    packet_dump(__FUNCTION__, p);
            #endif /* DM9051_RX_DUMP */

            if (err != ERR_OK && p) {
                pbuf_free(p);
                p = NULL;
            }
            p = NULL;

            if (err != ERR_OK) {
                LWIP_DEBUGF(NETIF_DEBUG, ("ethernetif_input: IP input error\n"));
                break;
            }
                break;
        }
    } /* isr_reg & ISR_PRS */

    DM9051_Write_Reg(DM9051_IMR, DM9051_IMR_SET); // Re-enable interrupt mask
}

static void low_level_init(struct netif *netif)
{
    int i, oft;
    uint32_t device_id;

    pNetif = netif;

    DM9051_HAL_Init();
    
    DM9051_Hardware_Reset();

    NeonRTOS_Sleep(100);

    /* RESET device */
    DM9051_Write_Reg(DM9051_NCR, DM9051_NCR_REG_RESET);
    NeonRTOS_Sleep(2);
    DM9051_Write_Reg(DM9051_NCR, 0);

    DM9051_Write_Reg(DM9051_GPCR, GPCR_GEP_CNTL);
    DM9051_Write_Reg(DM9051_GPR, 0x00); //Power on PHY

    NeonRTOS_Sleep(100);

    device_id  = DM9051_Read_Reg(DM9051_VIDL);
    device_id |= DM9051_Read_Reg(DM9051_VIDH) << 8;
    device_id |= DM9051_Read_Reg(DM9051_PIDL) << 16;
    device_id |= DM9051_Read_Reg(DM9051_PIDH) << 24;
    UART_Printf("[%s L%d] device_id: %08X\n", __FUNCTION__, __LINE__, device_id);

    if(device_id != DM9051_ID)
    {
        return;
    }

    device_id  = DM9051_Read_Reg(DM9051_CHIPR);
    UART_Printf("[%s L%d] CHIP Revision: %02X\n", __FUNCTION__, __LINE__, device_id);

    netif->flags |= NETIF_FLAG_LINK_UP;

    /* set MAC hardware address length */
    netif->hwaddr_len = ETH_HWADDR_LEN;

    netif->hwaddr[0] =  macaddress[0];
    netif->hwaddr[1] =  macaddress[1];
    netif->hwaddr[2] =  macaddress[2];
    netif->hwaddr[3] =  macaddress[3];
    netif->hwaddr[4] =  macaddress[4];
    netif->hwaddr[5] =  macaddress[5];

    /* maximum transfer unit */
    netif->mtu = 1500;

    /* device capabilities */
    /* don't set NETIF_FLAG_ETHARP if this device is not an ethernet one */
    netif->flags |= NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP;

#if LWIP_IPV4 && LWIP_IGMP
    netif_set_igmp_mac_filter(netif, igmp_mac_filter);
#endif

#if LWIP_IPV6 && LWIP_IPV6_MLD
    netif_set_mld_mac_filter(netif, mld_mac_filter);
#endif

    /* Set PHY */
    DM9051_PHY_Mode_Set();

    /* set mac address */
    for (i = 0, oft = DM9051_PAR; i < 6; i++, oft++)
    {
        DM9051_Write_Reg(oft, netif->hwaddr[i]);
    }

    uint8_t mac[6];
    for (i = 0, oft = DM9051_PAR; i < sizeof(mac); i++, oft++)
    {
        mac[i] = DM9051_Read_Reg(oft);
    }
    UART_Printf("MAC: %02X-%02X-%02X-%02X-%02X-%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    for (i = 0, oft = DM9051_MAR; i < 8; i++, oft++)
    {
        DM9051_Write_Reg(oft, 0x00);
    }
    UART_Printf("Clean Multicast Address Hash Table\n");

#if (LWIP_IPV4 && LWIP_IGMP) || (LWIP_IPV6 && LWIP_IPV6_MLD)
    ETH_HashTableHigh = 0;
    ETH_HashTableLow = 0;
#endif
    
    /* Activate DM9051 */
    DM9051_Soft_Reset();

    DM9051_Write_Reg(DM9051_IMR, DM9051_IMR_SET); // Re-enable interrupt mask
}

void ethernetif_input(struct netif *netif)
{
  /* move received packet into a new pbuf */
  low_level_input(netif);
}

/**
  * @brief Returns the current state
  *
  * @param None
  * @return 0 not initialized else 1
  */
uint8_t ethernetif_is_init(void)
{
  return ETH_Init;
}

/**
  * @brief Should be called at the beginning of the program to set up the
  * network interface. It calls the function low_level_init() to do the
  * actual setup of the hardware.
  *
  * This function should be passed as a parameter to netif_add().
  *
  * @param netif the lwip network interface structure for this ethernetif
  * @return ERR_OK if the loopif is initialized
  *         ERR_MEM if private data couldn't be allocated
  *         any other err_t on error
  */
err_t ethernetif_init(struct netif *netif)
{
  LWIP_ASSERT("netif != NULL", (netif != NULL));

#if LWIP_NETIF_HOSTNAME
  /* Initialize interface hostname */
  netif->hostname = "NeonRT";
#endif /* LWIP_NETIF_HOSTNAME */

  netif->name[0] = IFNAME0;
  netif->name[1] = IFNAME1;
  /* We directly use etharp_output() here to save a function call.
   * You can instead declare your own function an call etharp_output()
   * from it if you have to do some checks before sending (e.g. if link
   * is available...) */
  netif->output = etharp_output;
  netif->linkoutput = low_level_output;

  /* initialize the hardware */
  low_level_init(netif);

  ETH_Init = true;

  return ERR_OK;
}

/**
  * @brief  Returns the current time in milliseconds
  *         when LWIP_TIMERS == 1 and NO_SYS == 1
  * @param  None
  * @retval Current Time value
  */
u32_t sys_now(void)
{
  return HAL_GetTick();
}

/**
  * @brief  This function sets the netif link status.
  * @param  netif: the network interface
  * @retval None
  */
void ethernetif_set_link(struct netif *netif)
{
  uint8_t nsr_reg;
  nsr_reg = DM9051_Read_Reg(DM9051_NSR);
  if (nsr_reg & NSR_LINKST)
  {
      uint8_t lnk_status;
      uint8_t ncr_reg;

      ncr_reg = DM9051_Read_Reg(DM9051_NCR) & NCR_FDX;
      nsr_reg = DM9051_Read_Reg(DM9051_NSR) & (NSR_SPEED | NSR_LINKST);

      lnk_status = nsr_reg | ncr_reg;
      //UART_Printf("[%s L%d] DM9051_NSR=0x%08X", __FUNCTION__, __LINE__, lnk_status);
      switch (lnk_status)
      {
      case (NSR_LINKST):
          //UART_Printf("link up phy 100M hal duplex!", __FUNCTION__, __LINE__);
          break;
      case (NSR_LINKST | NCR_FDX):
          //UART_Printf("link up phy 100M full duplex!", __FUNCTION__, __LINE__);
          break;
      case (NSR_SPEED | NSR_LINKST):
          //UART_Printf("link up phy 10M hal duplex!", __FUNCTION__, __LINE__);
          break;
      case (NSR_SPEED | NSR_LINKST | NCR_FDX):
          //UART_Printf("link up phy 10M full duplex!", __FUNCTION__, __LINE__);
          break;

      default:
          break;
      }
#if LWIP_IGMP
    if (!(netif->flags & NETIF_FLAG_IGMP)) {
      netif->flags |= NETIF_FLAG_IGMP;
      igmp_init();
      igmp_start(netif);
    }
#endif
    netif_set_link_up(netif);
  }
  else
  {
      //UART_Printf("link down!\n", __FUNCTION__, __LINE__);
      netif_set_link_down(netif);
  }
}

void ethernetif_update_config(struct netif *netif)
{
  uint32_t regvalue = 0;

  if (netif_is_link_up(netif)) {
  } else {
  }

  ethernetif_notify_conn_changed(netif);
}

__attribute__((weak)) void ethernetif_notify_conn_changed(struct netif *netif)
{
  /* NOTE : This is function clould be implemented in user file
            when the callback is needed,
  */
  UNUSED(netif);
}

void ethernetif_set_mac_addr(const uint8_t *mac)
{
  if (mac != NULL) {
    memcpy(macaddress, mac, 6);
  }
}

#if LWIP_IPV6 && LWIP_IPV6_MLD
static err_t mld_mac_filter( struct netif *netif, const ip6_addr_t *ip6_addr, netif_mac_filter_action action)
{
    uint8_t mac[6];
    const uint8_t *p = (const uint8_t *)&ip6_addr->addr[3];
    struct rt_dm9051_eth *eth = (struct rt_dm9051_eth *)netif->state;

    mac[0] = 0x33;
    mac[1] = 0x33;
    mac[2] = *(p+0);
    mac[3] = *(p+1);
    mac[4] = *(p+2);
    mac[5] = *(p+3);

    dm9051_register_multicast_address(mac, action);

    UART_Printf("%s %s %s ",
             __FUNCTION__, (action==NETIF_ADD_MAC_FILTER)?"add":"del", ip6addr_ntoa(ip6_addr));
    UART_Printf("%02X:%02X:%02X:%02X:%02X:%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    return 0;
}
#endif /* LWIP_IPV6 && LWIP_IPV6_MLD */

#if LWIP_IGMP
err_t igmp_mac_filter(struct netif *netif, const ip4_addr_t *ip4_addr, enum netif_mac_filter_action action)
{
    uint8_t mac[6];
    const uint8_t *p = (const uint8_t *)ip4_addr;

    mac[0] = 0x01;
    mac[1] = 0x00;
    mac[2] = 0x5E;
    mac[3] = *(p+1) & 0x7F;
    mac[4] = *(p+2);
    mac[5] = *(p+3);

    register_multicast_address(mac);

    UART_Printf("%s %s %s ",
            __FUNCTION__, (action==NETIF_ADD_MAC_FILTER)?"add":"del", ip4addr_ntoa(ip4_addr));
    UART_Printf("%02X:%02X:%02X:%02X:%02X:%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    return 0;
}

void dm9051_register_multicast_address(const uint8_t *mac, enum netif_mac_filter_action action)
{
    uint32_t crc;
    uint8_t hash;
    uint8_t hash_group;

    /* calculate crc32 value of mac address */
    crc = DM9051_CRC32_LE(mac, 6);

    hash = crc & 0x3F;
    UART_Printf("register_%s multicast_address crc: %08X hash: %02X\n",
          ((action) ? "add" : "del"), crc, hash);

    hash_group = hash / 8;

    if (hash > 31)
    {
        if (action) // NETIF_ADD_MAC_FILTER
        {
            ETH_HashTableHigh |= 1 << (hash - 32);
        }
        else // NETIF_DEL_MAC_FILTER
        {
            ETH_HashTableHigh &= ~(1 << (hash - 32));
        }
        DM9051_Write_Reg(DM9051_MAR + hash_group, (ETH_HashTableHigh >> (hash_group - 4) * 8) & 0xff);
    }
    else
    {
        if (action) // NETIF_ADD_MAC_FILTER
        {
            ETH_HashTableLow |= 1 << hash;
        }
        else // NETIF_DEL_MAC_FILTER
        {
            ETH_HashTableLow &= ~(1 << hash);
        }
        DM9051_Write_Reg(DM9051_MAR + hash_group, (ETH_HashTableLow >> (hash_group * 8)) & 0xff);
    }
    /*
    {
        UART_Printf("HashTableHigh %08lx , HashTableLow %08lx ",
                eth->HashTableHigh , eth->HashTableLow );
        uint8_t mar[8];
        uint8_t i, oft;
        for (i = 0, oft = DM9051_MAR; i < sizeof(mar); i++, oft++)
        {
            mar[i] = DM9051_Read_Reg(oft);
        }
        UART_Printf("MAR: %02X-%02X-%02X-%02X-%02X-%02X-%02X-%02X",
                mar[0], mar[1], mar[2], mar[3], mar[4], mar[5], mar[6], mar[7]);
    }
    */
}
void register_multicast_address(const uint8_t *mac)
{
  dm9051_register_multicast_address(mac, NETIF_ADD_MAC_FILTER);
}
#endif /* LWIP_IGMP */

#if NO_SYS
/**
* @brief  Enable the timer used to call ethernet scheduler function at regular
*         interval.
* @param  None
* @retval None
*/
/**
 * @brief 配置定时器以 1ms 的间隔触发中断
 */
TIM_HandleTypeDef htim; // 定时器句柄

scheduler_poll_CB scheduler_callback = NULL;

/**
 * @brief 定时器中断回调函数
 */
void TIM2_IRQHandler()
{
  __HAL_TIM_CLEAR_FLAG(&htim, TIM_FLAG_UPDATE); // 清除更新标志位
  if(scheduler_callback!=NULL)
  {
    scheduler_callback(); // 调用调度回调函数
  }
}

void ethernetif_scheduler_gen_event()
{
  __HAL_TIM_CLEAR_FLAG(&htim, TIM_FLAG_UPDATE); // 清除更新标志位
  HAL_TIM_GenerateEvent(&htim, TIM_EVENTSOURCE_UPDATE); // 手动触发更新事件
}

void ethernetif_scheduler_config(scheduler_poll_CB poll_cb)
{
    /* 配置定时器时钟 */
    __HAL_RCC_TIM2_CLK_ENABLE(); // 启用 TIM2 时钟

    /* 定时器配置 */
    htim.Instance = TIM2;                 // 使用 TIM2
    htim.Init.Prescaler = (SystemCoreClock / 1000000) - 1; // 将时钟频率分频到 1MHz
    htim.Init.CounterMode = TIM_COUNTERMODE_UP; // 向上计数模式
    htim.Init.Period = 10000 - 1;          // 设置自动重装值为 1000，对应 1ms
    htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1; // 时钟不分频
    htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE; // 自动重装载预加载

    scheduler_callback = poll_cb;

    if (HAL_TIM_Base_Init(&htim) != HAL_OK)
    {
      while(1);
    }

    /* 配置中断优先级并启用中断 */
    HAL_NVIC_SetPriority(TIM2_IRQn, ETH_TIM_IRQ_PRIO, ETH_TIM_IRQ_SUBPRIO); // 设置中断优先级
    HAL_NVIC_EnableIRQ(TIM2_IRQn); // 启用 TIM2 中断

    /* 启动定时器中断 */
    __HAL_TIM_CLEAR_FLAG(&htim, TIM_FLAG_UPDATE); // 清除更新标志位
    if (HAL_TIM_Base_Start_IT(&htim) != HAL_OK)
    {
      while(1);
    }
}
#endif

uint32_t ethernetif_get_tick(void)
{
  return sys_now();
}

void get_hardware_mac(uint8_t *mac) {
    // 使用 STM32 的唯一 ID 生成 MAC 地址
    uint32_t baseUID = *(uint32_t *)UID_BASE;
    mac[0] = 0x00;
    mac[1] = 0x60;
    mac[2] = 0x6e;
    mac[3] = (baseUID & 0x00FF0000) >> 16;
    mac[4] = (baseUID & 0x0000FF00) >> 8;
    mac[5] = (baseUID & 0x000000FF);
}

#ifdef __cplusplus
}
#endif
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
