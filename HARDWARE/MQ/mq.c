#include "mq.h"
	
//得到ADC采样内部传感器的值
//取10次,然后平均
uint32_t mq_get_value_adc()
{
	uint32_t val = 0;
	uint8_t count;
	for(count=0;count<10;count++)
	{
		val= ADC_ConvertedValue[0]+val;//获取DMA通道值
		delay_ms(3);
	}
	
	return val/10;
}
//返回电压值
float mq_get_value_vrl(void)
{
	uint32_t val = 0;

	val=mq_get_value_adc();
	
	return (float) val/4096*3.3;
}


// MQ135传感器数据处理
float mq_get_value_mq135(void)
{	
	float vrl = mq_get_value_vrl();
	
	float ppm = pow((3.4880*10*vrl)/(5-vrl),(1.0/0.3203));
//	ppm = ppm/10; 
	return ppm;
}


uint32_t mq_get_value_adc_mq2()
{
	uint32_t val = 0;
	uint8_t count;
	for(count=0;count<10;count++)
	{
		val= ADC_ConvertedValue[1]+val;//获取DMA通道值
		delay_ms(3);
	}
	
	return val/10;
}
//返回电压值
float mq_get_value_vrl_mq2(void)
{
	uint32_t val = 0;

	val=mq_get_value_adc_mq2();
	
	return (float) val/4096*3.3;
}


// MQ135传感器数据处理
float mq_get_value_mq2(void)
{	
	float vrl = mq_get_value_vrl_mq2();
	
	float ppm = pow((3.4880*10*vrl)/(5-vrl),(1.0/0.3203));
  ppm =ppm /10;
	return ppm;
}


uint32_t mq_get_value_adc_mq1()
{
	uint32_t val = 0;
	uint8_t count;
	for(count=0;count<10;count++)
	{
		val= ADC_ConvertedValue[2]+val;//获取DMA通道值
		delay_ms(3);
	}
	
	return val/10;
}
//返回电压值
float mq_get_value_vrl_mq1(void)
{
	uint32_t val = 0;

	val=mq_get_value_adc_mq1();
	
	return (float) val/4096*3.3;
}


// MQ135传感器数据处理
float mq_get_value_mq1(void)
{	
	float vrl = mq_get_value_vrl_mq1();
	
	//float ppm = pow((3.4880*10*vrl)/(5-vrl),(1.0/0.3203));
	float ppm=(-5.7541*vrl+16.654)*10+42;
 // ppm = ppm/10; 
	return ppm;
}

