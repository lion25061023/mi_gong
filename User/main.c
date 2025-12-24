#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "ultra.h"
#include "PWM.h"
#include "Motor.h"
#include "migong.h"
#include "new.h"


uint16_t last_zhong_count;
uint16_t last_zuo_count;
uint16_t last_you_count;



int main(void)
{
	OLED_Init();
	ultra_Init();
	ultra_you_Init();
	Motor_Init();
	

	while (1)
	{
		
		
		ultra_send();
		
		if (zhong_state==1)
		{
			
			last_fast_zhong_distance=zhong_get_distance;
			last_zhong_count++;
			OLED_ShowNum(1,1,last_zhong_count,3);
			if (last_zhong_count>25)
			{
				last_zhong_distance=zhong_get_distance;
				last_zhong_count=0;
			}
			
			zhong_get_distance=distance(zhong_time);
			OLED_ShowString(2,1,"Z:");
			OLED_ShowNum(2,3,zhong_get_distance,3);
			zhong_state=0;
		}
		if (zuo_state==1)
		{
			last_fast_zuo_distance=zuo_get_distance;
			last_zuo_count++;
			//OLED_ShowNum(1,5,last_zuo_count,3);
			if (last_zuo_count>100)
			{
				last_zuo_distance=zuo_get_distance;
				last_zuo_count=0;
			}
			zuo_get_distance=distance(zuo_time);
			OLED_ShowString(3,1,"L:");
			OLED_ShowNum(3,3,zuo_get_distance,3);
			zuo_state=0;
		}
		if (you_state==1)
		{
			
			last_fast_you_distance=you_get_distance;
			last_you_count++;
			OLED_ShowNum(1,5,last_you_count,3);
			OLED_ShowNum(1,10,last_you_distance,3);
			if (last_you_count>100)
			{
				last_you_distance=you_get_distance;
				last_you_count=0;
			}
			you_get_distance=distance(you_time);
			OLED_ShowString(4,1,"R:");
			OLED_ShowNum(4,3,you_get_distance,3);
			you_state=0;
		}
		new_migong();
				
		
		
	}
}





