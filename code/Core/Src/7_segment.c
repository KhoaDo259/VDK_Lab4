/*
 * 7_segment.c
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#include "7_segment.h"
#include "global.h"

static const uint32_t segmentMap[10][7] = {
    // a,b,c,d,e,f,g
    {0,0,0,0,0,0,1}, // 0
    {1,0,0,1,1,1,1}, // 1
    {0,0,1,0,0,1,0}, // 2
    {0,0,0,0,1,1,0}, // 3
    {1,0,0,1,1,0,0}, // 4
    {0,1,0,0,1,0,0}, // 5
    {0,1,0,0,0,0,0}, // 6
    {0,0,0,1,1,1,1}, // 7
    {0,0,0,0,0,0,0}, // 8
    {0,0,0,0,1,0,0}  // 9
};

static void display7SEG(int num) {
    GPIO_TypeDef* ports[7] = {a_GPIO_Port, b_GPIO_Port, c_GPIO_Port,
    							d_GPIO_Port, e_GPIO_Port, f_GPIO_Port, g_GPIO_Port};
    uint16_t pins[7] = {a_Pin,b_Pin,c_Pin,d_Pin,e_Pin,f_Pin,g_Pin};

    if (num < 0 || num > 9) return;
    for (int i=0; i<7; i++) {
        HAL_GPIO_WritePin(ports[i], pins[i], segmentMap[num][i] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}

// Mảng các chân EN
static GPIO_TypeDef* EN_PORT[4] = {en0_GPIO_Port, en1_GPIO_Port, en2_GPIO_Port, en3_GPIO_Port};
static uint16_t EN_PIN[4] = {en0_Pin, en1_Pin, en2_Pin, en3_Pin};

static int scan_index = 0;

void scan7SEG() {
	for(int i = 0; i < 4; i++) {
		HAL_GPIO_WritePin(EN_PORT[i], EN_PIN[i], GPIO_PIN_SET);
	}

	display7SEG(seven_seg_buffer[scan_index]);
	HAL_GPIO_WritePin(EN_PORT[scan_index], EN_PIN[scan_index], GPIO_PIN_RESET);
	scan_index = (scan_index + 1) % 4;
}
