#ifndef __ultra_H
#define __ultra_H
void ultra_Init(void);
void ultra_you_Init(void);
//uint32_t ultra_gettime(void);
//uint32_t ultra_Measure(void);
void ultra_send(void);
float distance(uint32_t time);

extern uint32_t zhong_time;
extern uint32_t zhong_state;


extern uint32_t zuo_time;
extern uint32_t zuo_state;


extern uint32_t you_time;
extern uint32_t you_state;
#endif

