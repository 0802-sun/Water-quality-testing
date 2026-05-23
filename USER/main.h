#ifndef __MAIN_H
#define __MAIN_H

#include "led.h"
#include "beep.h"
#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "adc.h"
#include "mq.h"
#include "lcd.h"
#include "gui.h"
#include "relay.h"
#include "bh1750.h"
//#include "ds18b20.h"




void hardware_init(void);	
void net_init(void);
void data_get(void);
void data_display(void);
void data_user_handle(void);
void control(void);


#endif



















