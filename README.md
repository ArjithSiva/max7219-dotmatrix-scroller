# 16 – MAX7219 Dot Matrix Scroller

Scrolls a text message across the 8x8 LED dot matrix — classic "ticker" display.

## Components
- Arduino Uno / Nano
- MAX7219 8x8 LED dot matrix module

## Wiring
| MAX7219 | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | D12 |
| CS | D10 |
| CLK | D11 |

## Libraries
- LedControl (by Eberhard Fahle)

## How it works
LedControl handles talking to the MAX7219 driver chip. The sketch renders each character of your message using a tiny built-in 8x8 bitmap font and scrolls it left, one column at a time. Change `const char message[]` to whatever text you want.
