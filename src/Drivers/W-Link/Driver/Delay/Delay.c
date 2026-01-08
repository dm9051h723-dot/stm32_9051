#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "wait_api.h"

#include "Delay.h"

void Delay_uS(uint32_t us)
{
    wait_us(us);
}

void Delay_mS(uint32_t ms)
{
    wait_ms(ms);
}

void Delay(float sec)
{
    Delay_uS((int)(sec * 1000000.0f));
}
