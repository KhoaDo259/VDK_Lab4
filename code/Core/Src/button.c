/*
 * button.c
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#include "button.h"

#define NUM_BUTTONS 	3
#define DEBOUNCE_TIME 	5

// Các mảng cho 3 nút
static GPIO_PinState buttonBuffer[NUM_BUTTONS];
static GPIO_PinState debounceButton[NUM_BUTTONS];
static int counterForDebounce[NUM_BUTTONS];
static int buttonFlag[NUM_BUTTONS];

// Mảng map Pin
static GPIO_TypeDef* BUTTON_PORT[NUM_BUTTONS] = {button1_GPIO_Port, button2_GPIO_Port, button3_GPIO_Port};
static uint16_t BUTTON_PIN[NUM_BUTTONS] = {button1_Pin, button2_Pin, button3_Pin};

int isButton1Pressed() {
	if (buttonFlag[0] == 1) {
		buttonFlag[0] = 0;
		return 1;
	}
	return 0;
}

int isButton2Pressed() {
    if (buttonFlag[1] == 1) {
        buttonFlag[1] = 0;
        return 1;
    }
    return 0;
}

int isButton3Pressed() {
    if (buttonFlag[2] == 1) {
        buttonFlag[2] = 0;
        return 1;
    }
    return 0;
}

void getKeyInput() {
	for (int i = 0; i < NUM_BUTTONS; i++) {
		GPIO_PinState currentState = HAL_GPIO_ReadPin(BUTTON_PORT[i], BUTTON_PIN[i]);

		if (currentState != buttonBuffer[i]) {
			counterForDebounce[i] = DEBOUNCE_TIME;
			buttonBuffer[i] = currentState;
		} else {
			// Trạng thái ổn định
			if (counterForDebounce[i] > 0) {
				counterForDebounce[i]--;
				if (counterForDebounce[i] == 0) {
					// Đã qua thời gian chống rung
					if (debounceButton[i] == GPIO_PIN_SET && currentState == GPIO_PIN_RESET) {
						// Đây là sự kiện nhấn-thả
						buttonFlag[i] = 1;
					}
					debounceButton[i] = currentState;
				}
			}
		}
	}
}


