#include "systick.h"
#include "stm32f10x.h"
int i2;
void systick_init(void)
{
	SysTick->CTRL = 0; // setting to zero so that any setting from the previous loading is not used in here 
	SysTick->LOAD = 0x00FFFFFF; // means we want to start the timer by 16.7 million
	SysTick->VAL  = 0; // we write any value to val it automatically clears that register so that current value is taken
	SysTick->CTRL = 5; // writing 101 to the register 
}

void DelayMillis(void)
{
	SysTick->LOAD = 72000 - 1; //this is for the 1 millisecond math stm is working on 72Mhz of frequency so for exactly 1 millisecond we use 72000 and (-1) becuase timeer takes one extra cycle from shifting 1 to 0
	SysTick->VAL = 0; //clearing the value
	while(!(SysTick->CTRL & 0x00010000)); // this is keeping the timer active till we get the flag
}
void DelayMs(unsigned long t)
{
	for(;t>0;t--)
	{
		DelayMillis(); // we are calling DelayMillis for couting every second
	}
}
void systick_inr_start()
{
	__disable_irq();
	SysTick->CTRL = 0;
	SysTick->LOAD = 7200000;
	SysTick->VAL  = 0;
	SysTick->CTRL |= 7; //enabling the intertupt whenever the counter hits 0 then an interupt is generated to NVIC and then it will pause the current task and run systick_handler function
	__enable_irq();
}

void systick_int(unsigned short uart_1_mgr[],unsigned short uart_2_mgr[],unsigned short uart_3_mgr[])
{
	if(uart_1_mgr[0] != 0)
	{
		if(uart_1_mgr[6] == 0)
		{
			uart_1_mgr[0] = 0;
			uart_1_mgr[1] = 1;
			uart_1_mgr[5] = 0;
			systick_init();
		}
		else
		{
			uart_1_mgr[6]--;
		}
	}
	else if(uart_2_mgr[0] != 0)
	{
		if(uart_2_mgr[6] == 0)
		{
			uart_2_mgr[0] = 0;
			uart_2_mgr[1] = 1;
			uart_2_mgr[5] = 0;
			systick_init();
		}
		else
		{
			uart_2_mgr[6]--;
		}
	}
	else if(uart_3_mgr[0] != 0)
	{
		if(uart_3_mgr[6] == 0)
		{
			uart_3_mgr[0] = 0;
			uart_3_mgr[1] = 1;
			uart_3_mgr[5] = 0;
			systick_init();
		}
		else
		{
			uart_3_mgr[6]--;
		}
	}
}

