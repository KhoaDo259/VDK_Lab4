/*
 * fsm_automatic.c
 *
 *  Created on: Oct 27, 2025
 *      Author: DoDo
 */

#include "fsm_automatic.h"
#include "global.h"

#define INIT        0
#define STATE_R1G2  1 		// NS Đỏ, EW Xanh
#define STATE_R1Y2  2 		// NS Đỏ, EW Vàng
#define STATE_G1R2  3 		// NS Xanh, EW Đỏ
#define STATE_Y1R2  4 		// NS Vàng, EW Đỏ

static int auto_traffic_status = STATE_R1G2;
static int time_counter_1 = 5;
static int time_counter_2 = 3;

void fsm_automatic_run() {
	if (system_mode != MODE_NORMAL) return;

	if (timer_fsm_automatic_flag == 1) {
		timer_fsm_automatic_flag = 0; 	// Reset cờ ngay lập tức

		time_counter_1--;
		time_counter_2--;

		switch (auto_traffic_status) {
			case STATE_R1G2:
				if (time_counter_2 <= 0) {
					auto_traffic_status = STATE_R1Y2;
					time_counter_2 = time_duration_yellow;
				}
				break;
			case STATE_R1Y2:
				if (time_counter_2 <= 0) {
					auto_traffic_status = STATE_G1R2;
					time_counter_1 = time_duration_green;
					time_counter_2 = time_duration_red;
				}
				break;
			case STATE_G1R2:
				if (time_counter_1 <= 0) {
					auto_traffic_status = STATE_Y1R2;
					time_counter_1 = time_duration_yellow;
				}
				break;
			case STATE_Y1R2:
				if (time_counter_1 <= 0) {
					auto_traffic_status = STATE_R1G2;
					time_counter_1 = time_duration_red;
					time_counter_2 = time_duration_green;
				}
				break;
			default: // Trạng thái INIT
				auto_traffic_status = STATE_R1G2;
				time_counter_1 = time_duration_red;
				time_counter_2 = time_duration_green;
				break;
		}

	}

	switch (auto_traffic_status) {
		case STATE_R1G2:
			setLight_Road1(0); setLight_Road2(2); break;
		case STATE_R1Y2:
			setLight_Road1(0); setLight_Road2(1); break;
		case STATE_G1R2:
			setLight_Road1(2); setLight_Road2(0); break;
		case STATE_Y1R2:
			setLight_Road1(1); setLight_Road2(0); break;
		default:
			setLight_Road1(0); setLight_Road2(0); break;
	}

	int t1 = (time_counter_1 > 0) ? time_counter_1 : 0;
	int t2 = (time_counter_2 > 0) ? time_counter_2 : 0;

	seven_seg_buffer[0] = t1 % 10;
	seven_seg_buffer[2] = t1 % 10;
	seven_seg_buffer[1] = t2 % 10;
	seven_seg_buffer[3] = t2 % 10;
}
