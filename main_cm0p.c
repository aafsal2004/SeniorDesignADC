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

int main(void)
{
    __enable_irq(); /* Enable global interrupts. */
    Cy_SysEnableCM4(CY_CORTEX_M4_APPL_ADDR);

    /* Start peripherals */
    UART_Start();
    ADC_Start();

    for(;;)
    {
        /* Start ADC conversion */
        Cy_SAR_StartConvert(SAR, CY_SAR_START_CONVERT_SINGLE_SHOT);

        /* Wait for conversion to complete */
        while(!Cy_SAR_IsEndConversion(SAR, CY_SAR_RETURN_STATUS));

        /* Read and convert value */
        int16_t value = Cy_SAR_GetResult16(SAR, 0);
        float volts = Cy_SAR_CountsTo_Volts(SAR, 0, value);

        /* Convert to millivolts (integer to avoid float printing issues) */
        int mv = (int)(volts * 1000);

        char buf[16];
        sprintf(buf, "%lu", (unsigned long)mv);
        UART_PutString("Voltage: ");
        UART_PutString(buf);
        UART_PutString(" mV\r\n");

        CyDelay(1000);
    }
}

/* [] END OF FILE */