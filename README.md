# Automatic Door Lock

An Arduino-based door lock that opens with a 4-digit keypad code and relocks itself. Built by Isabela Teck as a final project.

## How it works
1. Type a 4-digit code on the 4x4 keypad and press **#** (press **\*** to clear).
2. The Arduino checks the code against the saved password.
3. If it is correct, pin 10 turns on an NPN transistor, which switches a relay. The relay powers the lock circuit (a DC motor on a 9V battery stands in for a 12V solenoid lock).
4. After 5 seconds, the lock relocks automatically.
5. A green LED means access granted. A blue LED blinks for a wrong code. The Serial Monitor logs every event.

## Parts
| Component | Qty |
|---|---|
| Arduino Uno R3 | 1 |
| 4x4 membrane keypad | 1 |
| 5V SPDT relay | 1 |
| NPN transistor | 1 |
| Diode | 1 |
| DC motor (solenoid stand-in) | 1 |
| 9V battery | 1 |
| Green LED, blue LED | 2 |
| 220 Ω resistors | 2 |
| 1 kΩ resistor | 1 |

## Wiring
- Keypad rows → pins 9, 8, 7, 6; columns → pins 5, 4, 3, 2
- Green LED → pin 12 (through 220 Ω); blue LED → pin 11 (through 220 Ω)
- Pin 10 → 1 kΩ → transistor base; emitter → GND; collector → relay coil
- Relay coil other side → 5V, with a diode across the coil
- 9V battery + → relay COM; relay NO → motor → battery −

## Software
- Library: **Keypad.h** (Mark Stanley and Alexander Brevig)
- `DoorLock` class: `begin()`, `unlock()`, `lock()`, `update()`
- Functions: `handleKey()`, `checkCode()`, `blinkDenied()`
- Uses `millis()` instead of `delay()` so the keypad keeps working while the lock is open
- Change `PASSWORD` to set a new code and `UNLOCK_TIME` to change how long it stays open

## Demo
[Watch the demo video](https://www.youtube.com/watch?v=-g7NhSNpAvY)

## Future improvements
- RFID card reader
- Real 12V solenoid lock
- Door sensor (reed switch) and LCD screen
- 3D-printed case
