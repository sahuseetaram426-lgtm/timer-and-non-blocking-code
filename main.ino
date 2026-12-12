# Task 02: Timers and Non-Blocking Code

## Overview
This project demonstrates non-blocking execution using `millis()` timers (and/or hardware timers) instead of blocking `delay()` calls so that multiple timed tasks run concurrently without freezing the loop.

## Why Non-Blocking Code?
Using blocking `delay()` halts CPU execution during the wait period, which can delay sensor sampling, miss inputs, or disrupt concurrent timing. Non-blocking timer checks (`now - lastTime >= interval`) keep the system responsive across multiple intervals.

## Components Used
- **Controller / Simulator:** `[e.g., Arduino Uno / ESP32 / Wokwi]`
- **Input / Sensor:** `[e.g., Potentiometer / LDR / Push Button / Sensor]`
- **Outputs / Indicators:** `[e.g., Heartbeat LED + 220Ω Resistor, Alert LED / Buzzer / Relay]`

## Pin Mapping
| Component | Pin Name | Controller Pin | Notes |
| :--- | :--- | :--- | :--- |
| `[Input / Sensor]` | `[SIG / A0]` | `[A0]` | `[Analog or digital input]` |
| `[Heartbeat LED]` | `[Anode]` | `[Pin 8]` | `[With 220Ω resistor]` |
| `[Actuator / Alert]` | `[IN / Anode]` | `[Pin 9]` | `[Timed active window output]` |
| `Common Ground` | `GND` | `GND` | `Shared ground across all modules` |

## Wiring Diagram
The circuit wiring diagram is available in [`wiring/wiring-diagram.png`](wiring/wiring-diagram.png).

## Timer Schedule
- **Heartbeat / Status LED Task:** Toggles every `[200 ms]`.
- **Sensor / Input Sampling Task:** Reads input every `[500 ms]` and checks `[threshold / event]`.
- **Timed Actuator Window:** Keeps the output active for `[2000 ms]` after a trigger and automatically turns it OFF once elapsed—without blocking other tasks.

## How to Run & Test
1. Open [`src/main.ino`](src/main.ino) in Arduino IDE or your simulator (`[Wokwi / Tinkercad]`).
2. Connect components per [`wiring/wiring-diagram.png`](wiring/wiring-diagram.png).
3. Run the code and open the **Serial Monitor** at `[115200]` baud.
4. Confirm that fast periodic updates, slower sensor reads, and the timed actuator shutoff all work smoothly without blocking `delay()`.

## Simulation / Demo Link (If Applicable)
- Public Simulator Link: `[Insert public link that opens without sign-in]`
