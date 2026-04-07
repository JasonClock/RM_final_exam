//
// Created by 18032 on 2026/2/4.
//
#include <stm32g4xx_hal.h>
#ifndef D_VIOCE_AUDIO_PWM_H
#define D_VIOCE_AUDIO_PWM_H

#define timer_D 0x03

void pwm_Init(void);
void pwm_out(uint16_t bit);

#endif //D_VIOCE_AUDIO_PWM_H