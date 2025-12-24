#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "ultra.h"
#include "OLED.h"
#include "Delay.h"

#define wall_distance     15.0  // 墙壁距离阈值(cm) - 小于此值为墙
#define forward_safe_distance 25.0  // 前方安全距离 - 小于此值需要转向
#define side_safe_distance  5.0  // 侧方安全距离 - 用于修正行走偏移
#define turn_time_ms    10   // 转弯时间(ms) - 90度转弯所需时间
#define back_time_ms        100   // 后退时间(ms) - 后退一段距离的时间
#define forward_time_ms     100    // 前进速度(PWM占空比)
#define wait_turn_time_ms 70    // 转弯前等待时间(ms)

#define wall 1
#define no_wall 0



uint16_t mi_gong_state=0;

uint16_t death_count=0;


//迷宫状态
uint8_t is_zuo_wall=no_wall;
uint8_t is_you_wall=no_wall;
uint8_t is_qian_wall=no_wall;




float zhong_get_distance;
float zuo_get_distance;
float you_get_distance;

float last_zhong_distance;
float last_zuo_distance;
float last_you_distance;


float last_fast_zhong_distance;
float last_fast_zuo_distance;
float last_fast_you_distance;


void get_wall_info(void)
{
	is_zuo_wall = (zuo_get_distance < wall_distance) ? wall : no_wall;
	is_you_wall = (you_get_distance < wall_distance) ? wall : no_wall;
	is_qian_wall = (zhong_get_distance < wall_distance) ? wall : no_wall;

}


void check_death(void)
{
	OLED_ShowNum(4,11,death_count,3);
	if (zhong_get_distance-last_zhong_distance<0.5 && zhong_get_distance-last_zhong_distance>-0.5)
		{
			death_count++;
			if (death_count>100)
			{
				OLED_ShowString(1,1,"death         ");
				if (zhong_get_distance < 13)
				{
					tui_hou();
					Delay_ms(back_time_ms);
				}
				else
				{
					zhi_xing();
					Delay_ms(forward_time_ms);
				}
			}
		}
	else if (zuo_get_distance-last_zuo_distance<0.5 && zuo_get_distance-last_zuo_distance>-0.5)
	{
			death_count++;
			if (death_count>100)
			{
				OLED_ShowString(1,1,"death      ");
				if (zuo_get_distance < 6)
				{
					tui_hou();
					Delay_ms(back_time_ms);
				}
				else
				{
					zhi_xing();
					Delay_ms(forward_time_ms);
				}
			}
	}
	else if (you_get_distance-last_you_distance<0.5 && you_get_distance-last_you_distance>-0.5)
	{
			death_count++;
			if (death_count>100)
			{
				if (you_get_distance < 6)
				{
					tui_hou();
					Delay_ms(back_time_ms);
				}
				else
				{
					zhi_xing();
					Delay_ms(forward_time_ms);
				}
			}
	}
	else
	{
		death_count=0;
	}
}

void xia_dao(void)
{

	if (zuo_get_distance >30 && zhong_get_distance <18  && last_zuo_distance>30 && last_zhong_distance<18) //第一个左转
	{
		
		Motor_SetPWM_zuo(40);
		Motor_SetPWM_you(40);
		if (mi_gong_state==0 && zhong_get_distance<14)
		{
			mi_gong_state=1;
		}
	}
	
	
	OLED_ShowString(1,1,"narrow road      ");
	float error_distance = zuo_get_distance - you_get_distance;
	float last_error_distance = last_zuo_distance - last_you_distance;
	float Kp = 1.5; // 比例系数，根据需要调整
	float Kd = 2.0; // 微分系数，根据需要调整
	float correction = Kp * error_distance + Kd * (error_distance - last_error_distance);
	float base_speed = 60.0; // 基础速度，根据需要调整
	float left_speed = base_speed - correction;
	float right_speed = base_speed + correction;
	if (left_speed > 100.0) left_speed = 100.0;
	if (right_speed > 100.0) right_speed = 100.0;
	OLED_ShowNum(2,10,(int)left_speed,3);
	OLED_ShowNum(3,10,(int)right_speed,3);
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);

	
}


void zhuan_hou_xing(void)
{
	OLED_ShowString(1,1,"zhuan hou      ");
	float target_right_distance = 6.0; // 目标右侧距离
	float error_distance = you_get_distance - target_right_distance;
	float last_error_distance = last_you_distance - target_right_distance;
	float Kp = 2.0; // 比例系数，根据需要调整
	float Kd = 1.0; // 微分系数，根据需要调整
	float correction = Kp * error_distance + Kd * (error_distance - last_error_distance);
	float base_speed = 50.0; // 基础速度，根据需要调整
	float left_speed = base_speed + correction;
	float right_speed = base_speed - correction;
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
	if (zhong_get_distance>30 && zuo_get_distance>40 && last_zhong_distance>30 && last_zuo_distance>40)
	{
		mi_gong_state=3;
	}

}

void turn_left(void)
{
	
	OLED_ShowString(1,1,"turn left      ");
	zuo_get_distance -= 20;
	float error_distance = zhong_get_distance - 10.0; // 目标前方距离
	float Kp = 5; // 比例系数，根据需要调整
	float correction = Kp * error_distance;
	float base_speed = 60.0; // 基础速度，根据需要调整
	float left_speed = base_speed - correction;
	float right_speed = base_speed + correction;
	if (left_speed > 100.0) left_speed = 100.0;
	if (right_speed > 100.0) right_speed = 100.0;
	OLED_ShowNum(2,10,(int)left_speed,3);
	OLED_ShowNum(3,10,(int)right_speed,3);
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);

	if (zhong_get_distance>20 && you_get_distance>6 && last_zhong_distance>20 && last_you_distance>6 && mi_gong_state==1)
	{
		Delay_ms(wait_turn_time_ms);
		mi_gong_state=2;
	}
	


	else if (zhong_get_distance<50 && zuo_get_distance>40 && last_zhong_distance<50 && last_zuo_distance>40 && mi_gong_state==3)
	{
		mi_gong_state=4;
	}
}

void kuan_dao(void)
{
	
	OLED_ShowString(1,1,"wide road      ");
	float target_right_distance = 10.0; // 目标右侧距离
	float kp = 3.0; // 比例系数，根据需要调整
	float kd = 1.0; // 微分系数，根据需要调整
	float base_speed = 60.0; // 基础速度，根据需要调整
	float error_distance = you_get_distance - target_right_distance;
	float last_error_distance = last_you_distance - target_right_distance;
	float correction = kp * error_distance + kd * (error_distance - last_error_distance);
	float left_speed = base_speed + correction;
	float right_speed = base_speed - correction;
	OLED_ShowNum(2,10,(int)left_speed,3);
	OLED_ShowNum(3,10,(int)right_speed,3);
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
	if (zhong_get_distance<40 && zuo_get_distance<15)
	{
		mi_gong_state=5;
	}
}

void turn_right(void)
{
	
	OLED_ShowString(1,1,"turn right      ");
	float left_speed = 80.0;
	float right_speed = 60.0;
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
	
	
	if (zhong_get_distance>40 && you_get_distance<10)
	{
		mi_gong_state=6;
	}
}

void final_out(void)
{
	OLED_ShowString(1,1,"final out      ");
	float target_right_distance = 10.0; // 目标右侧距离
	float error_distance = you_get_distance - target_right_distance;
	float Kp = 4.0; // 比例系数，根据需要调整
	float correction = Kp * error_distance;
	float base_speed = 60.0; // 基础速度，根据需要调整
	float left_speed = base_speed + correction;
	float right_speed = base_speed - correction;
	Motor_SetPWM_zuo(left_speed);
	Motor_SetPWM_you(right_speed);
}












void mi_gong(void)
{
	OLED_ShowNum(4,16,mi_gong_state,1);
	if (mi_gong_state==0)
	{
		check_death();
		xia_dao();
	}
	else if (mi_gong_state==1)
	{
		check_death();
		turn_left();
	}
	else if (mi_gong_state==2)
	{
		check_death();
		zhuan_hou_xing();
	}
	else if (mi_gong_state==3)
	{
		check_death();
		turn_left();
	}
	else if (mi_gong_state==4)
	{
		check_death();
		kuan_dao();
	}
	else if (mi_gong_state==5)
	{
		check_death();
		turn_right();
	}
	else if (mi_gong_state==6)
	{
		check_death();
		final_out();
	}




	
	
	
	
	
	
	
	
	
	
	

	
	
	
	
	
	
	
	
	
	
	// if (is_qian_wall == no_wall && is_zuo_wall == no_wall && is_you_wall == no_wall) //前方无墙，左右无墙
	// {
		// OLED_ShowString(1,1,"go ahead");
		// zhi_xing();
		// //Delay_ms(forward_time_ms);

	// }
	// else if (is_qian_wall == wall && is_zuo_wall == no_wall && is_you_wall == no_wall) //前方有墙，左无墙，右无墙
	// {
		// OLED_ShowString(1,1,"turn left");
		// zuo_zhuan();
		// Delay_ms(turn_time_ms);

	// }
	// else if (is_qian_wall == no_wall && is_zuo_wall == wall && is_you_wall == no_wall) //前方无墙，左有墙，右无墙
	// {
		// OLED_ShowString(1,1,"go ahead");
		// zhi_xing();
		// //Delay_ms(forward_time_ms);
	// }
	// else if (is_qian_wall == no_wall && is_zuo_wall == no_wall && is_you_wall == wall) //前方无墙，左无墙，右有墙
	// {
		// OLED_ShowString(1,1,"go ahead");
		// zhi_xing();
		// //Delay_ms(forward_time_ms);
	// }
	// else if (is_qian_wall == no_wall && is_zuo_wall == wall && is_you_wall == wall) //前方无墙，左有墙，右有墙
	// {
		// OLED_ShowString(1,1,"turn left");
		// zuo_zhuan();
		// Delay_ms(turn_time_ms);
	// }
	// else if (is_qian_wall == wall && is_zuo_wall == wall && is_you_wall == no_wall) //前方有墙，左有墙，右无墙
	// {
		// OLED_ShowString(1,1,"turn right");
		// you_zhuan();
		// Delay_ms(turn_time_ms);
	// }
	// else if (is_qian_wall == wall && is_zuo_wall == no_wall && is_you_wall == wall) //前方有墙，左无墙，右有墙
	// {
		// OLED_ShowString(1,1,"turn left");
		// zuo_zhuan();
		// Delay_ms(turn_time_ms);
	// }
	// else if (is_qian_wall == wall && is_zuo_wall == wall && is_you_wall == wall) //前方有墙，左有墙，右有墙
	// {
		// OLED_ShowString(1,1,"back");
		// tui_hou();
		// Delay_ms(back_time_ms);
		// you_zhuan();
		// Delay_ms(turn_time_ms);
	// }
	// else //默认情况
	// {
		// OLED_ShowString(1,1,"?");
		// //zhi_xing();
		// //Delay_ms(forward_time_ms);
	// }
}

