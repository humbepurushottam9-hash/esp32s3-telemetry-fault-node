# ESP32-S3 Deterministic Telemetry & Fault Node

Real-time embedded firmware built with **ESP-IDF** and **FreeRTOS** on the **ESP32-S3** microcontroller.

## Milestone 1.2: Hardware Interrupts & Debouncing
- Configured register-level GPIO outputs and active-low inputs using `gpio_config_t` (64-bit pin bitmasks).
- Implemented an `IRAM_ATTR` falling-edge Interrupt Service Routine (`GPIO_INTR_NEGEDGE`) for deterministic fault capture (< 2 µs hardware LED response).
- Added microsecond-resolution software debouncing (`esp_timer_get_time()`) to eliminate mechanical contact bounce.

## Hardware Pinout
| Function | ESP32-S3 Pin | Configuration |
| :--- | :--- | :--- |
| Fault Status LED | `GPIO4` | Push-Pull Output (220Ω series resistor) |
| Fault Trigger Input | `GPIO5` | Input with Internal Pull-Up, Falling-Edge ISR |

## Build & Flash (ESP-IDF)
