//
// Created by 18032 on 2026/2/4.
//

#include "../inc/audio_pwm.h"
#include <hrtim.h>
#include <tim.h>
#include <MyADC.h>
#include <stm32g4xx_hal_tim.h>



#include <adc.h>
void pwm_Init(void){
    // MX_HRTIM1_Init();
    // MX_TIM7_Init();

    HAL_TIM_Base_Start_IT(&htim7);
    HAL_HRTIM_WaveformCountStart(&hhrtim1,HRTIM_TIMERID_TIMER_D);
    // HAL_HRTIM_SimplePWMStart(&hhrtim1,HRTIM_TIMERINDEX_TIMER_D,HRTIM_OUTPUT_TD1);
    HAL_HRTIM_WaveformOutputStart(&hhrtim1,HRTIM_OUTPUT_TD1);
    // HAL_HRTIM_WaveformCountStart(&hhrtim1,HRTIM_TIMERINDEX_TIMER_A);



}
void pwm_out(uint16_t bit) {
    HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_D].CMP1xR = bit;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
     if (htim == &htim7) {
        // process_value_each();
        static uint16_t index = 0;
        pwm_out(PCM_value[index++]);

        if (index >= 128) {
            index = 0;
        }

    }
}
// void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim ) {
//     if (htim == &htim6) {
//         HAL_ADC_Start(&hadc1);
//         uint16_t adc = HAL_ADC_GetValue(&hadc1);
//         /*  */
//         int16_t temp = (int16_t)adc - ADC_mid;
//
//         /*  */
//         temp *= GAIN_16;
//         adc = (uint32_t)pcm_max * (uint32_t)(temp + ADC_mid) / 4095  ;
//         if (adc > pcm_max){
//             adc = pcm_max;
//         }
//         pwm_out(adc);
//     }
//
// }
