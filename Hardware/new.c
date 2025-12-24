#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "ultra.h"
#include "OLED.h"
#include "Delay.h"
#include "migong.h"


#define normal_you_state 0
#define you_turn_left_state 1
#define you_turn_right_state 2
#define normal_zuo_state 3
#define zuo_turn_right_state 5
#define will_you 6

#define you 0
#define zuo 1

#define turn_left_time 80 
#define turn_right_time 80
#define short_forward_time 100

uint16_t qie_huan ;
uint16_t state=0;

float error_distance;
float dt_you;
void normal_you (void)
{
	float target_right_distance = 8.0; // 目标右侧距离
	float kp = 3.0; // 比例系数，根据需要调整
	float kd = 0.5; // 微分系数，根据需要调整
	float base_speed = 55.0; // 基础速度，根据需要调整
	float last_error_distance = error_distance;
	error_distance = you_get_distance - target_right_distance;
	 dt_you= error_distance - last_error_distance;
	if (dt_you>5)
	{
		dt_you=5;
	}
	float correction = kp * error_distance + kd * dt_you;
	float left_speed = base_speed + correction;
	float right_speed = base_speed - correction;
	OLED_ShowSignedNum(2,10,(int)left_speed,3);
	OLED_ShowSignedNum(3,10,(int)right_speed,3);
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
}

void normal_zuo(void)
{
	float target_zuo_distance = 8.0; // 目标右侧距离
	float kp = 3.0; // 比例系数，根据需要调整
	float kd = 2; // 微分系数，根据需要调整
	float base_speed = 55.0; // 基础速度，根据需要调整
	float last_error_distance = error_distance;
	error_distance = zuo_get_distance - target_zuo_distance;
	float dt=error_distance - last_error_distance;
	if (dt>=5)
	{
		dt=5;
	}
	float correction = kp * error_distance + kd * dt;
	float left_speed = base_speed - correction;
	float right_speed = base_speed + correction;
	OLED_ShowSignedNum(2,10,(int)left_speed,3);
	OLED_ShowSignedNum(3,10,(int)right_speed,3);
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
}


void new_turn_left(void)
{
	Motor_SetPWM_zuo(-60);
	Motor_SetPWM_you(80);
	Delay_ms(turn_left_time);
}

void new_turn_right(void)
{
	Motor_SetPWM_zuo(80);
	Motor_SetPWM_you(-60);
	Delay_ms(turn_right_time);
	
}

void short_forward(void)
{
	Motor_SetPWM_zuo(50);
	Motor_SetPWM_you(50);
}

void new_state(void)
{
	//if (you_get_distance>50 && last_you_distance>50 ) qie_huan=zuo;
	
	
	
	if (you_get_distance>25 &&   last_you_distance>25 &&state==will_you)
	{
		state=you_turn_right_state;
	}
	
	
	else if (zhong_get_distance<12 && last_zhong_distance<12 )
	{
		if (qie_huan==you) state=you_turn_left_state;
		else if (qie_huan==zuo) state=zuo_turn_right_state;
		
	}
	
	
	else if (dt_you<5)
	{
		state=normal_you_state;
		
		//if (qie_huan==you) 
		//else if (qie_huan==zuo) state=normal_zuo_state;
	}
	else if (dt_you>5)
	{
		state=will_you;
	}
	
	
	
	
}





void new_migong(void)
{
	
	
	new_state();
	OLED_ShowNum(1,16,state,1);
	if (state==you_turn_left_state)
	{
		new_turn_left();
	}
	else if (state==you_turn_right_state)
	{
		new_turn_right();
	}
	else if (state==normal_you_state)
	{
		normal_you();
	}
	else if (state==normal_zuo_state)
	{
		normal_zuo();
	}
	else if (state==will_you)
	{
		short_forward();
		Delay_ms(short_forward_time);
	}

}