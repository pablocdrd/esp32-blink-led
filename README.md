# ESP32 Blink in C (ESP-IDF)

![ESP32 Blink in Wokwi](led1.JPG)

This is my first time doing anything related to embedded systems. I was really curious so instead of directly buying an ESP32 I wanted to know how coding one of these would feel like, and yeah it's real fun. I decided to use the ESP32 simulator on Wokwi, and instead of programming in Arduino (C++) I went with ESP-IDF since I like coding in C. I found a beginner blinking LED example on [Random Nerd Tutorials](https://randomnerdtutorials.com/) to get started.

## Stuff I had to learn on the way
Since I was starting from zero with microcontrollers, even making one LED blink meant picking up a few fundamentals first:
- Basic circuit flow and LED polarity: an LED is a diode, so current only flows through it in one direction. The bent leg (anode, `+`) needs `3.3V` and the straight leg (cathode, `-`) goes to `GND` (`0V`) to close the loop.
- Board labels vs actual GPIOs: not every pin on an ESP32 can be used freely as an output. Some are input-only, and others are wired to internal components like the flash memory.
- Embedded C has no OS desktop to return to: unlike normal C programs that run and exit, a microcontroller runs from the moment it gets power until you unplug it. In ESP-IDF, execution starts in `void app_main(void)` instead of Arduino's `setup()` and `loop()`, and you need an infinite `while (1)` loop (`1` means `true` in C) so the program doesn't just finish after one blink.
- FreeRTOS ticks and the Watchdog: the ESP32 runs a lightweight real-time OS (FreeRTOS) that measures time in ticks instead of milliseconds (1 tick = 10 ms by default). Calling `vTaskDelay()` lets the CPU rest between blinks. Without a delay inside `while (1)`, a safety feature called the Watchdog thinks the chip crashed and restarts it.

## Wiring
- Bent leg of the LED (anode, +) goes to pin `2` (`GPIO 2`) on the right side of the board.
- Straight leg (cathode, -) goes to `GND`.

## What I learned from the code
- Unlike Arduino's `setup()` and `loop()`, ESP-IDF starts in `void app_main(void)` and needs a `while (1)` loop so the program doesn't just run once and stop.
- You have to reset the pin (`gpio_reset_pin`) and set it as an output (`GPIO_MODE_OUTPUT`) before sending `1` (3.3V) or `0` (0V) with `gpio_set_level`.
- FreeRTOS measures time in ticks instead of milliseconds (1 tick = 10 ms on the ESP32), so `vTaskDelay(1000 / portTICK_PERIOD_MS)` converts 1000 ms into 100 ticks and lets the CPU rest in between.

## Mistakes and weird stuff I noticed
- **The D2 pin trap:** At first I plugged the wire into `D2` on the bottom-left and the LED only flashed for a split second on startup. Turns out `D2` is wired to the internal flash memory (`GPIO 9`), while the actual `GPIO 2` is just labeled `2` on the right side.
- **Speed limits in the browser:** I played around with lowering the delay from `1000 ms` down to `150 ms`, `75 ms`, and `60 ms`. Around `60 ms` it stops looking like a clean blink and looks more like a dim, flickering light. Anything below `60 ms` doesn't show up at all—not because the ESP32 stops working (the serial console still prints `LED ON` and `LED OFF`), but because the browser and monitor refresh rate (~60 Hz) can't keep up. On a real physical LED on a desk you'd propbably still see it blinking (I can't wait to get my hands on a real one and try other circuits). (Also, `1 ms` does nothing because `1 / 10` in C integer math equals `0` ticks).

After getting the example working, I deleted the code and rewrote it from memory twice with my own comments to make sure I understood every line. I also used AI along the way as a tutor to explain how FreeRTOS works, why the `D2` pin behaved like that, and why the simulator hits a wall around 60 ms.
