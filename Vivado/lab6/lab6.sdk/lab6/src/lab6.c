#include "xparameters.h"
#include "xgpio.h"
#include "led_ip.h"
#include <stdio.h>
// Include scutimer header file
#include "xscutimer.h"

//====================================================
XScuTimer Timer;		/* Cortex A9 SCU Private Timer Instance */

#define ONE_TENTH 32500000 // half of the CPU clock speed/10

struct foo1 {
    char c1;
    short s1;
    int i1;
    int* pi1;
    char c2;
    double d1;
    short s2;
    int i2;
    short s3;
    int i3;
};

struct foo2 {
    double d1;
    int i1;
    int i2;
    int i3;
    int* pi1;
    short s1;
    short s2;
    short s3;
    char c1;
    char c2;
};

struct foo3 {
    int i1;
    short s1;
    int* pi1;
    int i2;
    int i3;
    short s2;
    short s3;
    char c1;
    char c2;
    double d1;
};

// Global variable of type struct foo1
struct foo1 mem = {
    .c1 = 1,
    .s1 = 2,
    .i1 = 3,
    .pi1 = (int*)4,  // Pointer initialized to memory address 1 (for testing, usually NULL or a valid address)
    .c2 = 5,
    .d1 = 6.0,  // Double values must use 1.0
    .s2 = 7,
    .i2 = 8,
    .s3 = 9,
    .i3 = 10
};


int main (void) 
{
    xil_printf("Address of mem: %p\r\n", (void*)&mem);
    xil_printf("Address of mem.c1: %p\r\n", (void*)&mem.c1);
    xil_printf("Address of mem.s1: %p\r\n", (void*)&mem.s1);
    xil_printf("Address of mem.i1: %p\r\n", (void*)&mem.i1);
    xil_printf("Address of mem.pi1: %p\r\n", (void*)&mem.pi1);
    xil_printf("Address of mem.c2: %p\r\n", (void*)&mem.c2);
    xil_printf("Address of mem.d1: %p\r\n", (void*)&mem.d1);
    xil_printf("Address of mem.s2: %p\r\n", (void*)&mem.s2);
    xil_printf("Address of mem.i2: %p\r\n", (void*)&mem.i2);
    xil_printf("Address of mem.s3: %p\r\n", (void*)&mem.s3);
    xil_printf("Address of mem.i3: %p\r\n", (void*)&mem.i3);

	xil_printf("Address of foo1 mem: %lu\r\n", &mem);
    xil_printf("Size of int: %lu bytes\r\n", sizeof(int));
    xil_printf("Size of char: %lu bytes\r\n", sizeof(char));
    xil_printf("Size of short: %lu bytes\r\n", sizeof(short));
    xil_printf("Size of double: %lu bytes\r\n", sizeof(double));
    xil_printf("Size of int*: %lu bytes\r\n", sizeof(int*));

    xil_printf("\nSize of struct foo1: %lu bytes\r\n", sizeof(struct foo1));
    xil_printf("Size of struct foo2: %lu bytes\r\n", sizeof(struct foo2));
    xil_printf("Size of struct foo3: %lu bytes\r\n", sizeof(struct foo3));

    int test = 0x12345678;

    xil_printf("Address of int test: %p\r\n", (void*)&test);




   XGpio dip, push;
   int psb_check, dip_check, dip_check_prev, count, Status;

   // PS Timer related definitions
   XScuTimer_Config *ConfigPtr;
   XScuTimer *TimerInstancePtr = &Timer;

   xil_printf("-- Start of the Program --\r\n");
 
   XGpio_Initialize(&dip, XPAR_SWITCHES_DEVICE_ID);
   XGpio_SetDataDirection(&dip, 1, 0xffffffff);
	
   XGpio_Initialize(&push, XPAR_BUTTONS_DEVICE_ID);
   XGpio_SetDataDirection(&push, 1, 0xffffffff);

   count = 0;
	
   // Initialize the timer
   ConfigPtr = XScuTimer_LookupConfig(XPAR_PS7_SCUTIMER_0_DEVICE_ID); // lookup timer configuration
   Status = XScuTimer_CfgInitialize(TimerInstancePtr, ConfigPtr, ConfigPtr->BaseAddr); // initialize timer
   if (Status != XST_SUCCESS) {
	   xil_printf("Timer init() failed\r\n");
	   return XST_FAILURE;
   }

   // Read dip switch values
   dip_check_prev = XGpio_DiscreteRead(&dip, 1);

   // Load timer with delay in multiple of ONE_TENTH
   XScuTimer_LoadTimer(TimerInstancePtr, (u32)(ONE_TENTH * dip_check_prev));

   // Set AutoLoad mode
   XScuTimer_EnableAutoReload(TimerInstancePtr);

   // Start the timer
   XScuTimer_Start(TimerInstancePtr);

   while (1)
   {
	  // Read push buttons and break the loop if Center button pressed
	  psb_check = XGpio_DiscreteRead(&push, 1);
	  if(psb_check > 0)
	  {
		  xil_printf("Push button pressed: Exiting\r\n");
		  XScuTimer_Stop(TimerInstancePtr);
		  break;
	  }
	  dip_check = XGpio_DiscreteRead(&dip, 1);
	  if (dip_check != dip_check_prev) {
		  xil_printf("DIP Switch Status %x, %x\r\n", dip_check_prev, dip_check);
		  dip_check_prev = dip_check;
	  	  // load timer with the new switch settings
		  XScuTimer_LoadTimer(TimerInstancePtr, ONE_TENTH*dip_check);
		  count = 0;
	  }
	  if(XScuTimer_IsExpired(TimerInstancePtr)) {
			  // clear status bit
		  	  XScuTimer_ClearInterruptStatus(TimerInstancePtr);

		  	  // output the count to LED and increment the count
		  	  LED_IP_mWriteReg(XPAR_LED_IP_S_AXI_BASEADDR, 0, count);
		  	  count++;
	  }
   }
   return 0;
}
