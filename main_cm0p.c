/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/
#include "project.h"
#include <stdio.h>

#define VOLT_THRESH 2500
#define LED_ON 1
#define LED_OFF 0

int main(void)
{
    __enable_irq(); /* Enable global interrupts. */
    Cy_SysEnableCM4(CY_CORTEX_M4_APPL_ADDR);

    /* Start peripherals */
    UART_Start();
    ADC_Start();

    for(;;)
    {
        Cy_SAR_StartConvert(SAR, CY_SAR_START_CONVERT_SINGLE_SHOT);
        Cy_SAR_IsEndConversion(SAR, CY_SAR_WAIT_FOR_RESULT);

        int16_t value = Cy_SAR_GetResult16(SAR, 0);
        float volts = Cy_SAR_CountsTo_Volts(SAR, 0, value);
        int mv = (int)(volts * 1000);

        if (mv >= VOLT_THRESH) {
            Cy_GPIO_Write(Red_LED_PORT, Red_LED_NUM, LED_ON);
        }
        else {
            Cy_GPIO_Write(Red_LED_PORT, Red_LED_NUM, LED_OFF);
        }
        char buf[16];
        sprintf(buf, "%d mV\r\n", mv);  // %d handles negatives correctly
        UART_PutString("Voltage: ");
        UART_PutString(buf);

        CyDelay(50);
    }
}

/* [] END OF FILE */