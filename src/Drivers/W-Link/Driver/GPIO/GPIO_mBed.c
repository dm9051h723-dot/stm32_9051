#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "pinmap.h"
#include "gpio_api.h"
#include "gpio_irq_api.h"
#include "port_api.h"

#include "NeonRTOS.h"

#include "GPIO.h"

static gpio_t gpio_pins[hwGPIO_Pin_MAX];
static gpio_irq_t gpio_irq_pins[hwGPIO_Int_Pin_MAX];

static bool gpio_pin_init_status[hwGPIO_Pin_MAX] = {false};
static hwGPIO_Direction gpio_current_dir[hwGPIO_Int_Pin_MAX] = {hwGPIO_Direction_Input};
static hwGPIO_Pull_Mode gpio_current_mode[hwGPIO_Int_Pin_MAX] = {hwGPIO_Pull_Mode_None};
static GPIO_Interrupt_Event_Handler gpio_irq_handlers[hwGPIO_Int_Pin_MAX];

hwGPIO_OpStatus GPIO_Pin_Init(hwGPIO_Pin pin, hwGPIO_Direction dir, hwGPIO_Pull_Mode pull_mode)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(dir>=hwGPIO_Direction_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(pull_mode>=hwGPIO_Pull_Mode_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    if(gpio_pin_init_status[pin]==true)
    {
      return hwGPIO_PinConflict;
    }
    
    PinDirection pin_dir;
    PinMode pin_pull_mode;
    PinName soc_pin;
    
    soc_pin = GPIO_Map_Soc_Pin(pin);
    if(soc_pin==NC)
    {
      return hwGPIO_InvalidParameter;
    }
    
    switch(dir)
    {
        case hwGPIO_Direction_Input:
            pin_dir = PIN_INPUT;
            break;
        case hwGPIO_Direction_Output:
        case hwGPIO_Direction_Output_Only:
            pin_dir = PIN_OUTPUT;
            break;
    }
    
    switch(pull_mode)
    {
        case hwGPIO_Pull_Mode_None:
            pin_pull_mode = PullNone;
            break;
        case hwGPIO_Pull_Mode_Up:
            pin_pull_mode = PullUp;
            break;
        case hwGPIO_Pull_Mode_Down:
            pin_pull_mode = PullDown;
            break;
        case hwGPIO_Pull_Mode_OpenDrain:
            pin_pull_mode = OpenDrain;
            break;
    }
    
    gpio_init(&gpio_pins[pin], soc_pin);
    gpio_mode(&gpio_pins[pin], pin_pull_mode);
    gpio_dir(&gpio_pins[pin], pin_dir);
    
    gpio_current_dir[pin] = dir;
    gpio_current_mode[pin] = pull_mode;

    gpio_pin_init_status[pin] = true;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_DeInit(hwGPIO_Pin pin)
{
    if(gpio_pin_init_status[pin]==false)
    {
      return hwGPIO_OK;
    }
    
    //gpio_deinit(&gpio_pins[pin]);
    
    gpio_current_dir[pin] = hwGPIO_Direction_Input;
    gpio_current_mode[pin] = hwGPIO_Pull_Mode_None;
    
    gpio_pin_init_status[pin] = false;
    
    return hwGPIO_OK;
}

bool GPIO_Pin_is_Init(hwGPIO_Pin pin)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return false;
    }
    
    return gpio_pin_init_status[pin];
}

hwGPIO_OpStatus GPIO_Pin_Set_Direction(hwGPIO_Pin pin, hwGPIO_Direction dir)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(dir>=hwGPIO_Direction_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    if(gpio_current_dir[pin]==hwGPIO_Direction_Output_Only)
    {
      return hwGPIO_Unsupport;
    }

    PinDirection pin_dir;
    switch(dir)
    {
        case hwGPIO_Direction_Input:
            pin_dir = PIN_INPUT;
            break;
        case hwGPIO_Direction_Output:
            pin_dir = PIN_OUTPUT;
            break;
        case hwGPIO_Direction_Output_Only:
            return hwGPIO_InvalidParameter;
    }
    
    gpio_dir(&gpio_pins[pin], pin_dir);
    
    gpio_current_dir[pin] = dir;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Get_Direction(hwGPIO_Pin pin, hwGPIO_Direction* dir)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(dir==NULL)
    {
      return hwGPIO_InvalidParameter;
    }

    *dir = gpio_current_dir[pin];
  
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Set_PullMode(hwGPIO_Pin pin, hwGPIO_Pull_Mode pull_mode)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(pull_mode>=hwGPIO_Pull_Mode_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    PinMode pin_pull_mode;
  
    switch(pull_mode)
    {
        case hwGPIO_Pull_Mode_None:
            pin_pull_mode = PullNone;
            break;
        case hwGPIO_Pull_Mode_Up:
            pin_pull_mode = PullUp;
            break;
        case hwGPIO_Pull_Mode_Down:
            pin_pull_mode = PullDown;
            break;
    }
    
    gpio_mode(&gpio_pins[pin], pin_pull_mode);

    gpio_current_mode[pin] = pin_pull_mode;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Get_PullMode(hwGPIO_Pin pin, hwGPIO_Pull_Mode* pull_mode)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(pull_mode==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
  
    *pull_mode = gpio_current_mode[pin];
  
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Read(hwGPIO_Pin pin, bool* level)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(level==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(gpio_current_dir[pin]==hwGPIO_Direction_Output_Only)
    {
      return hwGPIO_Unsupport;
    }

    *level = gpio_read(&gpio_pins[pin]);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Write(hwGPIO_Pin pin, bool level)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    if(gpio_current_dir[pin]==hwGPIO_Direction_Input)
    {
      return hwGPIO_Unsupport;
    }

    gpio_write(&gpio_pins[pin], level);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Pin_Toggle(hwGPIO_Pin pin)
{
    if(pin>=hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    if(gpio_current_dir[pin]==hwGPIO_Direction_Input)
    {
      return hwGPIO_Unsupport;
    }

    int read_status = gpio_read(&gpio_pins[pin]);
    
    if(read_status==0)
    {
        gpio_write(&gpio_pins[pin], 1);
    }
    else if(read_status==1)
    {
        gpio_write(&gpio_pins[pin], 0);
    }
    else{
        return hwGPIO_HW_Error;
    }
    
    return hwGPIO_OK;
}

void GPIO_IRQ_Handler(uint32_t id, gpio_irq_event event)
{
    hwGPIO_Interrupt_Action action;
    switch(event)
    {
        case IRQ_RISE:
            action = hwGPIO_Interrupt_Action_Rising_Edge;
            break;
        case IRQ_FALL:
            action = hwGPIO_Interrupt_Action_Falling_Edge;
            break;
        default:
            return;
    }
    if(gpio_irq_handlers[id]!=NULL)
    {
        gpio_irq_handlers[id]((hwGPIO_Int_Pin)id, action);
    }
}
hwGPIO_OpStatus GPIO_Interrupt_Init(hwGPIO_Int_Pin irq_pin, hwGPIO_Interrupt_Mode mode)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    if(mode>=hwGPIO_Interrupt_Mode_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    if(gpio_pin_init_status[irq_pin]==true)
    {
        return hwGPIO_PinConflict;
    }
    
    gpio_irq_event event_flag;
    PinName soc_irq_pin;
    
    soc_irq_pin = GPIO_Int_Map_Soc_Pin(irq_pin);
    if(soc_irq_pin==NC)
    {
      return hwGPIO_InvalidParameter;
    }
    
    switch(mode)
    {
        case hwGPIO_Interrupt_Mode_Falling_Edge:
            event_flag = IRQ_FALL;
            break;
        case hwGPIO_Interrupt_Mode_Rising_Edge:
            event_flag = IRQ_RISE;
            break;
        case hwGPIO_Interrupt_Mode_Both_Edge:
            event_flag = IRQ_RISE | IRQ_FALL;
            break;
        default:
            return hwGPIO_InvalidParameter;
    }
    
    gpio_irq_init(&gpio_irq_pins[irq_pin], soc_irq_pin, GPIO_IRQ_Handler, irq_pin);
    gpio_irq_set(&gpio_irq_pins[irq_pin], event_flag, true);
    gpio_irq_enable(&gpio_irq_pins[irq_pin]);
    
    gpio_pin_init_status[irq_pin] = true;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Interrupt_DeInit(hwGPIO_Int_Pin irq_pin)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
    
    if(gpio_pin_init_status[irq_pin]==false)
    {
        return hwGPIO_OK;
    }
    
    gpio_irq_free(&gpio_irq_pins[irq_pin]);

    gpio_pin_init_status[irq_pin] = false;

    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Config_Interrupt_Mode(hwGPIO_Int_Pin irq_pin, hwGPIO_Interrupt_Mode mode)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    if(mode>=hwGPIO_Interrupt_Mode_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    gpio_irq_event event_flag;
    
    switch(mode)
    {
        case hwGPIO_Interrupt_Mode_Falling_Edge:
            event_flag = IRQ_FALL;
            break;
        case hwGPIO_Interrupt_Mode_Rising_Edge:
            event_flag = IRQ_RISE;
            break;
        case hwGPIO_Interrupt_Mode_Both_Edge:
            event_flag = IRQ_RISE | IRQ_FALL;
            break;
        default:
            return hwGPIO_InvalidParameter;
    }
    
    pio_irq_set(&gpio_irq_pins[irq_pin], event_flag, true);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Register_Interrupt_Handler(hwGPIO_Int_Pin irq_pin, GPIO_Interrupt_Event_Handler handler)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    if(handler==NULL)
    {
        return hwGPIO_InvalidParameter;
    }
  
    gpio_irq_handlers[irq_pin] = handler;

    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Unregister_Interrupt_Handler(hwGPIO_Int_Pin irq_pin)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    gpio_irq_handlers[irq_pin] = NULL;

    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Interrupt_Enable(hwGPIO_Int_Pin irq_pin)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    gpio_irq_enable(&gpio_irq_pins[irq_pin]);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Interrupt_Disable(hwGPIO_Int_Pin irq_pin)
{
    if(irq_pin>=hwGPIO_Int_Pin_MAX)
    {
        return hwGPIO_InvalidParameter;
    }
  
    gpio_irq_disable(&gpio_irq_pins[irq_pin]);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Interrupt_Pin_Read(hwGPIO_Int_Pin pin, bool* level)
{
    if(pin>=hwGPIO_Int_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(level==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
  
    *level = gpio_read(&gpio_pins[pin]);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_Init(hwGPIO_Port_Obj* port_obj, uint8_t num_of_pins, const hwGPIO_Pin pin_list[], hwGPIO_Direction dir)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(num_of_pins>hwGPIO_Pin_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    for(uint8_t i = 0; i<num_of_pins; i++)
    {
      if(pin_list[i]>=hwGPIO_Pin_MAX)
      {
        return hwGPIO_InvalidParameter;
      }
    }
    
    if(dir>=hwGPIO_Direction_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
    
    for(uint8_t i = 0; i<num_of_pins; i++)
    {
        if(gpio_pin_init_status[pin_list[i]])
        {
          return hwGPIO_PinConflict;
        }
    }
    
    port_obj->num_of_pins = num_of_pins;
    port_obj->pin_list = (hwGPIO_Pin*)pin_list;
    port_obj->port_dir = dir;
    
    port_obj->pin_mask = 0;
    for(uint8_t i = 0; i<num_of_pins; i++)
    {
      port_obj->pin_mask |= (1<<pin_list[i]);
    }
    
    PinDirection pin_dir;
    switch(dir)
    {
        case hwGPIO_Direction_Input:
            pin_dir = PIN_INPUT;
            break;
        case hwGPIO_Direction_Output:
            pin_dir = PIN_OUTPUT;
            break;
    }
    
    port_init(&port_obj->mbed_port_obj, PortA, 0xff, pin_dir);
    
    for(uint8_t i = 0; i<num_of_pins; i++)
    {
        gpio_pin_init_status[pin_list[i]] = true;
    }
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_DeInit(hwGPIO_Port_Obj* port_obj)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    for(uint8_t i = 0; i<port_obj->num_of_pins; i++)
    {
        gpio_pin_init_status[port_obj->pin_list[i]] = false;
    }
    
    port_obj->num_of_pins = 0;
    port_obj->pin_list = NULL;
    port_obj->port_dir = hwGPIO_Direction_Input;
    port_obj->pin_mask = 0;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_Set_Direction(hwGPIO_Port_Obj* port_obj, hwGPIO_Direction dir)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(dir>=hwGPIO_Direction_MAX)
    {
      return hwGPIO_InvalidParameter;
    }
  
    port_obj->port_dir = dir;
    
    PinDirection set_port_dir;
    switch(dir)
    {
        case hwGPIO_Direction_Input:
            set_port_dir = PIN_INPUT;
            break;
        case hwGPIO_Direction_Output:
            set_port_dir = PIN_OUTPUT;
            break;
    }
    
    port_dir(&port_obj->mbed_port_obj, set_port_dir);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_Get_Direction(hwGPIO_Port_Obj* port_obj, hwGPIO_Direction* dir)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(dir==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    *dir = port_obj->port_dir;
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_Write(hwGPIO_Port_Obj* port_obj, uint32_t value)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    port_write(&port_obj->mbed_port_obj, value);
    
    return hwGPIO_OK;
}

hwGPIO_OpStatus GPIO_Port_Read(hwGPIO_Port_Obj* port_obj, uint32_t* value)
{
    if(port_obj==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    if(value==NULL)
    {
      return hwGPIO_InvalidParameter;
    }
    
    *value = (uint32_t)port_read(&port_obj->mbed_port_obj);
    
    return hwGPIO_OK;
}
