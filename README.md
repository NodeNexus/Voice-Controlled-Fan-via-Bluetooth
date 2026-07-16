# Voice controlled fan

Say "on for 30 minutes" and fall asleep. The fan switches itself off.

**[Try it in your browser](https://nodenexus.github.io/Voice-Controlled-Fan-via-Bluetooth/)**

[![Voice controlled fan, shown in its browser demo](https://nodenexus.github.io/Voice-Controlled-Fan-via-Bluetooth/preview.png)](https://nodenexus.github.io/Voice-Controlled-Fan-via-Bluetooth/)

## What it does

- Understands "on", "off" and "on for 30 minutes" in any sentence.
- Runs a timer of up to 12 hours.
- Confirms every command over Bluetooth.
- Keeps the fan off when power returns.

## Parts

- Arduino Uno
- HC-05 Bluetooth module
- 1 kΩ and 2 kΩ resistor
- Relay board

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| HC-05 | TXD | D10 |  |
| HC-05 | RXD | D11 | through a 1 kΩ / 2 kΩ divider, the module takes 3.3 V signals |
| Fan relay | IN | D8 |  |

HC-05 and relay to 5 V, all grounds together.

## Build it

1. Open `voicefan.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Pair your phone with the HC-05 (the PIN is usually 1234 or 0000) and connect with a Bluetooth voice or terminal app.

It needs no extra libraries.

## Commands

| Send | What happens |
|---|---|
| `fan on` | On until you say otherwise |
| `on for 30 minutes` | On, then off by itself |
| `turn it off` | Off |

## Settings

At the top of `voicefan.ino`:

| Setting | Default | What it does |
|---|---|---|
| `RELAY_ON` | LOW | Use `HIGH` for relay boards that switch on a high signal. |
| `MAX_TIMER_MIN` | 720 | Longest timer, in minutes. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- Relays that switch mains voltage need an enclosure, a fuse and someone who knows mains wiring.
- Numbers have to arrive as digits, which is how voice apps usually write them.

## Licence

[MIT](LICENSE)
