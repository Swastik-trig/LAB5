#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED   (1U << 1)
#define GREEN_LED (1U << 3)
#define BLUE_LED  (1U << 2)
#define SW2       (1U << 0)
#define SW1       (1U << 4)

int main(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;                   // Enable Port F clock
    while ((SYSCTL_PRGPIO_R & 0x20) == 0);       // Wait until ready

    GPIO_PORTF_LOCK_R = 0x4C4F434B;              // Unlock PF0
    GPIO_PORTF_CR_R |= (RED_LED | BLUE_LED |GREEN_LED| SW1 | SW2);

    GPIO_PORTF_DIR_R |= (RED_LED |GREEN_LED| BLUE_LED);    // PF1, PF2 = outputs
    GPIO_PORTF_DIR_R &= ~(SW1 | SW2);            // PF0, PF4 = inputs
    GPIO_PORTF_DEN_R |= (RED_LED | GREEN_LED|BLUE_LED | SW1 | SW2);
    GPIO_PORTF_PUR_R |= (SW1 | SW2);             // Enable pull-ups

    // SysTick setup for 2s
    NVIC_ST_RELOAD_R  = 16000000 - 1;             // 0.5 sec @ 16MHz
    NVIC_ST_CURRENT_R = 0;                       // Clear current
    NVIC_ST_CTRL_R    = (1U << 2) | (1U << 0);   // Enable, use core clock

    while (1) {

        if ((GPIO_PORTF_DATA_R & SW1) == 0) {
            GPIO_PORTF_DATA_R |= GREEN_LED;        // SW1  turn ON red
        } else {
            GPIO_PORTF_DATA_R &= ~GREEN_LED;       // release  off
        }

        if ((GPIO_PORTF_DATA_R & SW2) == 0) {
            GPIO_PORTF_DATA_R |= BLUE_LED;       // SW2  turn ON blue
        } else {
            GPIO_PORTF_DATA_R &= ~BLUE_LED;      // release off
        }


        if (NVIC_ST_CTRL_R & (1U << 16)) {
            GPIO_PORTF_DATA_R ^= RED_LED;
            NVIC_ST_CURRENT_R = 0;
        }
    }
}
