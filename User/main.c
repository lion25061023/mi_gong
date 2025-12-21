#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "ultra.h"
#include "PWM.h"
#include "Motor.h"
#include "migong.h"




int main(void)
{
	OLED_Init();
	ultra_Init();
	ultra_you_Init();
	Motor_Init();
	// Motor_SetPWM_you(82);
	// Motor_SetPWM_zuo(70);
	

	while (1)
	{
		
		ultra_send();
		
		if (zhong_state==1)
		{
			
			zhong_get_distance=distance(zhong_time);
			OLED_ShowString(2,1,"Z:");
			
			OLED_ShowNum(2,3,zhong_get_distance,5);
			zhong_state=0;
		}
		if (zuo_state==1)
		{
			OLED_ShowString(3,1,"L:");
			zuo_get_distance=distance(zuo_time);
			OLED_ShowNum(3,3,zuo_get_distance,5);
			zuo_state=0;
		}
		if (you_state==1)
		{
			you_get_distance=distance(you_time);
			OLED_ShowString(4,1,"R:");
			OLED_ShowNum(4,3,you_get_distance,5);
			you_state=0;
		}
		mi_gong();
		Delay_ms(50);
		//Motor_SetPWM_you(0);
		//Motor_SetPWM_zuo(80);
		
		
		
		
	}
}





