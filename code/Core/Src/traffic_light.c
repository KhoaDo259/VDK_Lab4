/*
 * traffic_light.c
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#include "traffic_light.h"

void setLight_Road1(int color) { // 0=RED, 1=YELLOW, 2=GREEN
    HAL_GPIO_WritePin(red1_GPIO_Port, red1_Pin, (color != 0));     // PB5
    HAL_GPIO_WritePin(red3_GPIO_Port, red3_Pin, (color != 0));     // PB9

    HAL_GPIO_WritePin(yellow1_GPIO_Port, yellow1_Pin, (color != 1)); // PB4
    HAL_GPIO_WritePin(yellow3_GPIO_Port, yellow3_Pin, (color != 1)); // PB10

    HAL_GPIO_WritePin(green1_GPIO_Port, green1_Pin, (color != 2)); // PB3
    HAL_GPIO_WritePin(green3_GPIO_Port, green3_Pin, (color != 2)); // PB11
}

void setLight_Road2(int color) { // 0=RED, 1=YELLOW, 2=GREEN
    HAL_GPIO_WritePin(red2_GPIO_Port, red2_Pin, (color != 0));     // PB6
    HAL_GPIO_WritePin(red4_GPIO_Port, red4_Pin, (color != 0));     // PB12

    HAL_GPIO_WritePin(yellow2_GPIO_Port, yellow2_Pin, (color != 1)); // PB7
    HAL_GPIO_WritePin(yellow4_GPIO_Port, yellow4_Pin, (color != 1)); // PB13

    HAL_GPIO_WritePin(green2_GPIO_Port, green2_Pin, (color != 2)); // PB8
    HAL_GPIO_WritePin(green4_GPIO_Port, green4_Pin, (color != 2)); // PB14
}

void toggleAllRedLEDs() {
    HAL_GPIO_TogglePin(red1_GPIO_Port, red1_Pin);     // PB5
    HAL_GPIO_TogglePin(red3_GPIO_Port, red3_Pin);     // PB9
    HAL_GPIO_TogglePin(red2_GPIO_Port, red2_Pin);     // PB6
    HAL_GPIO_TogglePin(red4_GPIO_Port, red4_Pin);     // PB12
}

void toggleAllYellowLEDs() {
    HAL_GPIO_TogglePin(yellow1_GPIO_Port, yellow1_Pin); // PB4
    HAL_GPIO_TogglePin(yellow3_GPIO_Port, yellow3_Pin); // PB10
    HAL_GPIO_TogglePin(yellow2_GPIO_Port, yellow2_Pin); // PB7
    HAL_GPIO_TogglePin(yellow4_GPIO_Port, yellow4_Pin); // PB13
}

void toggleAllGreenLEDs() {
    HAL_GPIO_TogglePin(green1_GPIO_Port, green1_Pin); // PB3
    HAL_GPIO_TogglePin(green3_GPIO_Port, green3_Pin); // PB11
    HAL_GPIO_TogglePin(green2_GPIO_Port, green2_Pin); // PB8
    HAL_GPIO_TogglePin(green4_GPIO_Port, green4_Pin); // PB14
}

void turnOffAllLEDs() {
    setLight_Road1(99); // 99 = Tắt
    setLight_Road2(99); // 99 = Tắt
}
