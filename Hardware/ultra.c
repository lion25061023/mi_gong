#include "stm32f10x.h"                  // Device header
#include "Delay.h"

uint32_t zhong_time;
uint32_t zhong_state;

uint32_t zuo_time;
uint32_t zuo_state;

uint32_t you_time;
uint32_t you_state;


void ultra_Init(void)
{

	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);			//开启TIM4的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);			//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);			//开启GPIOA的时钟
	
	
	
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);							//将PB6引脚初始化为上拉输入
	
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);							//将PB5引脚初始化
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM4);		
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;               //计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;               //预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);             //将结构体变量交给TIM_TimeBaseInit，配置TIM4的时基单元
	
	
	//配置输入捕获 （输入捕获指的是边沿检测后，自动将cnt存入ccr中，就可以读取ccr（寄存器））
	/*PWMI模式初始化*/
	TIM_ICInitTypeDef TIM_ICInitStructure;							//定义结构体变量
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
	TIM_ICInitStructure.TIM_ICFilter = 0x1;							//输入滤波器参数，可以过滤信号抖动
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;		//极性，选择为上升沿触发捕获
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;			//捕获预分频，选择不分频，每次信号都触发捕获
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;	//输入信号交叉，选择直通，不交叉
	TIM_PWMIConfig(TIM4, &TIM_ICInitStructure);						//将结构体变量交给TIM_PWMIConfig，配置TIM3的输入捕获通道
																	//此函数同时会把另一个通道配置为相反的配置，实现PWMI模式
																	
	/*选择触发源及从模式*/
	TIM_SelectInputTrigger(TIM4, TIM_TS_TI1FP1);					//触发源选择TI1FP1
	TIM_SelectSlaveMode(TIM4, TIM_SlaveMode_Reset);					//从模式选择复位
	TIM_SelectMasterSlaveMode(TIM4, TIM_MasterSlaveMode_Enable);		//即TI1产生上升沿时，会触发CNT归零


	TIM_ITConfig(TIM4, TIM_IT_CC2, ENABLE);   // 使能两个通道中断
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
	
	
	/*TIM使能*/
	TIM_Cmd(TIM4, ENABLE);			//使能TIM4，定时器开始运行
	
	
	//左超声初始化
	
	
	
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);			//开启TIM1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);			//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);			//开启GPIOA的时钟
	
	
	
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure_zuo;
	GPIO_InitStructure_zuo.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure_zuo.GPIO_Pin = GPIO_Pin_8 ;
	GPIO_InitStructure_zuo.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure_zuo);							//将PA0引脚初始化为上拉输入
	
	
	GPIO_InitStructure_zuo.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure_zuo.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure_zuo.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure_zuo);							//将PA9引脚初始化
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM1);		
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure_zuo;				//定义结构体变量
	TIM_TimeBaseInitStructure_zuo.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure_zuo.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure_zuo.TIM_Period = 65536 - 1;               //计数周期，即ARR的值
	TIM_TimeBaseInitStructure_zuo.TIM_Prescaler = 72 - 1;               //预分频器，即PSC的值
	TIM_TimeBaseInitStructure_zuo.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure_zuo);             //将结构体变量交给TIM_TimeBaseInit，配置TIM1的时基单元
	
	
	//配置输入捕获 （输入捕获指的是边沿检测后，自动将cnt存入ccr中，就可以读取ccr（寄存器））
	/*PWMI模式初始化*/
	TIM_ICInitTypeDef TIM_ICInitStructure_zuo;							//定义结构体变量
	TIM_ICInitStructure_zuo.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
	TIM_ICInitStructure_zuo.TIM_ICFilter = 0x1;							//输入滤波器参数，可以过滤信号抖动
	TIM_ICInitStructure_zuo.TIM_ICPolarity = TIM_ICPolarity_Rising;		//极性，选择为上升沿触发捕获
	TIM_ICInitStructure_zuo.TIM_ICPrescaler = TIM_ICPSC_DIV1;			//捕获预分频，选择不分频，每次信号都触发捕获
	TIM_ICInitStructure_zuo.TIM_ICSelection = TIM_ICSelection_DirectTI;	//输入信号交叉，选择直通，不交叉
	TIM_PWMIConfig(TIM1, &TIM_ICInitStructure_zuo);						//将结构体变量交给TIM_PWMIConfig，配置TIM3的输入捕获通道
																	//此函数同时会把另一个通道配置为相反的配置，实现PWMI模式
																	
	/*选择触发源及从模式*/
	TIM_SelectInputTrigger(TIM1, TIM_TS_TI1FP1);					//触发源选择TI1FP1
	TIM_SelectSlaveMode(TIM1, TIM_SlaveMode_Reset);					//从模式选择复位
	TIM_SelectMasterSlaveMode(TIM1, TIM_MasterSlaveMode_Enable);		//即TI1产生上升沿时，会触发CNT归零


	TIM_ITConfig(TIM1, TIM_IT_CC2, ENABLE);   // 使能两个通道中断
	
	NVIC_InitTypeDef NVIC_InitStructure_zuo;
	NVIC_InitStructure_zuo.NVIC_IRQChannel = TIM1_CC_IRQn;
    NVIC_InitStructure_zuo.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure_zuo.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure_zuo.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure_zuo);
	
	
	/*TIM使能*/
	TIM_Cmd(TIM1, ENABLE);			//使能TIM1，定时器开始运行
	TIM_CtrlPWMOutputs(TIM1, ENABLE);  // 必须的
	
	
	
	
	
	
	
	
	
	
	
	
	
}

void ultra_you_Init(void)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);			//开启TIM4的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);			//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);			//开启GPIOA的时钟
	
	
	
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);							//将PA0初始化为上拉输入
	
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);							//将PB5引脚初始化
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM2);		
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;               //计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;               //预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);             //将结构体变量交给TIM_TimeBaseInit，配置TIM4的时基单元
	
	
	//配置输入捕获 （输入捕获指的是边沿检测后，自动将cnt存入ccr中，就可以读取ccr（寄存器））
	/*PWMI模式初始化*/
	TIM_ICInitTypeDef TIM_ICInitStructure;							//定义结构体变量
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
	TIM_ICInitStructure.TIM_ICFilter = 0x1;							//输入滤波器参数，可以过滤信号抖动
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;		//极性，选择为上升沿触发捕获
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;			//捕获预分频，选择不分频，每次信号都触发捕获
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;	//输入信号交叉，选择直通，不交叉
	TIM_PWMIConfig(TIM2, &TIM_ICInitStructure);						//将结构体变量交给TIM_PWMIConfig，配置TIM3的输入捕获通道
																	//此函数同时会把另一个通道配置为相反的配置，实现PWMI模式
																	
	/*选择触发源及从模式*/
	TIM_SelectInputTrigger(TIM2, TIM_TS_TI1FP1);					//触发源选择TI1FP1
	TIM_SelectSlaveMode(TIM2, TIM_SlaveMode_Reset);					//从模式选择复位
	TIM_SelectMasterSlaveMode(TIM2, TIM_MasterSlaveMode_Enable);		//即TI1产生上升沿时，会触发CNT归零


	TIM_ITConfig(TIM2, TIM_IT_CC2, ENABLE);   // 使能两个通道中断
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
	
	
	/*TIM使能*/
	TIM_Cmd(TIM2, ENABLE);			//使能TIM4，定时器开始运行
}


//}
//uint32_t ultra_Measure(void)
//{
//    // 1. 发送触发脉冲
//    GPIO_SetBits(GPIOB, GPIO_Pin_5);
//    Delay_us(15);
//    GPIO_ResetBits(GPIOB, GPIO_Pin_5);
//    
//    // 2. 等待ECHO变高（带超时）
//    uint32_t timeout = 10000;  // 超时计数器
//    while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6) == 0)
//    {
//        if(--timeout == 0) return 0;  // 超时返回0
//    }
//    
//    // 3. 等待ECHO变低（测量高电平持续时间）
//    timeout = 30000;  // 对应约5米距离
//    while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6) == 1)
//    {
//        if(--timeout == 0) return 0;  // 超时返回0
//    }
//    
//    // 4. 返回定时器捕获的时间差
//    return ultra_gettime();
//}


void ultra_send(void)
{
	
	
	GPIO_SetBits(GPIOB, GPIO_Pin_5);
	GPIO_SetBits(GPIOA, GPIO_Pin_12);
	GPIO_SetBits(GPIOA, GPIO_Pin_3);
	
	
    Delay_us(15);
    GPIO_ResetBits(GPIOB, GPIO_Pin_5);
	GPIO_ResetBits(GPIOA, GPIO_Pin_12);
	GPIO_ResetBits(GPIOA, GPIO_Pin_3);
	
}

float distance(uint32_t time)
{
	
	return time*0.017;
}



void TIM4_IRQHandler(void)
{
    // 只处理通道2中断（下降沿）
    if(TIM_GetITStatus(TIM4, TIM_IT_CC2) != RESET)
    {
        // 读取下降沿时的捕获值
        zhong_time = TIM_GetCapture2(TIM4);
        zhong_state = 1;
        
        TIM_ClearITPendingBit(TIM4, TIM_IT_CC2);
    }
}


void TIM1_CC_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM1, TIM_IT_CC2) != RESET)
    {
        // 读取下降沿时的捕获值
        zuo_time = TIM_GetCapture2(TIM1);
        zuo_state = 1;
        
        TIM_ClearITPendingBit(TIM1, TIM_IT_CC2);
    }
}


void TIM2_IRQHandler(void)
{
    // 只处理通道2中断（下降沿）
    if(TIM_GetITStatus(TIM2, TIM_IT_CC2) != RESET)
    {
        // 读取下降沿时的捕获值
        you_time = TIM_GetCapture2(TIM2);
        you_state = 1;
        
        TIM_ClearITPendingBit(TIM2, TIM_IT_CC2);
    }
}


