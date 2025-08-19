/*
 * servo.c
 *
 *  Created on: Aug 19, 2025
 *      Author: Enes
 */

#include "servo.h"
#include <stdlib.h>

struct Servo_t{
	TIM_HandleTypeDef* tim_handle;
	uint32_t tim_channel;
	uint16_t min_pulse_us;
	uint16_t max_pulse_us;
	float currentangle;
};

Servo_Handle_t Servo_Init(Servo_Config_t* config)
{
	Servo_Handle_t dev = (Servo_Handle_t)malloc(sizeof(struct Servo_t));
	if(dev==NULL) return NULL;

	dev->tim_handle=config->tim_handle;
	dev->tim_channel=config->tim_channel;
	dev->max_pulse_us=config->max_pulse_us;
	dev->min_pulse_us=config->min_pulse_us;
	dev->currentangle=0;
	HAL_TIM_PWM_Start(dev->tim_handle, dev->tim_channel);
	return dev;
}

void Servo_Destroy(Servo_Handle_t dev)
{
	if(dev!=NULL)
	{
		Servo_Detach(dev);
		free(dev);
	}
}

void Servo_SetAngle(Servo_Handle_t dev, float angle)
{
	if(dev==NULL) return;

	if(angle<0.0f) angle=0.0f;
	if(angle>180.0f) angle=180.0f;
	dev->currentangle=angle;
	uint32_t pulse = (angle / 180.0f) * (dev->max_pulse_us - dev->min_pulse_us) + dev->min_pulse_us;
	__HAL_TIM_SET_COMPARE(dev->tim_handle,dev->tim_channel,pulse);
}

void Servo_Detach(Servo_Handle_t dev)
{
	if(dev==NULL) return;
	HAL_TIM_PWM_Stop(dev->tim_handle, dev->tim_channel);
}
