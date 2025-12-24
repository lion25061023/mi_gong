#include "stm32f10x.h"                  // Device header
#include "PWM.h"
// ain����a10��a11  bin����b10��b11
//������a  ������b
void Motor_Init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	
	PWM_Init();
}

void Motor_SetPWM_you(float PWM)
{
	if (PWM >= 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_10);
		GPIO_ResetBits(GPIOA, GPIO_Pin_11);
		if (PWM > 100) PWM = 100;
		PWM_SetCompare_you(PWM);
	}
	else
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_11);
		GPIO_ResetBits(GPIOA, GPIO_Pin_10);
		if (-PWM > 100) PWM = 100;
		PWM_SetCompare_you(-PWM);

	}
}

void Motor_SetPWM_zuo(float PWM)
{
	if (PWM >= 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_10);
		GPIO_ResetBits(GPIOB, GPIO_Pin_11);
		
		if (PWM > 100) PWM = 100;
		PWM_SetCompare_zuo(PWM);
	}
	else
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_11);
		GPIO_ResetBits(GPIOB, GPIO_Pin_10);
		
		if (-PWM > 100) PWM = 100;
		PWM_SetCompare_zuo(-PWM);
	}
}


void zhi_xing(void)
{
	Motor_SetPWM_you(60);
	Motor_SetPWM_zuo(60);
}


void tui_hou()
{
	Motor_SetPWM_you(-50);
	Motor_SetPWM_zuo(-40);
}
void zuo_zhuan()
{
	Motor_SetPWM_zuo(-40);
	Motor_SetPWM_you(60);
}

void you_zhuan()
{
	Motor_SetPWM_zuo(60);
	Motor_SetPWM_you(-40);
}


void ting_zhi(void)
{
   
    Motor_SetPWM_you(0);
    Motor_SetPWM_zuo(0);
}

void xiao_zuo()
{
	Motor_SetPWM_zuo(-30);
	Motor_SetPWM_you(60);
}

void xiao_you()
{
	Motor_SetPWM_you(-30);
	Motor_SetPWM_zuo(60);
}

