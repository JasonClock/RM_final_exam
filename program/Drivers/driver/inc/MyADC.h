//
// Created by 18032 on 2026/2/3.
//

#ifndef D_VIOCE_MYADC_H
#define D_VIOCE_MYADC_H

#define ADC_length 128

#include <stm32g4xx_hal.h>


extern int16_t ADC_value[ADC_length];
extern uint16_t PCM_value[ADC_length];

void ADC_GetMid(void);
void ADC_Init_auto(void);

void ADC_Start(void);
void process_value_each(void);
void process_value(uint8_t home,uint8_t len);

#endif //D_VIOCE_MYADC_H