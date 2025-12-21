#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "ultra.h"
#include "OLED.h"
#include "Delay.h"

#define wall_distance     15.0  // 墙壁距离阈值(cm) - 小于此值为墙
#define forward_safe_distance 25.0  // 前方安全距离 - 小于此值需要转向
#define side_safe_distance  5.0  // 侧方安全距离 - 用于修正行走偏移
#define turn_time_ms    300   // 转弯时间(ms) - 90度转弯所需时间
#define back_time_ms        200   // 后退时间(ms) - 后退一段距离的时间
#define forward_time_ms     100    // 前进速度(PWM占空比)

#define wall 1
#define no_wall 0






//迷宫状态
uint8_t is_zuo_wall=no_wall;
uint8_t is_you_wall=no_wall;
uint8_t is_qian_wall=no_wall;




float zhong_get_distance;
float zuo_get_distance;
float you_get_distance;

void zhi_xing(void)
{
	Motor_SetPWM_you(60);
	Motor_SetPWM_zuo(60);
}


void tui_hou()
{
	Motor_SetPWM_you(-60);
	Motor_SetPWM_zuo(-60);
}
void zuo_zhuan()
{
	Motor_SetPWM_zuo(-60);
	Motor_SetPWM_you(60);
}

void you_zhuan()
{
	Motor_SetPWM_zuo(60);
	Motor_SetPWM_you(-60);
}


void ting_zhi(void)
{
   
    Motor_SetPWM_you(0);
    Motor_SetPWM_zuo(0);
}


void get_wall_info(void)
{
	is_zuo_wall = (zuo_get_distance < wall_distance) ? wall : no_wall;
	is_you_wall = (you_get_distance < wall_distance) ? wall : no_wall;
	is_qian_wall = (zhong_get_distance < wall_distance) ? wall : no_wall;

}


void mi_gong(void)
{
	get_wall_info();

	if (is_qian_wall == no_wall && is_zuo_wall == no_wall && is_you_wall == no_wall) //前方无墙，左右无墙
	{
		OLED_ShowString(1,1,"go ahead");
		zhi_xing();
		//Delay_ms(forward_time_ms);

	}
	else if (is_qian_wall == wall && is_zuo_wall == no_wall && is_you_wall == no_wall) //前方有墙，左无墙，右无墙
	{
		OLED_ShowString(1,1,"turn left");
		zuo_zhuan();
		Delay_ms(turn_time_ms);

	}
	else if (is_qian_wall == no_wall && is_zuo_wall == wall && is_you_wall == no_wall) //前方无墙，左有墙，右无墙
	{
		OLED_ShowString(1,1,"go ahead");
		zhi_xing();
		//Delay_ms(forward_time_ms);
	}
	else if (is_qian_wall == no_wall && is_zuo_wall == no_wall && is_you_wall == wall) //前方无墙，左无墙，右有墙
	{
		OLED_ShowString(1,1,"go ahead");
		zhi_xing();
		//Delay_ms(forward_time_ms);
	}
	else if (is_qian_wall == no_wall && is_zuo_wall == wall && is_you_wall == wall) //前方无墙，左有墙，右有墙
	{
		OLED_ShowString(1,1,"turn left");
		zuo_zhuan();
		Delay_ms(turn_time_ms);
	}
	else if (is_qian_wall == wall && is_zuo_wall == wall && is_you_wall == no_wall) //前方有墙，左有墙，右无墙
	{
		OLED_ShowString(1,1,"turn right");
		you_zhuan();
		Delay_ms(turn_time_ms);
	}
	else if (is_qian_wall == wall && is_zuo_wall == no_wall && is_you_wall == wall) //前方有墙，左无墙，右有墙
	{
		OLED_ShowString(1,1,"turn left");
		zuo_zhuan();
		Delay_ms(turn_time_ms);
	}
	else if (is_qian_wall == wall && is_zuo_wall == wall && is_you_wall == wall) //前方有墙，左有墙，右有墙
	{
		OLED_ShowString(1,1,"back");
		tui_hou();
		Delay_ms(back_time_ms);
		you_zhuan();
		Delay_ms(turn_time_ms);
	}
	else //默认情况
	{
		OLED_ShowString(1,1,"?");
		//zhi_xing();
		//Delay_ms(forward_time_ms);
	}
}

