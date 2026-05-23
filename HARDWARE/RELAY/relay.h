#ifndef __RELAY_H
#define __RELAY_H
#include "sys.h"



//继电器端口定义
#define RELAY     PBout(1)	// RELAY,蜂鸣器接口		   

#define RELAY_ON	0
#define RELAY_OFF	1

void RELAY_Init(void);	//初始化
		 				    
#endif

