
#include "GPIO_Pin_STM32H723.h"

#ifdef STM32H723xx
PinName GPIO_Map_Soc_Pin(hwGPIO_Pin pin)
{
    PinName socPin = NC;
    switch(pin)
    {
        case hwGPIO_Pin_A0: socPin = PA_0; break;
        case hwGPIO_Pin_A1: socPin = PA_1; break;
        case hwGPIO_Pin_A2: socPin = PA_2; break;
        case hwGPIO_Pin_A3: socPin = PA_3; break;
        case hwGPIO_Pin_A4: socPin = PA_4; break;
        case hwGPIO_Pin_A5: socPin = PA_5; break;
        case hwGPIO_Pin_A6: socPin = PA_6; break;
        case hwGPIO_Pin_A7: socPin = PA_7; break;
        case hwGPIO_Pin_A8: socPin = PA_8; break;
        case hwGPIO_Pin_A9: socPin = PA_9; break;
        case hwGPIO_Pin_A10: socPin = PA_10; break;
        case hwGPIO_Pin_A11: socPin = PA_11; break;
        case hwGPIO_Pin_A12: socPin = PA_12; break;
        case hwGPIO_Pin_A13: socPin = PA_13; break;
        case hwGPIO_Pin_A14: socPin = PA_14; break;
        case hwGPIO_Pin_A15: socPin = PA_15; break;
        case hwGPIO_Pin_B0: socPin = PB_0; break;
        case hwGPIO_Pin_B1: socPin = PB_1; break;
        case hwGPIO_Pin_B2: socPin = PB_2; break;
        case hwGPIO_Pin_B3: socPin = PB_3; break;
        case hwGPIO_Pin_B4: socPin = PB_4; break;
        case hwGPIO_Pin_B5: socPin = PB_5; break;
        case hwGPIO_Pin_B6: socPin = PB_6; break;
        case hwGPIO_Pin_B7: socPin = PB_7; break;
        case hwGPIO_Pin_B8: socPin = PB_8; break;
        case hwGPIO_Pin_B9: socPin = PB_9; break;
        case hwGPIO_Pin_B10: socPin = PB_10; break;
        case hwGPIO_Pin_B11: socPin = PB_11; break;
        case hwGPIO_Pin_B12: socPin = PB_12; break;
        case hwGPIO_Pin_B13: socPin = PB_13; break;
        case hwGPIO_Pin_B14: socPin = PB_14; break;
        case hwGPIO_Pin_B15: socPin = PB_15; break;
        case hwGPIO_Pin_C0: socPin = PC_0; break;
        case hwGPIO_Pin_C1: socPin = PC_1; break;
        case hwGPIO_Pin_C2: socPin = PC_2; break;
        case hwGPIO_Pin_C3: socPin = PC_3; break;
        case hwGPIO_Pin_C4: socPin = PC_4; break;
        case hwGPIO_Pin_C5: socPin = PC_5; break;
        case hwGPIO_Pin_C6: socPin = PC_6; break;
        case hwGPIO_Pin_C7: socPin = PC_7; break;
        case hwGPIO_Pin_C8: socPin = PC_8; break;
        case hwGPIO_Pin_C9: socPin = PC_9; break;
        case hwGPIO_Pin_C10: socPin = PC_10; break;
        case hwGPIO_Pin_C11: socPin = PC_11; break;
        case hwGPIO_Pin_C12: socPin = PC_12; break;
        case hwGPIO_Pin_C13: socPin = PC_13; break;
        case hwGPIO_Pin_C14: socPin = PC_14; break;
        case hwGPIO_Pin_C15: socPin = PC_15; break;
        case hwGPIO_Pin_D0: socPin = PD_0; break;
        case hwGPIO_Pin_D1: socPin = PD_1; break;
        case hwGPIO_Pin_D2: socPin = PD_2; break;
        case hwGPIO_Pin_D3: socPin = PD_3; break;
        case hwGPIO_Pin_D4: socPin = PD_4; break;
        case hwGPIO_Pin_D5: socPin = PD_5; break;
        case hwGPIO_Pin_D6: socPin = PD_6; break;
        case hwGPIO_Pin_D7: socPin = PD_7; break;
        case hwGPIO_Pin_D8: socPin = PD_8; break;
        case hwGPIO_Pin_D9: socPin = PD_9; break;
        case hwGPIO_Pin_D10: socPin = PD_10; break;
        case hwGPIO_Pin_D11: socPin = PD_11; break;
        case hwGPIO_Pin_D12: socPin = PD_12; break;
        case hwGPIO_Pin_D13: socPin = PD_13; break;
        case hwGPIO_Pin_D14: socPin = PD_14; break;
        case hwGPIO_Pin_D15: socPin = PD_15; break;
        case hwGPIO_Pin_E0: socPin = PE_0; break;
        case hwGPIO_Pin_E1: socPin = PE_1; break;
        case hwGPIO_Pin_E2: socPin = PE_2; break;
        case hwGPIO_Pin_E3: socPin = PE_3; break;
        case hwGPIO_Pin_E4: socPin = PE_4; break;
        case hwGPIO_Pin_E5: socPin = PE_5; break;
        case hwGPIO_Pin_E6: socPin = PE_6; break;
        case hwGPIO_Pin_E7: socPin = PE_7; break;
        case hwGPIO_Pin_E8: socPin = PE_8; break;
        case hwGPIO_Pin_E9: socPin = PE_9; break;
        case hwGPIO_Pin_E10: socPin = PE_10; break;
        case hwGPIO_Pin_E11: socPin = PE_11; break;
        case hwGPIO_Pin_E12: socPin = PE_12; break;
        case hwGPIO_Pin_E13: socPin = PE_13; break;
        case hwGPIO_Pin_E14: socPin = PE_14; break;
        case hwGPIO_Pin_E15: socPin = PE_15; break;
        case hwGPIO_Pin_F0: socPin = PF_0; break;
        case hwGPIO_Pin_F1: socPin = PF_1; break;
        case hwGPIO_Pin_F2: socPin = PF_2; break;
        case hwGPIO_Pin_F3: socPin = PF_3; break;
        case hwGPIO_Pin_F4: socPin = PF_4; break;
        case hwGPIO_Pin_F5: socPin = PF_5; break;
        case hwGPIO_Pin_F6: socPin = PF_6; break;
        case hwGPIO_Pin_F7: socPin = PF_7; break;
        case hwGPIO_Pin_F8: socPin = PF_8; break;
        case hwGPIO_Pin_F9: socPin = PF_9; break;
        case hwGPIO_Pin_F10: socPin = PF_10; break;
        case hwGPIO_Pin_F11: socPin = PF_11; break;
        case hwGPIO_Pin_F12: socPin = PF_12; break;
        case hwGPIO_Pin_F13: socPin = PF_13; break;
        case hwGPIO_Pin_F14: socPin = PF_14; break;
        case hwGPIO_Pin_F15: socPin = PF_15; break;
        case hwGPIO_Pin_G0: socPin = PG_0; break;
        case hwGPIO_Pin_G1: socPin = PG_1; break;
        case hwGPIO_Pin_G2: socPin = PG_2; break;
        case hwGPIO_Pin_G3: socPin = PG_3; break;
        case hwGPIO_Pin_G4: socPin = PG_4; break;
        case hwGPIO_Pin_G5: socPin = PG_5; break;
        case hwGPIO_Pin_G6: socPin = PG_6; break;
        case hwGPIO_Pin_G7: socPin = PG_7; break;
        case hwGPIO_Pin_G8: socPin = PG_8; break;
        case hwGPIO_Pin_G9: socPin = PG_9; break;
        case hwGPIO_Pin_G10: socPin = PG_10; break;
        case hwGPIO_Pin_G11: socPin = PG_11; break;
        case hwGPIO_Pin_G12: socPin = PG_12; break;
        case hwGPIO_Pin_G13: socPin = PG_13; break;
        case hwGPIO_Pin_G15: socPin = PG_15; break;
        case hwGPIO_Pin_H0: socPin = PH_0; break;
        case hwGPIO_Pin_H1: socPin = PH_1; break;
    }

    if(socPin==NC){return socPin;}

    if(pin&hwGPIO_Pin_Alt_0) {socPin |= ALT0;}
    if(pin&hwGPIO_Pin_Alt_1) {socPin |= ALT1;}
    if(pin&hwGPIO_Pin_Alt_2) {socPin |= ALT2;}

    return socPin;
}

PinName GPIO_Int_Map_Soc_Pin(hwGPIO_Int_Pin pin)
{
    PinName socPin = NC;
    switch(pin)
    {
        case hwGPIO_Int_Pin_A0: socPin = PA_0; break;
        case hwGPIO_Int_Pin_A1: socPin = PA_1; break;
        case hwGPIO_Int_Pin_A2: socPin = PA_2; break;
        case hwGPIO_Int_Pin_A3: socPin = PA_3; break;
        case hwGPIO_Int_Pin_A4: socPin = PA_4; break;
        case hwGPIO_Int_Pin_A5: socPin = PA_5; break;
        case hwGPIO_Int_Pin_A6: socPin = PA_6; break;
        case hwGPIO_Int_Pin_A7: socPin = PA_7; break;
        case hwGPIO_Int_Pin_A8: socPin = PA_8; break;
        case hwGPIO_Int_Pin_A9: socPin = PA_9; break;
        case hwGPIO_Int_Pin_A10: socPin = PA_10; break;
        case hwGPIO_Int_Pin_A11: socPin = PA_11; break;
        case hwGPIO_Int_Pin_A12: socPin = PA_12; break;
        case hwGPIO_Int_Pin_A13: socPin = PA_13; break;
        case hwGPIO_Int_Pin_A14: socPin = PA_14; break;
        case hwGPIO_Int_Pin_A15: socPin = PA_15; break;
        case hwGPIO_Int_Pin_B0: socPin = PB_0; break;
        case hwGPIO_Int_Pin_B1: socPin = PB_1; break;
        case hwGPIO_Int_Pin_B2: socPin = PB_2; break;
        case hwGPIO_Int_Pin_B3: socPin = PB_3; break;
        case hwGPIO_Int_Pin_B4: socPin = PB_4; break;
        case hwGPIO_Int_Pin_B5: socPin = PB_5; break;
        case hwGPIO_Int_Pin_B6: socPin = PB_6; break;
        case hwGPIO_Int_Pin_B7: socPin = PB_7; break;
        case hwGPIO_Int_Pin_B8: socPin = PB_8; break;
        case hwGPIO_Int_Pin_B9: socPin = PB_9; break;
        case hwGPIO_Int_Pin_B10: socPin = PB_10; break;
        case hwGPIO_Int_Pin_B11: socPin = PB_11; break;
        case hwGPIO_Int_Pin_B12: socPin = PB_12; break;
        case hwGPIO_Int_Pin_B13: socPin = PB_13; break;
        case hwGPIO_Int_Pin_B14: socPin = PB_14; break;
        case hwGPIO_Int_Pin_B15: socPin = PB_15; break;
        case hwGPIO_Int_Pin_C0: socPin = PC_0; break;
        case hwGPIO_Int_Pin_C1: socPin = PC_1; break;
        case hwGPIO_Int_Pin_C2: socPin = PC_2; break;
        case hwGPIO_Int_Pin_C3: socPin = PC_3; break;
        case hwGPIO_Int_Pin_C4: socPin = PC_4; break;
        case hwGPIO_Int_Pin_C5: socPin = PC_5; break;
        case hwGPIO_Int_Pin_C6: socPin = PC_6; break;
        case hwGPIO_Int_Pin_C7: socPin = PC_7; break;
        case hwGPIO_Int_Pin_C8: socPin = PC_8; break;
        case hwGPIO_Int_Pin_C9: socPin = PC_9; break;
        case hwGPIO_Int_Pin_C10: socPin = PC_10; break;
        case hwGPIO_Int_Pin_C11: socPin = PC_11; break;
        case hwGPIO_Int_Pin_C12: socPin = PC_12; break;
        case hwGPIO_Int_Pin_C13: socPin = PC_13; break;
        case hwGPIO_Int_Pin_C14: socPin = PC_14; break;
        case hwGPIO_Int_Pin_C15: socPin = PC_15; break;
        case hwGPIO_Int_Pin_D0: socPin = PD_0; break;
        case hwGPIO_Int_Pin_D1: socPin = PD_1; break;
        case hwGPIO_Int_Pin_D2: socPin = PD_2; break;
        case hwGPIO_Int_Pin_D3: socPin = PD_3; break;
        case hwGPIO_Int_Pin_D4: socPin = PD_4; break;
        case hwGPIO_Int_Pin_D5: socPin = PD_5; break;
        case hwGPIO_Int_Pin_D6: socPin = PD_6; break;
        case hwGPIO_Int_Pin_D7: socPin = PD_7; break;
        case hwGPIO_Int_Pin_D8: socPin = PD_8; break;
        case hwGPIO_Int_Pin_D9: socPin = PD_9; break;
        case hwGPIO_Int_Pin_D10: socPin = PD_10; break;
        case hwGPIO_Int_Pin_D11: socPin = PD_11; break;
        case hwGPIO_Int_Pin_D12: socPin = PD_12; break;
        case hwGPIO_Int_Pin_D13: socPin = PD_13; break;
        case hwGPIO_Int_Pin_D14: socPin = PD_14; break;
        case hwGPIO_Int_Pin_D15: socPin = PD_15; break;
        case hwGPIO_Int_Pin_E0: socPin = PE_0; break;
        case hwGPIO_Int_Pin_E1: socPin = PE_1; break;
        case hwGPIO_Int_Pin_E2: socPin = PE_2; break;
        case hwGPIO_Int_Pin_E3: socPin = PE_3; break;
        case hwGPIO_Int_Pin_E4: socPin = PE_4; break;
        case hwGPIO_Int_Pin_E5: socPin = PE_5; break;
        case hwGPIO_Int_Pin_E6: socPin = PE_6; break;
        case hwGPIO_Int_Pin_E7: socPin = PE_7; break;
        case hwGPIO_Int_Pin_E8: socPin = PE_8; break;
        case hwGPIO_Int_Pin_E9: socPin = PE_9; break;
        case hwGPIO_Int_Pin_E10: socPin = PE_10; break;
        case hwGPIO_Int_Pin_E11: socPin = PE_11; break;
        case hwGPIO_Int_Pin_E12: socPin = PE_12; break;
        case hwGPIO_Int_Pin_E13: socPin = PE_13; break;
        case hwGPIO_Int_Pin_E14: socPin = PE_14; break;
        case hwGPIO_Int_Pin_E15: socPin = PE_15; break;
        case hwGPIO_Int_Pin_F0: socPin = PF_0; break;
        case hwGPIO_Int_Pin_F1: socPin = PF_1; break;
        case hwGPIO_Int_Pin_F2: socPin = PF_2; break;
        case hwGPIO_Int_Pin_F3: socPin = PF_3; break;
        case hwGPIO_Int_Pin_F4: socPin = PF_4; break;
        case hwGPIO_Int_Pin_F5: socPin = PF_5; break;
        case hwGPIO_Int_Pin_F6: socPin = PF_6; break;
        case hwGPIO_Int_Pin_F7: socPin = PF_7; break;
        case hwGPIO_Int_Pin_F8: socPin = PF_8; break;
        case hwGPIO_Int_Pin_F9: socPin = PF_9; break;
        case hwGPIO_Int_Pin_F10: socPin = PF_10; break;
        case hwGPIO_Int_Pin_F11: socPin = PF_11; break;
        case hwGPIO_Int_Pin_F12: socPin = PF_12; break;
        case hwGPIO_Int_Pin_F13: socPin = PF_13; break;
        case hwGPIO_Int_Pin_F14: socPin = PF_14; break;
        case hwGPIO_Int_Pin_F15: socPin = PF_15; break;
        case hwGPIO_Int_Pin_G0: socPin = PG_0; break;
        case hwGPIO_Int_Pin_G1: socPin = PG_1; break;
        case hwGPIO_Int_Pin_G2: socPin = PG_2; break;
        case hwGPIO_Int_Pin_G3: socPin = PG_3; break;
        case hwGPIO_Int_Pin_G4: socPin = PG_4; break;
        case hwGPIO_Int_Pin_G5: socPin = PG_5; break;
        case hwGPIO_Int_Pin_G6: socPin = PG_6; break;
        case hwGPIO_Int_Pin_G7: socPin = PG_7; break;
        case hwGPIO_Int_Pin_G8: socPin = PG_8; break;
        case hwGPIO_Int_Pin_G9: socPin = PG_9; break;
        case hwGPIO_Int_Pin_G10: socPin = PG_10; break;
        case hwGPIO_Int_Pin_G11: socPin = PG_11; break;
        case hwGPIO_Int_Pin_G12: socPin = PG_12; break;
        case hwGPIO_Int_Pin_G13: socPin = PG_13; break;
        case hwGPIO_Int_Pin_G14: socPin = PG_14; break;
        case hwGPIO_Int_Pin_G15: socPin = PG_15; break;
        case hwGPIO_Int_Pin_H0: socPin = PH_0; break;
        case hwGPIO_Int_Pin_H1: socPin = PH_1; break;
    }

    if(socPin==NC){return socPin;}

    if(pin&hwGPIO_Pin_Alt_0) {socPin |= ALT0;}
    if(pin&hwGPIO_Pin_Alt_1) {socPin |= ALT1;}
    if(pin&hwGPIO_Pin_Alt_2) {socPin |= ALT2;}

    return socPin;
}
#endif // STM32H723xx