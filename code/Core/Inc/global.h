/*
 * global.h
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "button.h"
#include "7_segment.h"
#include "traffic_light.h"

#define MODE_NORMAL         1
#define MODE_MODIFY_RED     2
#define MODE_MODIFY_YELLOW  3
#define MODE_MODIFY_GREEN   4
#define MODE_MANUAL			5

extern int system_mode;

extern int timer_fsm_automatic_flag;
extern int timer_fsm_blinking_flag;

extern int time_duration_red;
extern int time_duration_yellow;
extern int time_duration_green;

extern int seven_seg_buffer[4];

#endif /* INC_GLOBAL_H_ */
