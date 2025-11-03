/*
 * traffic_light.h
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"

void setLight_Road1(int color);
void setLight_Road2(int color);

void toggleAllRedLEDs();
void toggleAllYellowLEDs();
void toggleAllGreenLEDs();
void turnOffAllLEDs();

#endif /* INC_TRAFFIC_LIGHT_H_ */
