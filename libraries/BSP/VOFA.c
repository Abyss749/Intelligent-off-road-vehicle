#include "VOFA.h"

typedef union     
{
	float fdata;
	unsigned long ldata;
}FloatLongType;
u8 c_data[4];
void float_turn_u8(float f,u8* c){
	u8 x;
	FloatLongType data;
	data.fdata=f;
	
	for(x=0;x<4;x++){
		c[x]=(u8)(data.ldata>>(x*8));
	}

}


void VofaSendData(float data1,float data2,float data3,float data4,float data5 ,uart_index_enum uartn)
{
	float_turn_u8(data1,c_data);
	uart_putchar(uartn,c_data[0]);
	uart_putchar(uartn,c_data[1]);
	uart_putchar(uartn,c_data[2]);
	uart_putchar(uartn,c_data[3]);
	
	float_turn_u8(data2,c_data);
	uart_putchar(uartn,c_data[0]);
	uart_putchar(uartn,c_data[1]);
	uart_putchar(uartn,c_data[2]);
	uart_putchar(uartn,c_data[3]);
	
	float_turn_u8(data3,c_data);
	uart_putchar(uartn,c_data[0]);
	uart_putchar(uartn,c_data[1]);
	uart_putchar(uartn,c_data[2]);
	uart_putchar(uartn,c_data[3]);
	
	float_turn_u8(data4,c_data);
	uart_putchar(uartn,c_data[0]);
	uart_putchar(uartn,c_data[1]);
	uart_putchar(uartn,c_data[2]);
	uart_putchar(uartn,c_data[3]);
	
	float_turn_u8(data5,c_data);
	uart_putchar(uartn,c_data[0]);
	uart_putchar(uartn,c_data[1]);
	uart_putchar(uartn,c_data[2]);
	uart_putchar(uartn,c_data[3]);
	
	uart_putchar(uartn,0x00);
	uart_putchar(uartn,0x00);
	uart_putchar(uartn,0x80);
	uart_putchar(uartn,0x7f);
}

void SI24R1process(float * dataorg,u8* datapack)
{
	
	uint8_t x,y;
	FloatLongType data;
	
	for (y=0;y<7;y++)
	{
		data.fdata=dataorg[y];
	  for(x=0;x<4;x++)
		{
			datapack[y*4+x]=(uint8_t)(data.ldata>>(x*8));
		}
	}
	datapack[28] = 0x00;
	datapack[29] = 0x00;	
	datapack[30] = 0x80;
	datapack[31] = 0x7f;
}


