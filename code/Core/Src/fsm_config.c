/*
 * fsm_config.c
 *
 *  Created on: Nov 4, 2025
 *      Author: DoDo
 */

#include "fsm_config.h"
#include "global.h"

static int temp_duration = 0;
static int last_config_mode = 0;

void system_mode_update() {
	if (isButton1Pressed()) {
		system_mode++;
		if (system_mode > 5) {
			system_mode = MODE_NORMAL;
		}

		turnOffAllLEDs();

		if (system_mode != MODE_NORMAL) {
			setTimer2(250);
		}
	}
}

void fsm_config_run() {
	if (system_mode < MODE_MODIFY_RED || system_mode > MODE_MODIFY_GREEN) {
		last_config_mode = 0;
		return;
	}

	if (system_mode != last_config_mode) {
		if (system_mode == MODE_MODIFY_RED) {
			temp_duration = time_duration_red;
		} else if (system_mode == MODE_MODIFY_YELLOW) {
			temp_duration = time_duration_yellow;
		} else if (system_mode == MODE_MODIFY_GREEN) {
			temp_duration = time_duration_green;
		}
		last_config_mode = system_mode;
	}

	if (isButton2Pressed()) {
		temp_duration++;
		if (temp_duration > 9) {
			temp_duration = 1;
		}
	}

	if (timer2_flag == 1) {
		if (system_mode == MODE_MODIFY_RED) toggleAllRedLEDs();
		else if (system_mode == MODE_MODIFY_YELLOW) toggleAllYellowLEDs();
		else if (system_mode == MODE_MODIFY_GREEN) toggleAllGreenLEDs();
		setTimer2(250);
	}

	switch (system_mode) {
		case MODE_MODIFY_RED:
			if (isButton3Pressed()) {
				time_duration_red = temp_duration;
			}
			seven_seg_buffer[0] = 2;
			seven_seg_buffer[2] = 2;
			seven_seg_buffer[1] = temp_duration;
			seven_seg_buffer[3] = temp_duration;
			break;

		case MODE_MODIFY_YELLOW:
			if (isButton3Pressed()) {
				time_duration_yellow = temp_duration;
			}
			seven_seg_buffer[0] = 3;
			seven_seg_buffer[2] = 3;
			seven_seg_buffer[1] = temp_duration;
			seven_seg_buffer[3] = temp_duration;
			break;

		case MODE_MODIFY_GREEN:
			if (isButton3Pressed()) {
				time_duration_green = temp_duration;
			}
			seven_seg_buffer[0] = 4;
			seven_seg_buffer[2] = 4;
			seven_seg_buffer[1] = temp_duration;
			seven_seg_buffer[3] = temp_duration;
			break;
	}
}


