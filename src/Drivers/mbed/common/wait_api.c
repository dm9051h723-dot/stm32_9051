/* mbed Microcontroller Library
 * Copyright (c) 2006-2013 ARM Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "wait_api.h"
#include "us_ticker_api.h"

#include "FreeRTOS.h"

void wait(float s) {
    wait_us((int)(s * 1000000.0f));
}

void wait_ms(int ms) {
    wait_us(ms * 1000);
}

void wait_us(int us) {
    wait_ns(us * 1000);
}

void wait_ns(uint32_t ns) {
    // 計算目標迴圈次數
    uint32_t clock_cycles = (configCPU_CLOCK_HZ / 1000000000) * ns; // 時脈週期數
    for (volatile uint32_t i = 0; i < clock_cycles; i++) {
        __asm__ volatile ("nop"); // 單指令延遲，避免優化
    }
}