#include "main.h"
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "ds18b20.h"
#include "key.h"
 extern int lux;

	u8 temp_x;		    //温度  	
	int mq;		        //TDS值
	int mq1;		        //PH值
	int mq2;		        //浑浊
	int temp;		      //温度
	int get_lux;
	int sswitch;
	
	uint8_t led;	      //LED
	uint16_t flag_temp;  //温度标志位
	uint16_t flag_mq;    //MQ传感器标志位
	uint16_t flag;    //MQ传感器阈值
  u8 LL=62;
  
void ESP8266_Set(u8 *puf) 	// 数组指针*puf指向字符串数组                
{    
	while(*puf!='\0')    		//遇到空格跳出循环  
	{   
		USART1_Send_Byte(*puf);  		//向WIFI模块发送控制指令。   
		delay_us(5);   
		puf++;    
	}  
	delay_us(5);  
	USART1_Send_Byte('\r'); 			//回车  
	delay_us(5);  
	USART1_Send_Byte('\n');   		//换行  
} 
void ESP8266_init()
{
   
	ESP8266_Set("AT+CWMODE=2"); 	//设置路由器模式1 station,模式2 AP,模式3 station+AP混合模式 设置前wifi的波特率设置成9600
	delay_ms(500);
//	ESP8266_Set("AT+RST"); 				//重新启动wifi模块            
  delay_ms(500);
	ESP8266_Set("AT+CWSAP=\"wifi\",\"12345678\",11,4"); //AT+CWSAP="wifi","12345678",11,4  设置模块SSID:WIFI, PWD:密码 及安全类型加密模式（WPA2-PSK） 
	delay_ms(500);
	ESP8266_Set("AT+CIPMUX=1");		//开启多连接模式，允许客户端接入 
	delay_ms(500);
	ESP8266_Set("AT+CIPSERVER=1,5000"); //启动TCP/IP 实现基于网络//控制 
	delay_ms(500);
	ESP8266_Set("AT+CIPSTO=0"); 			//永远不超时
	delay_ms(500);
   

}
char str[20] = "";
char str1[20] = "";
char str2[20] = "";
char str3[20] = "";
char str4[20] = "";
char str5[20] = "";
char string[10] = "";
char string1[10] = "";
char string2[10] = "";
char string3[10] = "";
u8 caiji=0,key_mode=0;
u8 set_w_numA_H=38,set_w_numA_L=10,set_s_numA_H=101,set_s_numA_L=40;
u16 m135_value,m2_value_H=1000,m135_value_L=0,m3_value_H=3000;  //设置报警参数值
int guang_H=1000;
//按键扫
void scant()  //按键检测
 {
  		if(!key1){  //设置按键按下

					while(!key1);		
					if(key_mode<6){
							key_mode++; //key_mode变量用来控制设置温度  PH值等报警值
						  caiji=1;
					}
					else{ 					       
							key_mode=0;
							caiji=0;
						}    
				
			   
					switch(key_mode){
							case 0: Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"  ");  //退出设置界面
						          break;
							       
					 /////////////==========A通道========////////////////////////////////
							case 1: //Lcd_ShowSring(1,14,"");
								       Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"1H");//设置温度上限
						          caiji=1;LED1=1;break;
							case 2: //Lcd_ShowSring(1,14,"1L");
								      Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"1L");//设置温度上下限
						          break;
							case 3: //Lcd_ShowSring(1,14,"2H");
								      Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"2H");//设置PH值上限
						           break;
							case 4: //Lcd_ShowSring(1,14,"2L");
								      Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"2L");//设置PH值下限
						          break;	
						  case 5: //Lcd_ShowSring(1,14,"3H");
								      Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"3H");//设置浑浊上限
						           break;
							case 6: //Lcd_ShowSring(1,14,"3L");
								      Gui_DrawFont_GBK16(112,4,RED,BLACK,(u8 *)"4H");//设置TDS上限
						           break;	
	
							default :break;
					}
			}
			
		
//模式a，通道A进行设置加减	  //温度上限
		if(key_mode==1){
				 if(!key2){  //按键加按键按下
				  delay_ms(10);//消斗10毫秒
					if(!key2){
					///		while(!key2);
							if(set_w_numA_H<99) {

								set_w_numA_H++; //
							}
							else {
								set_w_numA_H=0;
							}							
						delay_ms(90);	  
					}
					
				}
				 if(!key3){ // 按键减按键按下
				delay_ms(10);//消斗10毫秒
					if(!key3){
					//		while(!key3);
							if(set_w_numA_H>0) {

									set_w_numA_H--;
							}
							else {
								   set_w_numA_H=99;
							}
						delay_ms(90);	
					}
					
				}
			sprintf(str, "温度：%d %c ",set_w_numA_H, 'C');
			Gui_DrawFont_GBK16(4,24,GREEN,BLACK,(u8 *)str);//显示当前温度
      Gui_DrawFont_GBK16(112,24,GREEN,BLACK,(u8 *)"  ");//清空 
      Gui_DrawFont_GBK16(112,44,GREEN,BLACK,(u8 *)"  ");//清空 					
		}
				
	//模式B，通道B进行设置加减	  //温度下限	
		if(key_mode==2){
				 if(!key2){ // 按键加按键按下
				  delay_ms(10);//消斗10毫秒
					if(!key2){  
					///		while(!key2);
							if(set_w_numA_L<99) {

								set_w_numA_L++;
							}
							else {
								set_w_numA_L=0;
							}							
						delay_ms(90);	  
					}
					
				}
				 if(!key3){ // 按键减按键按下
				delay_ms(10);//消斗10毫秒
					if(!key3){
					//		while(!key3);
							if(set_w_numA_L>0) {

									set_w_numA_L--;
							}
							else {
								   set_w_numA_L=99;
							}
						delay_ms(90);	
					}
					
				}
              
				sprintf(str, "温度：%d %c ",set_w_numA_L, 'C');
        Gui_DrawFont_GBK16(4,24,GREEN,BLACK,(u8 *)str);//显示当前温度					
		}
////////////////////////////////////////////////////////////		
		
	//模式c，通道c进行设置加减	  //PH值上限
  	if(key_mode==3){						  ////PH值上限
				 if(!key2){   //按键加
         delay_ms(10);//消斗10毫秒
					if(!key2){
					///		while(!key2);
							if(set_s_numA_H<140) {

								set_s_numA_H++;
							}
							else {
								set_s_numA_H=0;
							}							
					delay_ms(90);	
					}
					
				}
				 if(!key3){   //按键减
				  delay_ms(10);//消斗10毫秒
					if(!key3){
					//		while(!key3);
							if(set_s_numA_H>0) {

									set_s_numA_H--;
							}
							else {
								   set_s_numA_H=140;
							}
						 delay_ms(90);	  
					}
					
				}
		sprintf(str2, "PH值：%d %c ",set_s_numA_H, ' ');
		str2[6]=set_s_numA_H%10000%1000/100+0X30;
		str2[7]=set_s_numA_H%10000%1000%100/10+0X30;
		str2[8]='.';
		str2[9]=set_s_numA_H%10+0X30;
		str2[10]=' ';
		str2[11]=' ';
		str2[12]=' ';
		Gui_DrawFont_GBK16(4,44,GREEN,BLACK,(u8 *)str2);//显示当前PH值
				   
		}
		
		//模式d，通道d进行设置加减	  //PH值下限
		  if(key_mode==4){						  ////湿度
				 if(!key2){//按键加
         delay_ms(10);//消斗10毫秒
					if(!key2){
							if(set_s_numA_L<140) {

								set_s_numA_L++;
							}
							else {
								set_s_numA_L=0;
							}							
					delay_ms(90);	
					}
					
				}
				 if(!key3){   //按键减
				  delay_ms(10);//消斗10毫秒
					if(!key3){
					//		while(!key3);
							if(set_s_numA_L>0) {

									set_s_numA_L--;
							}
							else {
								   set_s_numA_L=140;
							}
						 delay_ms(90);	  
					}
					
				}
		sprintf(str2, "PH值：%d %c ",set_s_numA_L, ' ');
		str2[6]=set_s_numA_L%10000%1000/100+0X30;
		str2[7]=set_s_numA_L%10000%1000%100/10+0X30;
		str2[8]='.';
		str2[9]=set_s_numA_L%10+0X30;
		str2[10]=' ';
		str2[11]=' ';
		str2[12]=' ';
		Gui_DrawFont_GBK16(4,44,GREEN,BLACK,(u8 *)str2);//显示当前PH值
				   
		}
			
		
		
		//模式g，通道g进行设置加减	  //浑浊上限
		 if(key_mode==5){						  ////上限
			 
				 if(!key2){   //按键加
         delay_ms(10);//消斗10毫秒
					if(!key2){
					///		while(!key2);
							if(m3_value_H<65000) {

								m3_value_H=m3_value_H+100;
							}
							else {
								m3_value_H=0;
							}							
					delay_ms(90);	
					}
					
				}
				 if(!key3){   //按键减
				  delay_ms(10);
					if(!key3){
					//		while(!key3);
							if(m3_value_H>0) {

									m3_value_H=m3_value_H-100;
							}
							else {
								   m3_value_H=65000;
							}
						 delay_ms(90);	  
					}
					
				}
		sprintf(str4, "浑浊：%d %s ",m3_value_H,"ntu");
		str4[6]=m3_value_H/10000+0X30;//万位
		str4[7]=m3_value_H%10000/1000+0X30;//千位
		str4[8]=m3_value_H%10000%1000/100+0X30;//百位
		str4[9]=m3_value_H%10000%1000%100/10+0X30;//十位
		str4[10]=m3_value_H%10+0X30;//个位
		str4[11]=' ';
		str4[12]='n';//万位
		str4[13]='t';
		str4[14]='u';
		Gui_DrawFont_GBK16(4,64,GREEN,BLACK,(u8 *)str4);//显示当前浑浊
				   
		}
					
		//模式f，通道f进行设置加减	  //TDS上限
		 if(key_mode==6){						  ////TDS上限
			 
				 if(!key2){   //按键加
         delay_ms(10);//消斗10毫秒
					if(!key2){
					///		while(!key2);
							if(m2_value_H<65000) {

								m2_value_H=m2_value_H+100;
							}
							else {
								m2_value_H=0;
							}							
					delay_ms(90);	
					}
					
				}
				 if(!key3){ //按键减
				  delay_ms(10);//消斗10毫秒
					if(!key3){
					//		while(!key3);
							if(m2_value_H>0) {
									m2_value_H=m2_value_H-100;
							}
							else {
								   m2_value_H=65000;
							}
						  delay_ms(90);	 
					}
					
				}
		sprintf(str3, "TDS ：%d %s ",m2_value_H,"ppm");
		str3[6]=m2_value_H/10000+0X30;//万位
		str3[7]=m2_value_H%10000/1000+0X30;//千位
		str3[8]=m2_value_H%10000%1000/100+0X30;//百位
		str3[9]=m2_value_H%10000%1000%100/10+0X30;//十位
		str3[10]=m2_value_H%10+0X30;//个位
		str3[11]=' ';
		str3[12]='p';//单位
		str3[13]='p';
		str3[14]='m';
		Gui_DrawFont_GBK16(4,84,GREEN,BLACK,(u8 *)str3);//显示当前TDS
				   
		}
		 
		

			
		
		
}
unsigned char Tx_Buf[25];
u8 num11=0,num22=0;

int main(void)
{	
	
	delay_init();	    	                                        //延时函数初始化	
	KEY_Init();                                                 //按键初始化
	LCD_Init();	   			                                        //液晶屏初始化
	LCD_Clear(GRAY0);                                           //液晶屏清屏
	Gui_DrawFont_GBK16(24,24,BLUE,GRAY0,(u8 *)"正在初始化");  //绘制  x，y，字体颜色，字的背景颜色，什么字
	//Gui_DrawFont_GBK16(24,24,BLUE,GRAY0,(u8 *)"正在初始化系");  //绘制  x，y，字体颜色，字的背景颜色，什么字
	BEEP_Init();		                                            //蜂鸣器初始化
	Init_LEDpin();//LED初始化
  LED1=1;//声光报警	
	uart_init(9600);//串口初始化
	delay_ms(500);
	ESP8266_init();	
	LED1 = 1;                                             //打开LED0输出  
  ADCx_Init();                                              	//ADC初始化   用于MQ2使用
	 DS18B20_Init();  //温度传感器
	//Gui_DrawFont_GBK16(4,30,BLUE,GRAY0,(u8*)"系统初始化完成");    //绘制初始化全部完成
	delay_ms(2000);//延时
  LCD_Clear(BLACK);       //清屏 黑色
	Gui_DrawFont_GBK16(35,4,BLUE,BLACK,(u8 *)"系统监控");
	temp=DS18B20_Get_Temp()/10;
	while(1)
	{  	
    scant();//按键扫描
		if(caiji==0){  
	  Conversion();/// 数据采集
	  mq=mq_get_value_mq135();         //获取当前mq
		mq1=mq_get_value_mq1();
		//scant();//按键扫描
		mq2=35000-mq_get_value_mq2();         //获取当前mq
		if(mq>65000){mq=65000;}	
		if(mq1>65000){mq1=65000;}
    mq2=mq2-40;		
		if(mq2>65000){mq2=65000;}	
		if(mq2<0){mq2=0;}	
  
	  temp=DS18B20_Get_Temp()/10;  //温度模块
		sprintf(str, "温度：%d %c ",temp, 'C');             
		if(temp>set_w_numA_H)  //温度大于上限值  开启报警
		{
		 Gui_DrawFont_GBK16(4,24,RED,BLACK,(u8 *)str);
		 Gui_DrawFont_GBK16(112,24,RED,BLACK,(u8 *)" H");
		}	
		else if(temp<set_w_numA_L) //温度小于限值  开启报警
		{
		 Gui_DrawFont_GBK16(4,24,RED,BLACK,(u8 *)str);
		 Gui_DrawFont_GBK16(112,24,RED,BLACK,(u8 *)" L");
		}	
		else{
			Gui_DrawFont_GBK16(4,24,GREEN,BLACK,(u8 *)str);//温度小于上下限值停止
			Gui_DrawFont_GBK16(112,24,RED,BLACK,(u8 *)"  ");	
		}
		
		
		sprintf(str2, "PH值：%d %s ",mq1, " ");
		str2[6]=mq1%10000%1000/100+0X30;
		str2[7]=mq1%10000%1000%100/10+0X30;
		str2[8]='.';
		str2[9]=mq1%10+0X30;
		str2[10]=' ';
		str2[11]=' ';
		str2[12]=' ';
    
		

  		if(mq1>set_s_numA_H)  //PH值大于上限值  开报警
		{
		 Gui_DrawFont_GBK16(4,44,RED,BLACK,(u8 *)str2);
			Gui_DrawFont_GBK16(112,44,RED,BLACK,(u8 *)" H");
		}	
		else if(mq1<set_s_numA_L) //PH值小于限值  开报警
		{
		 Gui_DrawFont_GBK16(4,44,RED,BLACK,(u8 *)str2);
			Gui_DrawFont_GBK16(112,44,RED,BLACK,(u8 *)" L");
		}	
		else{
			Gui_DrawFont_GBK16(4,44,GREEN,BLACK,(u8 *)str2);//PH值小于上下限值停止
			Gui_DrawFont_GBK16(112,44,RED,BLACK,(u8 *)"  ");
		}

    sprintf(str4, "浑浊：%d %s ",mq2,"ntu"); //用来液晶显示  液晶显示浑浊
		str4[6]=mq2/10000+0X30;
		str4[7]=mq2%10000/1000+0X30;
		str4[8]=mq2%10000%1000/100+0X30;
		str4[9]=mq2%10000%1000%100/10+0X30;
		str4[10]=mq2%10+0X30;
		str4[11]=' ';
		str4[12]='n';
		str4[13]='t';
		str4[14]='u';
		if(mq2>m3_value_H)Gui_DrawFont_GBK16(4,64,RED,BLACK,(u8 *)str4);
		else Gui_DrawFont_GBK16(4,64,GREEN,BLACK,(u8 *)str4);//浑浊用来传输给手机APP  

		sprintf(str3, "TDS ：%d %s ",mq,"ppm");  
		str3[6]=mq/10000+0X30;
		str3[7]=mq%10000/1000+0X30;
		str3[8]=mq%10000%1000/100+0X30;
		str3[9]=mq%10000%1000%100/10+0X30;
		str3[10]=mq%10+0X30;
		str3[11]=' ';
		str3[12]='p';
		str3[13]='p';
		str3[14]='m';
		
	
		if(mq>m2_value_H)Gui_DrawFont_GBK16(4,84,RED,BLACK,(u8 *)str3);
		else Gui_DrawFont_GBK16(4,84,GREEN,BLACK,(u8 *)str3);//显示当前TDS
	  

    
		
		ESP8266_Set("AT+CIPSEND=0,61"); 	
	  delay_ms(20);	
	  ESP8266_Set((u8 *)str);		 	 //发送数值 数组	
		delay_ms(20);	
		ESP8266_Set((u8 *)str2);		 	 //发送数值 数组	
		delay_ms(20);	
		ESP8266_Set((u8 *)str4);		 	 //发送数值 数组	
		delay_ms(20);	
		ESP8266_Set((u8 *)str3);		 	 //发送数值 数组	
		/////////////////////////////////////////////////////////////////
		
		
		/////////////////////////////////////////////////////////////////
		delay_ms(30);//延时
		if((temp>set_w_numA_H||temp<set_w_numA_L)||(mq1>set_s_numA_H||mq1<set_s_numA_L)||
				(mq>m2_value_H)||(mq2>m3_value_H))//超出数值
			{
				LED1=~LED1;//声光报警
				 FS=0;
        	BL1=0;				
			}				
			else{LED1=1;  if(BL1==0)FS=1;	}//解除报警		 			
	 }
		
 }	 

}


