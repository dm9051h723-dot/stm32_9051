
#ifndef PWM_PIN_STM32H723xx_H
#define PWM_PIN_STM32H723xx_H

#include "GPIO/GPIO.h"

#define PWM_CH1_PIN		            hwGPIO_Pin_E9
#define PWM_CH2_PIN		            hwGPIO_Pin_E11
#define PWM_CH3_PIN		            hwGPIO_Pin_E13
#define PWM_CH4_PIN		            hwGPIO_Pin_E14
#define PWM_CH5_PIN		            hwGPIO_Pin_A15
#define PWM_CH6_PIN		            hwGPIO_Pin_B3
#define PWM_CH7_PIN		            hwGPIO_Pin_B10
#define PWM_CH8_PIN		            hwGPIO_Pin_B11
#define PWM_CH9_PIN		            hwGPIO_Pin_C6
#define PWM_CH10_PIN		        hwGPIO_Pin_C7
#define PWM_CH11_PIN		        hwGPIO_Pin_C8
#define PWM_CH12_PIN		        hwGPIO_Pin_C9

const hwGPIO_Pin PWM_Pins[] = { PWM_CH1_PIN, PWM_CH2_PIN, PWM_CH3_PIN, PWM_CH4_PIN, \
                                PWM_CH5_PIN, PWM_CH6_PIN, PWM_CH7_PIN, PWM_CH8_PIN, \
                                PWM_CH9_PIN, PWM_CH10_PIN, PWM_CH11_PIN, PWM_CH12_PIN};

#endif //PWM_PIN_STM32H723xx_H