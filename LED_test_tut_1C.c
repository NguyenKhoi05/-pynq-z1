#include "xparameters.h"
#include "xgpio.h"
#include "xstatus.h"
#include "xil_printf.h"

/* Definitions */
#define GPIO_DEVICE_ID  XPAR_AXI_GPIO_0_DEVICE_ID
#define LED             0x9
#define LED_DELAY       10000000
#define LED_CHANNEL     1
#define printf          xil_printf

XGpio Gpio;

int LEDOutputExample(void)
{
    volatile int Delay;
    int Status;
    int led = LED;

    Status = XGpio_Initialize(&Gpio, GPIO_DEVICE_ID);
    if (Status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    XGpio_SetDataDirection(&Gpio, LED_CHANNEL, 0x0);

    while (1) {

        XGpio_DiscreteWrite(&Gpio, LED_CHANNEL, led & 0xF);
        led = (~led) & 0xF;
        for (Delay = 0; Delay < LED_DELAY; Delay++);
    }

    return XST_SUCCESS;
}

int main(void)
{
    int Status;

    printf("PYNQ-Z1 Tutorial 1 LED test started\r\n");

    Status = LEDOutputExample();

    if (Status != XST_SUCCESS) {
        printf("GPIO output to the LEDs failed!\r\n");
    }

    return 0;
}
