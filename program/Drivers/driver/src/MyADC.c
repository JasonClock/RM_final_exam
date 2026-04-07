//
// Created by 18032 on 2026/2/3.
//

#include "../inc/MyADC.h"
#include <stm32g4xx_hal_adc.h>
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include <audio_pwm.h>


/*音频处理的参数*/
#define GAIN 4              //数字增益

#define pcm_max 13599       //音频信号满占空比
#define pcm_min 0           //音频信号0占空比
#define pcm_allow_max 13599   //允许的最大占空比的值
#define pcm_allow_min 0     //允许的最小占空比的值
#define NOISE_FLOOR 3      //输入的噪声门

// #define B0  14218
// #define B1  28436
// #define B2  14218
// #define A1 -11845
// #define A2  4181

#define B0  20623
#define B1  41246
#define B2  20623
#define A1 -19852
#define A2  10124

/* iir二阶滤波结构体 */
typedef struct
{
    int16_t x1;
    int16_t x2;
    int32_t y1;
    int32_t y2;
} IIR_State_t;

/*变量定义*/
static  IIR_State_t iir;

int16_t ADC_value[ADC_length] = {0,0,0,0};

uint16_t PCM_value[ADC_length] = {0,0,0,0};

uint16_t ADC_mid = 0 ;          //adc采样电压中间值

// 一阶低通软件滤波，截止频率约20kHz
int16_t adc_filter_1st_order(int16_t raw_data)
{
    static int32_t filter_state = 0; // 静态变量保存滤波状态，避免每次重置
    const uint8_t alpha = 1; // alpha=1，对应截止频率约20kHz (fs≈44kHz)

    // 一阶低通计算（用32位中间值，避免16位溢出）
    filter_state = (alpha * filter_state + (16 - alpha) * raw_data) / 16;

    // 边界限制，避免超出ADC差分范围 (-2048 to 2047)
    if(filter_state > 2047) filter_state = 2047;
    if(filter_state < -2048) filter_state = -2048;

    return (int16_t)filter_state;
}
int16_t IIR_LPF_Process(int16_t x)
{
    int32_t acc;

    acc  = (int32_t)B0 * x;
    acc += (int32_t)B1 * iir.x1;
    acc += (int32_t)B2 * iir.x2;
    acc -= (int32_t)A1 * iir.y1;
    acc -= (int32_t)A2 * iir.y2;

    acc >>= 15;   // Q15 → int16

    // 更新状态
    iir.x2 = iir.x1;
    iir.x1 = x;
    iir.y2 = iir.y1;
    iir.y1 = acc;

    // 饱和
    if (acc > 32767) acc = 32767;
    if (acc < -32768) acc = -32768;

    return (int16_t)acc;
}
void ADC_Calibration(void) {
    uint32_t sum = 0;
    uint8_t num_sample = 100;
    uint8_t cnt_sample = 0;
    uint16_t calib_buf[num_sample];
    HAL_TIM_Base_Start(&htim6);
    HAL_ADC_Start_DMA(&hadc5,(uint32_t*)calib_buf,num_sample);
    HAL_Delay(100); // 等待DMA传输完成
    while (cnt_sample < num_sample) {
        sum += calib_buf[cnt_sample++];
    }
    ADC_mid = (uint16_t)(sum /num_sample);
    HAL_ADC_Stop_DMA(&hadc5);
}


/*ADC初始化函数*/
void ADC_Init_auto(void) {
    MX_DMA_Init();
    MX_ADC5_Init();
    MX_TIM6_Init();

    HAL_ADCEx_Calibration_Start(&hadc5, ADC_DIFFERENTIAL_ENDED);
    ADC_Calibration();

}

void ADC_Start(void) {
    HAL_TIM_Base_Start(&htim6);
    // HAL_ADC_Start(&hadc1);
    HAL_ADCEx_Calibration_Start(&hadc5, ADC_DIFFERENTIAL_ENDED);
    HAL_ADC_Start_DMA(&hadc5,(uint32_t*)ADC_value,ADC_length);
}
// void process_value_each(void) {
//     HAL_ADC_Start(&hadc1);
//     while (__HAL_ADC_GET_FLAG(&hadc1,ADC_FLAG_EOC) == RESET);
//     if (__HAL_ADC_GET_FLAG(&hadc1,ADC_FLAG_EOC) == SET) {
//         PCM_value[0] = HAL_ADC_GetValue(&hadc1) / 4095 * 3400;
//         pwm_out(PCM_value[0]);
//         __HAL_ADC_CLEAR_FLAG(&hadc1, ADC_FLAG_EOC);
//     }
// }
void process_value(uint8_t home,uint8_t len) {
    for (uint8_t cnt = home;cnt < len;cnt++) {
        /* 计算信号值 */
        int16_t temp = (int16_t)ADC_value[cnt]-ADC_mid;


        //
        // /* 噪声门 */
        // if (temp < NOISE_FLOOR && temp >-NOISE_FLOOR)temp = 0 ;

        temp *= GAIN;

        // temp = IIR_LPF_Process(temp);
        // temp = adc_filter_1st_order(temp);

        /* 信号增益 */

        PCM_value[cnt] = (uint32_t)pcm_max * (uint32_t)(temp + 2048) >> 12  ;

        /* 削波 */
        if (PCM_value[cnt] >= pcm_allow_max){
            PCM_value[cnt] = pcm_allow_max;
        }else if (PCM_value[cnt] <= pcm_allow_min) {
            PCM_value[cnt] = pcm_allow_min;
        }

        /* 滤波 */
            // y[n] = a * x[n] + (1-a) * y[n-1]
        }
    }


// void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc) {
//
//     process_value(0, ADC_length / 2);
// }


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc){
    process_value(0, ADC_length);
}
