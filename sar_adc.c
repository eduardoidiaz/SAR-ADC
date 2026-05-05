/**
 * Eduardo Diaz
 * 
 * Demonstration of a 4-bit SAR ADC.
 *
 * HARDWARE CONNECTIONS
 * - GPIO 0 ---> LSB input in R2R DAC
 * - GPIO 1 ---> BIT 1 input in R2R DAC
 * - GPIO 2 ---> BIT 2 input in R2R DAC
 * - GPIO 3 ---> MSB input in R2R DAC
 * - GPIO 28 --> Input from Op-amp comparator (LMC6482)
 * - RP2040 GND ---> 4-bit DAC GND and Comparator GND
 *
 *
 */

 // Include standard libraries
 #include <stdio.h>
// Include PICO libraries
#include "pico/stdio.h"
#include "pico/stdlib.h"
// Include hardware libraries
#include "hardware/gpio.h"

#define BIT_0 0
#define BIT_1 1
#define BIT_2 2
#define BIT_3 3
#define V_COMP 28

#define BITS 4

#define CLOCK_PERIOD_US 100

volatile int result = 0;

int main() {

    // Initialize stdio
    stdio_init_all();

    ////////////////////////////////////////////////////////////////////////
    ///////////////////////// GPIO CONFIGURATION ///////////////////////////
    ////////////////////////////////////////////////////////////////////////
    gpio_init(BIT_0);
    gpio_set_dir(BIT_0, GPIO_OUT);
    gpio_init(BIT_1);
    gpio_set_dir(BIT_1, GPIO_OUT);
    gpio_init(BIT_2);
    gpio_set_dir(BIT_2, GPIO_OUT);
    gpio_init(BIT_3);
    gpio_set_dir(BIT_3, GPIO_OUT);

    gpio_init(V_COMP);
    gpio_set_dir(V_COMP, GPIO_IN);


    while (1) {
        // Cycle 1: Reset PINs
        gpio_put(BIT_0, 0);
        gpio_put(BIT_1, 0);
        gpio_put(BIT_2, 0);
        gpio_put(BIT_3, 0);
        result = 0;
        sleep_us(CLOCK_PERIOD_US);

        // Cycle 2: test MSB
        gpio_put(BIT_3, 1);
        sleep_us(CLOCK_PERIOD_US / 2);
        if (gpio_get(V_COMP)) {
            result += 8;
        } else {
            gpio_put(BIT_3, 0);
        }
        sleep_us(CLOCK_PERIOD_US / 2);

        // Cycle 3: test BIT_2
        gpio_put(BIT_2, 1);
        sleep_us(CLOCK_PERIOD_US / 2);
        if (gpio_get(V_COMP)) {
            result += 4;
        } else {
            gpio_put(BIT_2, 0);
        }
        sleep_us(CLOCK_PERIOD_US / 2);

        // Cycle 4: test BIT_1
        gpio_put(BIT_1, 1);
        sleep_us(CLOCK_PERIOD_US / 2);
        if (gpio_get(V_COMP)) {
            result += 2;
        } else {
            gpio_put(BIT_1, 0);
        }
        sleep_us(CLOCK_PERIOD_US / 2);

        // Cycle 5: test LSB
        gpio_put(BIT_0, 1);
        sleep_us(CLOCK_PERIOD_US / 2);
        if (gpio_get(V_COMP)) {
            result += 1;
        } else {
            gpio_put(BIT_0, 0);
        }
        sleep_us(CLOCK_PERIOD_US / 2);

        printf("Result = %d\n", result);

    }



}