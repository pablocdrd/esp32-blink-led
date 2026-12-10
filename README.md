# ESP32 Blink in C (ESP-IDF & FreeRTOS)

![ESP32 Blink in Wokwi](led_blinker.JPG)

**Stack:** C, ESP-IDF, FreeRTOS, Wokwi

This is my first time doing anything related to embedded systems. I was really curious about how coding a microcontroller actually feels, so instead of buying an ESP32 right away I tried it out on the Wokwi simulator. Instead of using Arduino (C++), I went with the official ESP-IDF framework because I like C and wanted to see how things work closer to the hardware.

The code in main.c comes straight from [this Random Nerd Tutorials guide](https://randomnerdtutorials.com/esp-idf-esp32-blink-led/). I used it as a starting point, deleted it, and rewrote it from memory a couple of times with my own comments so I actually understood what every line was doing. I also used AI as a tutor while building this to help explain FreeRTOS internals, diagnose the D2 pin issue, and other doubts I had.

## Wiring
- Bent leg of the LED (anode, +) to pin 2 (GPIO 2) on the right side of the board, with a 220Ω current-limiting resistor.
- Straight leg (cathode, -) to GND.

## Debugging and Timing Tests

Even on a basic blink circuit, I ran into a few interesting hardware and timing quirks:

- **Pinout mismatch (D2 vs GPIO 2):** At first I plugged the LED into the pin labeled D2 on the bottom-left of the board. The serial monitor kept printing LED ON and LED OFF, but the LED only flashed once on boot and stayed off. Checking the pinout, D2 is wired to the internal SPI flash (GPIO 9), while the actual GPIO 2 is just labeled 2 on the right column. Moving the wire fixed it.
- **Timing boundary tests (1000 ms down to 1 ms):** I lowered the delay step by step (1000 ms, 150 ms, 75 ms, 60 ms, 50 ms, 1 ms) to see where the blink stops being visible:
  - Around 60 ms, it stops looking like a clean on/off blink and looks more like a dim, flickering light (basically how PWM dimming works).
  - Below 60 ms, the LED doesn't appear to blink at all in Wokwi, even though the serial console proves the C code is still toggling the pin. That's a simulator bottleneck rather than an ESP32 limit: a standard browser and 60 Hz monitor (~16.6 ms per frame) can't keep up with transitions that fast, whereas a physical LED on a desk would still visibly flicker.
  - At 1 ms, there is no real delay at all because FreeRTOS defaults to 10 ms per tick on the ESP32, and C integer division (1 / 10) evaluates to 0 ticks.

## Things I Learned Along the Way

Starting from zero with microcontrollers meant picking up a bunch of fundamentals just to get one LED working:

- **No OS to exit back to:** Unlike desktop C programs that run and return, embedded code starts in void app_main(void) (instead of Arduino's setup() and loop()) and runs inside an infinite while (1) loop until power is cut.
- **Pin configuration:** Before sending 1 (3.3V) or 0 (0V) with gpio_set_level(), you have to clear default pin functions with gpio_reset_pin() and set the direction with GPIO_MODE_OUTPUT.
- **FreeRTOS ticks and the Watchdog:** vTaskDelay(1000 / portTICK_PERIOD_MS) converts milliseconds into OS ticks (100 ticks) and yields the CPU so other background tasks can run. If you remove the delay inside while (1), the ESP32's Task Watchdog assumes the program hung and reboots the chip.
- **Diode polarity:** Current only flows one way through an LED, from the higher voltage pin (3.3V on GPIO 2) through the anode to GND (0V).
