#ifndef __BEEP_H
#define __BEEP_H	 
#include "sys.h"


//蜂鸣器端口定义
#define BEEP PAout(8)	// BEEP,蜂鸣器接口		   


#define BEEP_ON		0
#define BEEP_OFF	1

void BEEP_Init(void);	//初始化
		 				    
#endif

