
#ifndef GPIO_H
#define GPIO_H

#include "Pin/GPIO_Pin.h"

#ifdef	__cplusplus
extern "C" {
#endif

typedef enum hwGPIO_OpStatus_t
{
  hwGPIO_OK = 0,
  hwGPIO_InvalidParameter = -1,
  hwGPIO_PinConflict = -2,
  hwGPIO_HW_Error = -3,
  hwGPIO_Unsupport = -4
} hwGPIO_OpStatus;

typedef enum hwGPIO_Direction_t
{
  hwGPIO_Direction_Input = 0,
  hwGPIO_Direction_Output = 1,
  hwGPIO_Direction_Output_Only = 2,
  hwGPIO_Direction_MAX = 3
} hwGPIO_Direction;

typedef enum hwGPIO_Pull_Mode_t
{
  hwGPIO_Pull_Mode_None = 0,
  hwGPIO_Pull_Mode_Up = 1,
  hwGPIO_Pull_Mode_Down = 2,
  hwGPIO_Pull_Mode_OpenDrain = 3,
  hwGPIO_Pull_Mode_MAX = 4
} hwGPIO_Pull_Mode;

typedef enum hwGPIO_Interrupt_Mode_t
{
  hwGPIO_Interrupt_Mode_Falling_Edge = 0,
  hwGPIO_Interrupt_Mode_Rising_Edge = 1,
  hwGPIO_Interrupt_Mode_Both_Edge = 2,
  hwGPIO_Interrupt_Mode_MAX = 3
} hwGPIO_Interrupt_Mode;

typedef enum hwGPIO_Interrupt_Action_t
{
  hwGPIO_Interrupt_Action_Disbled = 0,
  hwGPIO_Interrupt_Action_Falling_Edge = 1,
  hwGPIO_Interrupt_Action_Rising_Edge = 2,
  hwGPIO_Interrupt_Action_Toggle = 3,
  hwGPIO_Interrupt_Action_MAX = 4
} hwGPIO_Interrupt_Action;

typedef enum hwGPIO_Port_Name_t{
    hwGPIO_Port_A = 0,
    hwGPIO_Port_B = 1,
    hwGPIO_Port_C = 2,
    hwGPIO_Port_D = 3,
    hwGPIO_Port_E = 4,
    hwGPIO_Port_F = 5,
    hwGPIO_Port_G = 6,
    hwGPIO_Port_H = 7,
    hwGPIO_Port_I = 8
} hwGPIO_Port_Name;

typedef struct{
    uint8_t num_of_pins;
    hwGPIO_Pin* pin_list;
    uint32_t pin_mask;
    hwGPIO_Direction port_dir;
    hwGPIO_Pull_Mode port_pull_mode;
    port_t mbed_port_obj;
}hwGPIO_Port_Obj;

bool GPIO_Pin_is_Init(hwGPIO_Pin pin);
hwGPIO_OpStatus GPIO_Pin_Init(hwGPIO_Pin pin, hwGPIO_Direction dir, hwGPIO_Pull_Mode pull_mode);
hwGPIO_OpStatus GPIO_Pin_DeInit(hwGPIO_Pin pin);
hwGPIO_OpStatus GPIO_Pin_Set_Direction(hwGPIO_Pin pin, hwGPIO_Direction dir);
hwGPIO_OpStatus GPIO_Pin_Get_Direction(hwGPIO_Pin pin, hwGPIO_Direction* dir);
hwGPIO_OpStatus GPIO_Pin_Set_PullMode(hwGPIO_Pin pin, hwGPIO_Pull_Mode pull_mode);
hwGPIO_OpStatus GPIO_Pin_Get_PullMode(hwGPIO_Pin pin, hwGPIO_Pull_Mode* pull_mode);
hwGPIO_OpStatus GPIO_Pin_Read(hwGPIO_Pin pin, bool* level);
hwGPIO_OpStatus GPIO_Pin_Write(hwGPIO_Pin pin, bool level);
hwGPIO_OpStatus GPIO_Pin_Toggle(hwGPIO_Pin pin);

typedef void (*GPIO_Interrupt_Event_Handler)(hwGPIO_Int_Pin pin, hwGPIO_Interrupt_Action action);

hwGPIO_OpStatus GPIO_Interrupt_Init(hwGPIO_Int_Pin irq_pin, hwGPIO_Interrupt_Mode mode);
hwGPIO_OpStatus GPIO_Interrupt_DeInit(hwGPIO_Int_Pin irq_pin);
hwGPIO_OpStatus GPIO_Config_Interrupt_Mode(hwGPIO_Int_Pin irq_pin, hwGPIO_Interrupt_Mode mode);
hwGPIO_OpStatus GPIO_Register_Interrupt_Handler(hwGPIO_Int_Pin pin, GPIO_Interrupt_Event_Handler handler);
hwGPIO_OpStatus GPIO_Unregister_Interrupt_Handler(hwGPIO_Int_Pin pin);
bool GPIO_Interrupt_Is_Enabled(hwGPIO_Int_Pin irq_pin);
hwGPIO_OpStatus GPIO_Interrupt_Enable(hwGPIO_Int_Pin pin);
hwGPIO_OpStatus GPIO_Interrupt_Disable(hwGPIO_Int_Pin pin);
hwGPIO_OpStatus GPIO_Interrupt_Pin_Read(hwGPIO_Int_Pin pin, bool* level);

hwGPIO_OpStatus GPIO_Port_Init(hwGPIO_Port_Obj* port_obj, uint8_t num_of_pins, const hwGPIO_Pin pin_list[], hwGPIO_Direction dir);
hwGPIO_OpStatus GPIO_Port_DeInit(hwGPIO_Port_Obj* port_obj);
hwGPIO_OpStatus GPIO_Port_Set_Direction(hwGPIO_Port_Obj* port_obj, hwGPIO_Direction dir);
hwGPIO_OpStatus GPIO_Port_Get_Direction(hwGPIO_Port_Obj* port_obj, hwGPIO_Direction* dir);
hwGPIO_OpStatus GPIO_Port_Write(hwGPIO_Port_Obj* port_obj, uint32_t value);
hwGPIO_OpStatus GPIO_Port_Read(hwGPIO_Port_Obj* port_obj, uint32_t* value);

#ifdef  __cplusplus
}
#endif // __cplusplus

#endif //GPIO_H