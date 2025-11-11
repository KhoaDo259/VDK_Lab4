/*
 * global.c
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#include "global.h"

int system_mode = MODE_NORMAL;

int timer_fsm_automatic_flag = 0;
int timer_fsm_blinking_flag = 0;

int time_duration_red = 5;
int time_duration_yellow = 2;
int time_duration_green = 3;

int seven_seg_buffer[4] = {0, 0, 0, 0};
