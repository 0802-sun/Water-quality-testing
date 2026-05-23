#include "relay.h"


//电机的配置 推挽输出 速率50MHz PB1 输出高电平时，三极管导通 继电器工作，风扇转动
void RELAY_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);	 //使能GPIOB端口时钟
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1;				         //RELAY-->PB1 端口配置
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP; 		     //推挽输出
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	       //速度为50MHz
	GPIO_Init(GPIOB,&GPIO_InitStructure);	 
	
	RELAY=RELAY_OFF;//关闭输出
}
