
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#include "pinmap.h"
#include "pwmout_api.h"

#include "NeonRTOS.h"

#include "PWM_Pin.h"

#include "PWM.h"

#define PWM_PERIOD_US    1000

static pwmout_t PWM_Out[hwPWM_Channel_MAX];

static bool PWM_Channel_Init_Status[hwPWM_Channel_MAX] = {false};
static bool PWM_Channel_OnOff_Status[hwPWM_Channel_MAX] = {false};
static bool PWM_Channel_Inverse_Status[hwPWM_Channel_MAX] = {false};
static uint16_t PWM_Channel_Current_Duty[hwPWM_Channel_MAX] = {0};

static uint8_t PWM_Channel_MAP_Pin(hwPWM_Channel channel_index)
{
        if(channel_index>=hwPWM_Channel_MAX){return 0;}

        return PWM_Pins[channel_index];
}

hwPWM_OpResult PWM_Channel_Init(hwPWM_Channel channel_index, bool inverse_PWM)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==true){return hwPWM_OK;}
        
        pwmout_init(&PWM_Out[channel_index], PWM_Channel_MAP_Pin(channel_index));

        pwmout_period_us(&PWM_Out[channel_index], PWM_PERIOD_US);

        if(inverse_PWM==true)
        {
                pwmout_pulsewidth_us(&PWM_Out[channel_index], PWM_PERIOD_US);
        }
        else
        {
                pwmout_pulsewidth_us(&PWM_Out[channel_index], 0);
        }

        PWM_Channel_Init_Status[channel_index] = true;
        PWM_Channel_OnOff_Status[channel_index] = false;
				PWM_Channel_Inverse_Status[channel_index] = inverse_PWM;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Channel_DeInit(hwPWM_Channel channel_index)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_OK;}
        
        pwmout_free(&PWM_Out[channel_index]);

        PWM_Channel_Init_Status[channel_index] = false;
        PWM_Channel_OnOff_Status[channel_index] = false;
				PWM_Channel_Inverse_Status[channel_index] = false;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Turn_On(hwPWM_Channel channel_index)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        if(PWM_Channel_Current_Duty[channel_index]>PWM_MAX_DUTY)
        {
                PWM_Channel_Current_Duty[channel_index] = PWM_MAX_DUTY;
        }
 
        float pwm_duty_float = 0;
                
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                pwm_duty_float = 1.0-((float)PWM_Channel_Current_Duty[channel_index]/PWM_MAX_DUTY);
        }
        else
        {
                pwm_duty_float = ((float)PWM_Channel_Current_Duty[channel_index]/PWM_MAX_DUTY);
        }
				
        pwmout_write(&PWM_Out[channel_index], pwm_duty_float);

        PWM_Channel_OnOff_Status[channel_index] = true;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Turn_On_And_Set_Duty(hwPWM_Channel channel_index, uint16_t duty)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        if(duty>PWM_MAX_DUTY){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        float pwm_duty_float = 0;
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                pwm_duty_float = 1.0-((float)duty/PWM_MAX_DUTY);
        }
        else
        {
                pwm_duty_float = ((float)duty/PWM_MAX_DUTY);
        }
				
        pwmout_write(&PWM_Out[channel_index], pwm_duty_float);

        PWM_Channel_OnOff_Status[channel_index] = true;
        PWM_Channel_Current_Duty[channel_index] = duty;
                
        if(PWM_Channel_Current_Duty[channel_index]>PWM_MAX_DUTY)
        {
                PWM_Channel_Current_Duty[channel_index] = PWM_MAX_DUTY;
        }
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Turn_Off(hwPWM_Channel channel_index)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                pwmout_write(&PWM_Out[channel_index], 1.0);
        }
        else
        {
                pwmout_write(&PWM_Out[channel_index], 0);
        }

        PWM_Channel_OnOff_Status[channel_index] = false;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Set_Duty(hwPWM_Channel channel_index, uint16_t duty)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        if(duty>PWM_MAX_DUTY){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        if(PWM_Channel_OnOff_Status[channel_index]==false){return hwPWM_NotTurnOn;}
        
        float pwm_duty_float = 0;
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                pwm_duty_float = 1.0-((float)duty/PWM_MAX_DUTY);
        }
        else
        {
                pwm_duty_float = ((float)duty/PWM_MAX_DUTY);
        }
		
        PWM_Channel_Current_Duty[channel_index] = duty;
		
        pwmout_write(&PWM_Out[channel_index], pwm_duty_float);

        PWM_Channel_Current_Duty[channel_index] = duty;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Step_Duty(hwPWM_Channel channel_index, uint16_t step_duty, hwPWM_Step_Direction direction)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        if(direction>=hwPWM_Step_Dir_MAX){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        if(PWM_Channel_OnOff_Status[channel_index]==false){return hwPWM_NotTurnOn;}
        
        uint16_t current_duty = PWM_Channel_Current_Duty[channel_index];
        
        switch(direction)
        {
        case hwPWM_Step_Dir_Up:
                current_duty += step_duty;
                if(current_duty>PWM_MAX_DUTY){current_duty = PWM_MAX_DUTY;}
                break;
        case hwPWM_Step_Dir_Down:
                if((current_duty-PWM_MIN_DUTY)<step_duty){
                        current_duty = PWM_MIN_DUTY;
                }
                else{
                        current_duty -= step_duty;
                }
                break;
        }
        
        float pwm_duty_float = 0;
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                pwm_duty_float = 1.0-((float)current_duty/PWM_MAX_DUTY);
        }
        else
        {
                pwm_duty_float = ((float)current_duty/PWM_MAX_DUTY);
        }
				
        pwmout_write(&PWM_Out[channel_index], pwm_duty_float);

        PWM_Channel_Current_Duty[channel_index] = current_duty;
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Get_Channel_OnOff_Status(hwPWM_Channel channel_index, bool* onoff_status)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(onoff_status==NULL){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        *onoff_status = PWM_Channel_OnOff_Status[channel_index];
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Get_Channel_Current_Duty(hwPWM_Channel channel_index, uint16_t* current_duty)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(current_duty==NULL){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        float pwm_duty_float = 0;

        pwm_duty_float = pwmout_read(&PWM_Out[channel_index]);
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                PWM_Channel_Current_Duty[channel_index] = (uint16_t)round((1.0-pwm_duty_float)*PWM_MAX_DUTY);
        }
        else
        {
                PWM_Channel_Current_Duty[channel_index] = (uint16_t)round(pwm_duty_float*PWM_MAX_DUTY);
        }

        *current_duty = PWM_Channel_Current_Duty[channel_index];
        
        return hwPWM_OK;
}

hwPWM_OpResult PWM_Get_Channel_Current_OnOff_Duty(hwPWM_Channel channel_index, bool* onoff_status, uint16_t* current_duty)
{
        if(channel_index>=hwPWM_Channel_MAX){return hwPWM_InvalidParameter;}
        
        if(onoff_status==NULL || current_duty==NULL){return hwPWM_InvalidParameter;}
        
        if(PWM_Channel_Init_Status[channel_index]==false){return hwPWM_NotInit;}
        
        float pwm_duty_float = 0;

        pwm_duty_float = pwmout_read(&PWM_Out[channel_index]);
        
        if(PWM_Channel_Inverse_Status[channel_index]==true)
        {
                PWM_Channel_Current_Duty[channel_index] = (uint16_t)round((1.0-pwm_duty_float)*PWM_MAX_DUTY);
        }
        else
        {
                PWM_Channel_Current_Duty[channel_index] = (uint16_t)round(pwm_duty_float*PWM_MAX_DUTY);
        }

        *onoff_status = PWM_Channel_OnOff_Status[channel_index];
        *current_duty = PWM_Channel_Current_Duty[channel_index];
        
        return hwPWM_OK;
}

bool PWM_is_Init(hwPWM_Channel channel_index)
{
    if(channel_index>=hwPWM_Channel_MAX)
    {
      return false;
    }
    
    return PWM_Channel_Init_Status[channel_index];
}
