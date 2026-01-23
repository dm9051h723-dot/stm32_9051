
#ifndef UART_PIN_STM32H723xx_H
#define UART_PIN_STM32H723xx_H

#include "UART/UART_Index.h"

#include "GPIO/GPIO.h"

#if defined(CONFIG_UART0_TX_PIN_ALT0)
#define UART0_TX		        hwGPIO_Pin_B6
#define UART0_TX_AF	     	    GPIO_AF7_USART1
#elif defined(CONFIG_UART0_TX_PIN_ALT1)
#define UART0_TX		        hwGPIO_Pin_B14
#define UART0_TX_AF	     	    GPIO_AF4_USART1
#else
#define UART0_TX		        hwGPIO_Pin_A9
#define UART0_TX_AF	     	    GPIO_AF7_USART1
#endif
#if defined(CONFIG_UART0_RX_PIN_ALT0)
#define UART0_RX		        hwGPIO_Pin_B7
#define UART0_RX_AF	     	    GPIO_AF7_USART1
#elif defined(CONFIG_UART0_RX_PIN_ALT1)
#define UART0_RX		        hwGPIO_Pin_B15
#define UART0_RX_AF	     	    GPIO_AF4_USART1
#else
#define UART0_RX		        hwGPIO_Pin_A10
#define UART0_RX_AF	     	    GPIO_AF7_USART1
#endif
#define UART0_RTS		        hwGPIO_Pin_A12
#define UART0_RTS_AF		    GPIO_AF7_USART1
#define UART0_CTS	         	hwGPIO_Pin_A11
#define UART0_CTS_AF	        GPIO_AF7_USART1

#ifndef CONFIG_UART1_TX_PIN_ALT
#define UART1_TX		        hwGPIO_Pin_A2
#define UART1_TX_AF	     	    GPIO_AF7_USART2
#else //CONFIG_UART1_TX_PIN_ALT
#define UART1_TX		        hwGPIO_Pin_D5
#define UART1_TX_AF	     	    GPIO_AF7_USART2
#endif //CONFIG_UART1_TX_PIN_ALT
#ifndef CONFIG_UART1_RX_PIN_ALT
#define UART1_RX		        hwGPIO_Pin_A3
#define UART1_RX_AF	     	    GPIO_AF7_USART2
#else //CONFIG_UART1_RX_PIN_ALT
#define UART1_RX		        hwGPIO_Pin_D6
#define UART1_RX_AF	     	    GPIO_AF7_USART2
#endif //CONFIG_UART1_RX_PIN_ALT
#ifndef CONFIG_UART1_RTS_PIN_ALT
#define UART1_RTS		        hwGPIO_Pin_A1
#define UART1_RTS_AF	     	GPIO_AF7_USART2
#else //CONFIG_UART1_RTS_PIN_ALT
#define UART1_RTS	         	hwGPIO_Pin_D4
#define UART1_RTS_AF	     	GPIO_AF7_USART2
#endif //CONFIG_UART1_RTS_PIN_ALT
#ifndef CONFIG_UART1_CTS_PIN_ALT
#define UART1_CTS	         	hwGPIO_Pin_A0
#define UART1_CTS_AF	     	GPIO_AF7_USART2
#else //CONFIG_UART1_CTS_PIN_ALT
#define UART1_CTS	        	hwGPIO_Pin_D3
#define UART1_CTS_AF	     	GPIO_AF7_USART2
#endif //CONFIG_UART1_CTS_PIN_ALT

#if defined(CONFIG_UART2_TX_PIN_ALT0)
#define UART2_TX		        hwGPIO_Pin_B10
#define UART2_TX_AF	     	    GPIO_AF7_USART3
#elif defined(CONFIG_UART2_TX_PIN_ALT1)
#define UART2_TX		        hwGPIO_Pin_C10
#define UART2_TX_AF	     	    GPIO_AF7_USART3
#else
#define UART2_TX		        hwGPIO_Pin_D8
#define UART2_TX_AF	     	    GPIO_AF7_USART3
#endif
#if defined(CONFIG_UART2_RX_PIN_ALT0)
#define UART2_RX		        hwGPIO_Pin_B11
#define UART2_RX_AF	     	    GPIO_AF7_USART3
#elif defined(CONFIG_UART2_RX_PIN_ALT1)
#define UART2_RX		        hwGPIO_Pin_C11
#define UART2_RX_AF	     	    GPIO_AF7_USART3
#else
#define UART2_RX		        hwGPIO_Pin_D9
#define UART2_RX_AF	     	    GPIO_AF7_USART3
#endif
#ifndef CONFIG_UART2_RTS_PIN_ALT
#define UART2_RTS		        hwGPIO_Pin_B14
#define UART2_RTS_AF	     	GPIO_AF7_USART3
#else //CONFIG_UART2_RTS_PIN_ALT
#define UART2_RTS	         	hwGPIO_Pin_D12
#define UART2_RTS_AF	     	GPIO_AF7_USART3
#endif //CONFIG_UART2_RTS_PIN_ALT
#ifndef CONFIG_UART2_CTS_PIN_ALT
#define UART2_CTS	         	hwGPIO_Pin_B13
#define UART2_CTS_AF	     	GPIO_AF7_USART3
#else //CONFIG_UART2_CTS_PIN_ALT
#define UART2_CTS	        	hwGPIO_Pin_D11
#define UART2_CTS_AF	     	GPIO_AF7_USART3
#endif //CONFIG_UART2_CTS_PIN_ALT

#if defined(CONFIG_UART3_TX_PIN_ALT0)
#define UART3_TX		        hwGPIO_Pin_A0
#define UART3_TX_AF	     	    GPIO_AF8_UART4
#elif defined(CONFIG_UART3_TX_PIN_ALT1)
#define UART3_TX		        hwGPIO_Pin_A12
#define UART3_TX_AF	     	    GPIO_AF6_UART4
#elif defined(CONFIG_UART3_TX_PIN_ALT2)
#define UART3_TX		        hwGPIO_Pin_C10
#define UART3_TX_AF	     	    GPIO_AF8_UART4
#elif defined(CONFIG_UART3_TX_PIN_ALT3)
#define UART3_TX		        hwGPIO_Pin_D1
#define UART3_TX_AF	     	    GPIO_AF8_UART4
#else
#define UART3_TX		        hwGPIO_Pin_B9
#define UART3_TX_AF	     	    GPIO_AF8_UART4
#endif
#if defined(CONFIG_UART3_RX_PIN_ALT0)
#define UART3_RX		        hwGPIO_Pin_A1
#define UART3_RX_AF	     	    GPIO_AF8_UART4
#elif defined(CONFIG_UART3_RX_PIN_ALT1)
#define UART3_RX		        hwGPIO_Pin_A11
#define UART3_RX_AF	     	    GPIO_AF6_UART4
#elif defined(CONFIG_UART3_RX_PIN_ALT2)
#define UART3_RX		        hwGPIO_Pin_C11
#define UART3_RX_AF	     	    GPIO_AF8_UART4
#elif defined(CONFIG_UART3_RX_PIN_ALT3)
#define UART3_RX		        hwGPIO_Pin_D0
#define UART3_RX_AF	     	    GPIO_AF8_UART4
#else
#define UART3_RX		        hwGPIO_Pin_B8
#define UART3_RX_AF	     	    GPIO_AF8_UART4
#endif
#if defined(CONFIG_UART3_RTS_PIN_ALT)
#define UART3_RTS		        hwGPIO_Pin_B14
#define UART3_RTS_AF	        GPIO_AF8_UART4
#else
#define UART3_RTS		        hwGPIO_Pin_A15
#define UART3_RTS_AF	        GPIO_AF8_UART4
#endif
#if defined(CONFIG_UART3_CTS_PIN_ALT)
#define UART3_CTS		        hwGPIO_Pin_B15
#define UART3_CTS_AF	        GPIO_AF8_UART4
#else
#define UART3_CTS		        hwGPIO_Pin_B0
#define UART3_CTS_AF	        GPIO_AF8_UART4
#endif

#if defined(CONFIG_UART4_TX_PIN_ALT0)
#define UART4_TX		        hwGPIO_Pin_C12
#define UART4_TX_AF	            GPIO_AF8_UART5
#elif defined(CONFIG_UART4_TX_PIN_ALT1)
#define UART4_TX		        hwGPIO_Pin_B6
#define UART4_TX_AF	            GPIO_AF14_UART5
#else
#define UART4_TX		        hwGPIO_Pin_B13
#define UART4_TX_AF	            GPIO_AF14_UART5
#endif
#if defined(CONFIG_UART4_RX_PIN_ALT0)
#define UART4_RX		        hwGPIO_Pin_D2
#define UART4_RX_AF	            GPIO_AF8_UART5
#elif defined(CONFIG_UART4_RX_PIN_ALT1)
#define UART4_RX		        hwGPIO_Pin_B5
#define UART4_RX_AF	            GPIO_AF14_UART5
#else
#define UART4_RX		        hwGPIO_Pin_B12
#define UART4_RX_AF	            GPIO_AF14_UART5
#endif
#define UART4_RTS		        hwGPIO_Pin_C8
#define UART4_RTS_AF	        GPIO_AF8_UART5
#define UART4_CTS		        hwGPIO_Pin_C9
#define UART4_CTS_AF	        GPIO_AF8_UART5

#ifndef CONFIG_UART5_TX_PIN_ALT
#define UART5_TX		        hwGPIO_Pin_C6
#define UART5_TX_AF	            GPIO_AF7_USART6
#else //CONFIG_UART5_TX_PIN_ALT
#define UART5_TX		        hwGPIO_Pin_G14
#define UART5_TX_AF	            GPIO_AF7_USART6
#endif //CONFIG_UART5_TX_PIN_ALT
#ifndef CONFIG_UART5_RX_PIN_ALT
#define UART5_RX		        hwGPIO_Pin_C7
#define UART5_RX_AF	            GPIO_AF7_USART6
#else //CONFIG_UART5_RX_PIN_ALT
#define UART5_RX		        hwGPIO_Pin_G9
#define UART5_RX_AF	            GPIO_AF7_USART6
#endif //CONFIG_UART5_RX_PIN_ALT
#ifndef CONFIG_UART5_RTS_PIN_ALT
#define UART5_RTS		        hwGPIO_Pin_G8
#define UART5_RTS_AF	        GPIO_AF7_USART6
#else //CONFIG_UART5_RTS_PIN_ALT
#define UART5_RTS	         	hwGPIO_Pin_G12
#define UART5_RTS_AF	        GPIO_AF7_USART6
#endif //CONFIG_UART5_RTS_PIN_ALT
#ifndef CONFIG_UART5_CTS_PIN_ALT
#define UART5_CTS	         	hwGPIO_Pin_G13
#define UART5_CTS_AF	        GPIO_AF7_USART6
#else //CONFIG_UART5_CTS_PIN_ALT
#define UART5_CTS	        	hwGPIO_Pin_G15
#define UART5_CTS_AF	        GPIO_AF7_USART6
#endif //CONFIG_UART5_CTS_PIN_ALT

#if defined(CONFIG_UART6_TX_PIN_ALT0)
#define UART6_TX		        hwGPIO_Pin_F7
#define UART6_TX_AF	            GPIO_AF7_UART7
#elif defined(CONFIG_UART6_TX_PIN_ALT1)
#define UART6_TX		        hwGPIO_Pin_A15
#define UART6_TX_AF	            GPIO_AF11_UART7
#elif defined(CONFIG_UART6_TX_PIN_ALT2)
#define UART6_TX		        hwGPIO_Pin_B4
#define UART6_TX_AF	            GPIO_AF11_UART7
#else
#define UART6_TX		        hwGPIO_Pin_E8
#define UART6_TX_AF	            GPIO_AF7_UART7
#endif
#if defined(CONFIG_UART6_RX_PIN_ALT0)
#define UART6_RX		        hwGPIO_Pin_F6
#define UART6_RX_AF	            GPIO_AF7_UART7
#elif defined(CONFIG_UART6_RX_PIN_ALT1)
#define UART6_RX		        hwGPIO_Pin_A8
#define UART6_RX_AF	            GPIO_AF11_UART7
#elif defined(CONFIG_UART6_RX_PIN_ALT2)
#define UART6_RX		        hwGPIO_Pin_B3
#define UART6_RX_AF	            GPIO_AF11_UART7
#else
#define UART6_RX		        hwGPIO_Pin_E7
#define UART6_RX_AF	            GPIO_AF7_UART7
#endif
#if defined(CONFIG_UART6_RTS_PIN_ALT)
#define UART6_RTS		        hwGPIO_Pin_F8
#define UART6_RTS_AF	        GPIO_AF7_UART7
#else
#define UART6_RTS		        hwGPIO_Pin_E9
#define UART6_RTS_AF	        GPIO_AF7_UART7
#endif
#if defined(CONFIG_UART6_CTS_PIN_ALT)
#define UART6_CTS		        hwGPIO_Pin_F9
#define UART6_CTS_AF	        GPIO_AF7_UART7
#else
#define UART6_CTS		        hwGPIO_Pin_E10
#define UART6_CTS_AF	        GPIO_AF7_UART7
#endif

#define UART7_TX		        hwGPIO_Pin_E1
#define UART7_TX_AF		        GPIO_AF8_UART8
#define UART7_RX		        hwGPIO_Pin_E0
#define UART7_RX_AF		        GPIO_AF8_UART8
#define UART7_RTS		        hwGPIO_Pin_D15
#define UART7_RTS_AF		    GPIO_AF8_UART8
#define UART7_CTS	        	hwGPIO_Pin_D14
#define UART7_CTS_AF	        GPIO_AF8_UART8

#ifndef CONFIG_UART8_TX_PIN_ALT
#define UART8_TX	        	hwGPIO_Pin_G1
#define UART8_TX_AF	            GPIO_AF11_UART9
#else //CONFIG_UART8_TX_PIN_ALT
#define UART8_TX	         	hwGPIO_Pin_D15
#define UART8_TX_AF	            GPIO_AF11_UART9
#endif //CONFIG_UART8_TX_PIN_ALT
#ifndef CONFIG_UART8_RX_PIN_ALT
#define UART8_RX	        	hwGPIO_Pin_G0
#define UART8_RX_AF	            GPIO_AF11_UART9
#else //CONFIG_UART8_RX_PIN_ALT
#define UART8_RX	         	hwGPIO_Pin_D14
#define UART8_RX_AF	            GPIO_AF11_UART9
#endif //CONFIG_UART8_RX_PIN_ALT
#define UART8_RTS		        hwGPIO_Pin_D13
#define UART8_RTS_AF	        GPIO_AF11_UART9
#define UART8_CTS	        	hwGPIO_Pin_D0
#define UART8_CTS_AF	        GPIO_AF11_UART9

#ifndef CONFIG_UART9_TX_PIN_ALT
#define UART9_TX	        	hwGPIO_Pin_E3
#define UART9_TX_AF             GPIO_AF11_USART10
#else //CONFIG_UART9_TX_PIN_ALT
#define UART9_TX	         	hwGPIO_Pin_G12
#define UART9_TX_AF             GPIO_AF4_USART10
#endif //CONFIG_UART9_TX_PIN_ALT
#ifndef CONFIG_UART9_RX_PIN_ALT
#define UART9_RX	        	hwGPIO_Pin_E2
#define UART9_RX_AF             GPIO_AF4_USART10
#else //CONFIG_UART9_RX_PIN_ALT
#define UART9_RX	         	hwGPIO_Pin_G11
#define UART9_RX_AF             GPIO_AF4_USART10
#endif //CONFIG_UART9_RX_PIN_ALT
#define UART9_RTS		        hwGPIO_Pin_G14
#define UART9_RTS_AF            GPIO_AF4_USART10
#define UART9_CTS	        	hwGPIO_Pin_G13
#define UART9_CTS_AF            GPIO_AF4_USART10

typedef struct { 
    hwGPIO_Pin tx_pin;
    uint32_t tx_af;
    hwGPIO_Pin rx_pin;
    uint32_t rx_af;
    hwGPIO_Pin rts_pin; // 可為 NC
    uint32_t rts_af;
    hwGPIO_Pin cts_pin; // 可為 NC
    uint32_t cts_af;
} UART_Pin_Def;

UART_Pin_Def UART_Pin_Def_List[hwUART_Index_MAX] = 
{
    {
        .tx_pin = UART0_TX,
        .tx_af = GPIO_AF7_USART1,
        .rx_pin = UART0_RX,
        .rx_af = GPIO_AF7_USART1,
        .rts_pin = UART0_RTS,
        .rts_af = GPIO_AF7_USART1,
        .cts_pin = UART0_CTS,
        .cts_af = GPIO_AF7_USART1,
    },
    {
        .tx_pin = UART1_TX,
        .tx_af = GPIO_AF7_USART2,
        .rx_pin = UART1_RX,
        .rx_af = GPIO_AF7_USART2,
        .rts_pin = UART1_RTS,
        .rts_af = GPIO_AF7_USART2,
        .cts_pin = UART1_CTS,
        .cts_af = GPIO_AF7_USART2,
    },
    {
        .tx_pin = UART2_TX,
        .tx_af = GPIO_AF7_USART3,
        .rx_pin = UART2_RX,
        .rx_af = GPIO_AF7_USART3,
        .rts_pin = UART2_RTS,
        .rts_af = GPIO_AF7_USART3,
        .cts_pin = UART2_CTS,
        .cts_af = GPIO_AF7_USART3,
    },
    {
        .tx_pin = UART3_TX,
        .tx_af = GPIO_AF8_UART4,
        .rx_pin = UART3_RX,
        .rx_af = GPIO_AF8_UART4,
        .rts_pin = UART3_RTS,
        .rts_af = GPIO_AF8_UART4,
        .cts_pin = UART3_CTS,
        .cts_af = GPIO_AF8_UART4,
    },
    {
        .tx_pin = UART4_TX,
        .tx_af = GPIO_AF8_UART5,
        .rx_pin = UART4_RX,
        .rx_af = GPIO_AF8_UART5,
        .rts_pin = UART4_RTS,
        .rts_af = GPIO_AF8_UART5,
        .cts_pin = UART4_CTS,
        .cts_af = GPIO_AF8_UART5,
    },
    {
        .tx_pin = UART5_TX,
        .tx_af = GPIO_AF7_USART6,
        .rx_pin = UART5_RX,
        .rx_af = GPIO_AF7_USART6,
        .rts_pin = UART5_RTS,
        .rts_af = GPIO_AF7_USART6,
        .cts_pin = UART5_CTS,
        .cts_af = GPIO_AF7_USART6,
    },
    {
        .tx_pin = UART6_TX,
        .tx_af = GPIO_AF7_UART7,
        .rx_pin = UART6_RX,
        .rx_af = GPIO_AF7_UART7,
        .rts_pin = UART6_RTS,
        .rts_af = GPIO_AF7_UART7,
        .cts_pin = UART6_CTS,
        .cts_af = GPIO_AF7_UART7,
    },
    {
        .tx_pin = UART7_TX,
        .tx_af = GPIO_AF8_UART8,
        .rx_pin = UART7_RX,
        .rx_af = GPIO_AF8_UART8,
        .rts_pin = UART7_RTS,
        .rts_af = GPIO_AF8_UART8,
        .cts_pin = UART7_CTS,
        .cts_af = GPIO_AF8_UART8,
    },
#if defined(UART9_BASE)
    {
        .tx_pin = UART8_TX,
        .tx_af = GPIO_AF11_UART9,
        .rx_pin = UART8_RX,
        .rx_af = GPIO_AF11_UART9,
        .rts_pin = UART8_RTS,
        .rts_af = GPIO_AF11_UART9,
        .cts_pin = UART8_CTS,
        .cts_af = GPIO_AF11_UART9,
    },
#endif
#if defined(USART10_BASE)
    {
        .tx_pin = UART9_TX,
        .tx_af = GPIO_AF11_USART10,
        .rx_pin = UART9_RX,
        .rx_af = GPIO_AF4_USART10,
        .rts_pin = UART9_RTS,
        .rts_af = GPIO_AF11_USART10,
        .cts_pin = UART9_CTS,
        .cts_af = GPIO_AF11_USART10,
    },
#endif
};

#endif //UART_PIN_STM32H723xx_H