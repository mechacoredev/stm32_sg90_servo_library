/*
 * servo.h
 *
 *  Created on: Aug 19, 2025
 *      Author: Enes
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include "stm32f4xx_hal.h"

struct Servo_t;
typedef struct Servo_t* Servo_Handle_t;

typedef struct{
	TIM_HandleTypeDef* tim_handle;
	uint32_t tim_channel;

	uint16_t min_pulse_us;
	uint16_t max_pulse_us;
}Servo_Config_t;

Servo_Handle_t Servo_Init(Servo_Config_t* config);

void Servo_Destroy(Servo_Handle_t dev);

void Servo_SetAngle(Servo_Handle_t dev, float angle);

void Servo_Detach(Servo_Handle_t dev);

#endif /* INC_SERVO_H_ */
