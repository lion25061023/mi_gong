#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "ultra.h"


float zhong_get_distance;
float zuo_get_distance;
float you_get_distance;

void zhi_xing(void)
{
	Motor_SetPWM_you(50);
	Motor_SetPWM_zuo(50);
}


void tui_hou()
{
	Motor_SetPWM_you(-50);
	Motor_SetPWM_zuo(-50);
}
void zuo_zhuan()
{
	Motor_SetPWM_you(-60);
	Motor_SetPWM_zuo(60);
}

void you_zhuan()
{
	Motor_SetPWM_you(60);
	Motor_SetPWM_zuo(-60);
}

void mi_gong(void)
{
	if (zhong_get_distance > 50)
	{
		zhi_xing();
	}
	else
	{
		tui_hou();
	}
}