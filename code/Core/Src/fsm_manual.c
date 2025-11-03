/*
 * fsm_manual.c
 *
 *  Created on: Nov 4, 2025
 *      Author: DoDo
 */

#include "fsm_manual.h"
#include "global.h"

static int manual_state = MANUAL_G1R2;

void fsm_manual_run() {
	if (system_mode != MODE_MANUAL) return;

	// Xử lý Nút 2
	if (isButton2Pressed()) {
		if (manual_state == MANUAL_R1G2) {
			manual_state = MANUAL_G1R2;
		}
		else {
			manual_state = MANUAL_R1G2;
		}
	}

	switch (manual_state) {
	case MANUAL_G1R2:
		setLight_Road1(2);
		setLight_Road2(0);
		break;
	case MANUAL_R1G2:
		setLight_Road1(0);
		setLight_Road2(2);
		break;
	default:
		manual_state = MANUAL_G1R2;
		break;
	}

	// Xử lý nháy LED
	if (timer2_flag == 1) {
		toggleAllYellowLEDs();
		setTimer2(250);
	}

	seven_seg_buffer[0] = 5;
	seven_seg_buffer[2] = 5; // "02"
	seven_seg_buffer[1] = manual_state;
	seven_seg_buffer[3] = manual_state;
}

