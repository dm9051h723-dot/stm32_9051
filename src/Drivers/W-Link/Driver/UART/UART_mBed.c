
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdarg.h>

#include "pinmap.h"
#include "serial_api.h"
//#include "serial_ex_api.h"

#include "NeonRTOS.h"

#include "UART_Pin.h"

#include "UART.h"

static int UART_BaudRate[hwUART_Index_MAX] = {0};

static serial_t uart_sobj[hwUART_Index_MAX];

hwUART_OpResult UART_Open(hwUART_Index index, uint32_t baudrate, bool rts_cts)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }
    
    if(rts_cts)
    {
        if(UART_RTS_Pins[index]==NC || UART_CTS_Pins[index]==NC)
        {
            return hwUART_Unsupport;
        }
    }

    UART_BaudRate[index] = baudrate;
    
    serial_init(&uart_sobj[index], GPIO_Map_Soc_Pin(UART_TX_Pins[index]), GPIO_Map_Soc_Pin(UART_RX_Pins[index]));
    
    serial_baud(&uart_sobj[index], baudrate*3);
    serial_format(&uart_sobj[index], 8, ParityNone, 1);

    // set flow control, only support RTS and CTS concurrent mode
    // rxflow and tx flow is fixed by hardware
    
    if(rts_cts)
    {
        pin_mode(UART_CTS_Pins[index], PullDown); //init CTS in low
        serial_set_flow_control(&uart_sobj[index], FlowControlRTSCTS, GPIO_Map_Soc_Pin(UART_RTS_Pins[index]), GPIO_Map_Soc_Pin(UART_CTS_Pins[index]));
    }
    else{
        serial_set_flow_control(&uart_sobj[index], FlowControlNone, NC, NC);
    }
    
    return hwUART_OK;
}

hwUART_OpResult UART_Open_Specific_Format(hwUART_Index index, uint32_t baudrate, bool rts_cts, uint8_t data_bits, UART_Parity parity, uint8_t stop_bits)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }
  
    if(parity>=UART_Parity_MAX)
    {
        return hwUART_InvalidParameter;
    }
    
    if(stop_bits!=1 && stop_bits!=2)
    {
        return hwUART_InvalidParameter;
    }
    
    if(data_bits!=7 && data_bits!=8 && data_bits!=9)
    {
        return hwUART_InvalidParameter;
    }
    
    if(rts_cts)
    {
        if(UART_RTS_Pins[index]==NC || UART_CTS_Pins[index]==NC)
        {
            return hwUART_Unsupport;
        }
    }

    UART_BaudRate[index] = baudrate;
    
    SerialParity serial_parity;
    switch(parity)
    {
    case UART_Parity_None:
      serial_parity = ParityNone;
      break;
    case UART_Parity_Odd:
      serial_parity = ParityOdd;
      break;
    case UART_Parity_Even:
      serial_parity = ParityEven;
      break;
    }

    serial_init(&uart_sobj[index], GPIO_Map_Soc_Pin(UART_TX_Pins[index]), GPIO_Map_Soc_Pin(UART_RX_Pins[index]));
    
    serial_baud(&uart_sobj[index], baudrate*3);
    serial_format(&uart_sobj[index], data_bits, serial_parity, stop_bits);

    // set flow control, only support RTS and CTS concurrent mode
    // rxflow and tx flow is fixed by hardware
    if(rts_cts)
    {
        pin_mode(UART_CTS_Pins[index], PullDown); //init CTS in low
        serial_set_flow_control(&uart_sobj[index], FlowControlRTSCTS, GPIO_Map_Soc_Pin(UART_RTS_Pins[index]), GPIO_Map_Soc_Pin(UART_CTS_Pins[index]));
    }
    else{
        serial_set_flow_control(&uart_sobj[index], FlowControlNone, NC, NC);
    }
    
    return hwUART_OK;
}

hwUART_OpResult UART_Close(hwUART_Index index)
{
    serial_free(&uart_sobj[index]);
    
    return hwUART_OK;
}

hwUART_OpResult UART_Read(hwUART_Index index, uint8_t* data_rd, size_t size, uint32_t timeoutMs)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }
    
    if(data_rd==NULL)
    {
        return hwUART_InvalidParameter;
    }
    
    float wait_ms_f = ((float)size)/((float)UART_BaudRate[index]/8/1000);
    NeonRTOS_Time_t wait_ms;
    
    if(timeoutMs==NEONRT_WAIT_FOREVER){wait_ms = NEONRT_WAIT_FOREVER;}
    else if(timeoutMs==NEONRT_NO_WAIT){wait_ms = NEONRT_NO_WAIT;}
    else{ wait_ms = ((int)wait_ms_f) + timeoutMs + 1;}
    
    uint16_t recv_bytes = 0;

    for(recv_bytes = 0; recv_bytes<size; recv_bytes++)
    {
        uint32_t waitMs = 0;
        while(!serial_readable(&uart_sobj[index]))
        {
            NeonRTOS_Sleep(1);
            waitMs++;
            if(serial_readable(&uart_sobj[index]))
            {
                break;
            }
            if(waitMs>=timeoutMs)
            {
                return hwUART_Busy;
            }
        }
        data_rd[recv_bytes] = serial_getc(&uart_sobj[index]);
    }
    
    return (hwUART_OpResult)recv_bytes;
}

hwUART_OpResult UART_GetChar(hwUART_Index index, uint8_t* char_rd, uint32_t timeoutMs)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }
    
    if(char_rd==NULL)
    {
        return hwUART_InvalidParameter;
    }
    
    return UART_Read(index, char_rd, 1, timeoutMs);
}

hwUART_OpResult UART_Write(hwUART_Index index, uint8_t* data_wr, size_t size, uint32_t timeoutMs)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }

    float wait_ms_f = ((float)size)/((float)UART_BaudRate[index]/8/1000);
    NeonRTOS_Time_t wait_ms;
    
    if(timeoutMs==NEONRT_WAIT_FOREVER){wait_ms = NEONRT_WAIT_FOREVER;}
    else if(timeoutMs==NEONRT_NO_WAIT){wait_ms = NEONRT_NO_WAIT;}
    else{ wait_ms = ((int)wait_ms_f) + timeoutMs + 1;}
    
    uint16_t send_bytes = 0;
    
    for(send_bytes = 0; send_bytes<size; send_bytes++)
    {
        uint32_t waitMs = 0;
        while(!serial_writable(&uart_sobj[index]))
        {
            NeonRTOS_Sleep(1);
            waitMs++;
            if(serial_writable(&uart_sobj[index]))
            {
                break;
            }
            if(waitMs>=timeoutMs)
            {
                return hwUART_Busy;
            }
        }
        serial_putc(&uart_sobj[index], data_wr[send_bytes]);
    }
    
    return send_bytes;
}

hwUART_OpResult UART_PutChar(hwUART_Index index, uint8_t char_wr, uint32_t timeoutMs)
{
    if(index>=hwUART_Index_MAX)
    {
        return hwUART_InvalidParameter;
    }
    
    return UART_Write(index, &char_wr, 1, timeoutMs);
}

void UART_Printf(const char *format, ...) {
    char buffer[256];
    va_list args;

    va_start(args, format);
    int len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    NeonRTOS_EnterCritical();

    for(int i = 0; i<len; i++)
    {
        serial_putc(&uart_sobj[LOG_UART_INDEX], buffer[i]);
        while(!serial_writable(&uart_sobj[LOG_UART_INDEX]));
    }

    NeonRTOS_ExitCritical(0);
}