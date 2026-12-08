#include <stdio.h> // Standard Input-Output C library
#include "freertos/FreeRTOS.h" // FreeRTOS is a mini real-time OP for ESP32
#include "freertos/task.h" // task.h brings functions like "vTaskDelay"
#include "driver/gpio.h" // gpio.h is used to control de GPIO pins on the MCU
#include "sdkconfig.h" // Brings in project configuration settings (not used)

// Define the GPIO pin for the LED (GPIO 2 is common for onboard LEDs)
#define BLINK_GPIO 2

void app_main(void) // Function with no output and doesn't require any given data to work
{
    // Configure the GPIO pin
    gpio_reset_pin(BLINK_GPIO); // Disconnects pin from any default function
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT); // Set transistor for output voltage

    // Blink loop
    while (1) { // While MCU has power (1), run loop
        // Turn LED ON
        printf("LED ON\n");
        gpio_set_level(BLINK_GPIO, 1); // 1 is equivalent 3,3 volts 
        vTaskDelay(1000/ portTICK_PERIOD_MS); // Delay 1 second

        // Turn LED OFF
        printf("LED OFF\n");
        gpio_set_level(BLINK_GPIO, 0); // No power
        vTaskDelay(500/ portTICK_PERIOD_MS); // Delay 0,5 second
    }
}