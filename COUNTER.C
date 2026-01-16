#include <lpc21xx.h>
#include"delay.h"
#define seg_d 0xFF                    
#define seg_1 (1<<8)                  
#define seg_2 (1<<9)                  
#define seg_3 (1<<10)                 
#define seg_4 (1<<11)                 

typedef unsigned char U8;
void min_counter(U8 minute , U8 seconds);
// Common-anode 7-segment look-up table (0 = ON)
U8 seg_lut[] = {
   0xC0, // 0
   0xF9, // 1
   0xA4, // 2
   0xB0, // 3
   0x99, // 4
   0x92, // 5
   0x82, // 6
   0xF8, // 7
   0x80, // 8
   0x90  // 9
};
int main()
{
	U8 minute=0,seconds=0;
	IODIR0=seg_d|seg_1|seg_2|seg_3|seg_4;
	while(1)
	{
		min_counter(minute,seconds);
		seconds++;
		if(seconds==60)
		{
			seconds=0;
			minute++;
		}
		if(minute==59)
			minute=0;
	}
}
void min_counter(U8 minute , U8 seconds)
{
	int i,dp=0x80;
	for(i=0;i<20;i++)
	{
		IOCLR0=seg_d;
		IOSET0=seg_lut[(minute/10)];
		IOSET0=seg_1;
		delay_millisecond(5);
		IOCLR0=seg_1;
		
		IOCLR0=seg_d;
		IOSET0=seg_lut[(minute%10)]^dp;
		IOSET0=seg_2;
		delay_millisecond(5);
		IOCLR0=seg_2;
		
		IOCLR0=seg_d;
		IOSET0=seg_lut[(seconds/10)];
		IOSET0=seg_3;
		delay_millisecond(5);
		IOCLR0=seg_3;
		
		IOCLR0=seg_d;
		IOSET0=seg_lut[(seconds%10)];
		IOSET0=seg_4;
		delay_millisecond(5);
		IOCLR0=seg_4;
	}
}