# Arduino games and gadgets

Small kid-friendly Arduino projects: a Simon memory game, a 4-in-1 game box, and some noisy gadgets. Each folder is one sketch, with its wiring in the comments at the top.

## Games

| Sketch | Board | What it does |
|---|---|---|
| `simon` | Arduino Nano or Uno | Simon: copy the lights and sounds, and the pattern grows each round |
| `simon_d1` | Wemos D1 mini | Battery version of Simon. Wi-Fi off, sleeps after 2 minutes, RESET wakes it |
| `game_box` | Arduino Nano | Four games on the same hardware: Simon, Whack-a-Light, Quick Draw (2 players), Music Box |

### Simon wiring (Nano or Uno; `game_box` uses the same)

| Color | Button (other leg to GND) | LED (through 220 ohm, short leg to GND) |
|---|---|---|
| Green | D2 | D8 |
| Red | D3 | D9 |
| Yellow | D4 | D10 |
| Blue | D5 | D11 |

Sound: D12 → 10k resistor → A+ on a PAM8302 amp (Vin to 5V, GND and A- to GND), with the speaker on the amp's screw terminals. A piezo buzzer from D12 to GND also works.

Hold any button while powering on for quiet mode (lights only).

`simon_d1` uses different pins; see the top of that sketch.

## Gadgets

| Sketch | Board | What it does |
|---|---|---|
| `explosion_button` | Uno or Nano | Motion arms a glowing arcade button; press it for a "boom" |
| `keep_out_alarm` | Uno or Nano | Motion sensor siren for a bedroom door |
| `magic_wand` | Uno or Nano | A magnet in a wand sets off sound effects through a reed switch |
| `sci_fi_sound_machine` | Uno or Nano | Joystick theremin with a laser button |
| `doorbell_button` + `doorbell_buzzer` | two Wemos D1 minis | Wireless doorbell over ESP-NOW, no router needed |

## Test sketches

`blink_test`, `button_test`, `joint_test`, `pin_finder` and `sound_test` help find wiring and soldering problems.

## Upload

With [arduino-cli](https://arduino.github.io/arduino-cli/) (change the port to match yours):

```
# Nano clone with the old bootloader (for an Uno use arduino:avr:uno)
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328old simon
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:nano:cpu=atmega328old simon

# Wemos D1 mini (needs the esp8266 core)
arduino-cli compile --fqbn esp8266:esp8266:d1_mini simon_d1
arduino-cli upload -p /dev/ttyUSB0 --fqbn esp8266:esp8266:d1_mini simon_d1
```

## Status

Everything compiles. Simon has been built and played on a Nano. The D1 version, the game box and the gadgets haven't been tested on real hardware yet.
