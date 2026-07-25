# ILI9341 Bare-Metal Driver for STM32F103

Custom register-level driver for the ILI9341 240x320 TFT on STM32F103 (Blue Pill). No HAL, no libraries — just direct register poking.

## Wiring

| TFT Pin | STM32 Pin |
|---------|-----------|
| CS | PA4 |
| SCK | PA5 |
| MOSI | PA7 |
| DC | PA1 |
| RESET | PA0 |
| LED | PA2 (backlight) |

## Files

- `gp_drive.c/h` — GPIO init/read/write via registers
- `SPI_drive.c/h` — SPI1/SPI2 bare-metal TX
- `systick.c/h` — millisecond delays using SysTick
- `tft_drive.c/h` — ILI9341 init, drawing, fonts, DMA
- `main.c` — animated face demo (5 emotions + blink + eye movement)

## How It Works

**Init:** `ILI9341_Init()` sends the full power-on sequence over SPI1 — reset, power control registers, gamma tables, sleep out, display on.

**Drawing:** `set_box()` defines a pixel window, then `ILI9341_DrawColor()` pushes 16-bit RGB565 pixels. `ILI9341_WriteStr_Optimized()` draws 5x8 ASCII text from a built-in font table.

**DMA:** Full frame buffer is 153 KB — too big for 20 KB RAM. Using a 35-row partial buffer (16.8 KB) blasted in 9 chunks via DMA1 Channel3 → SPI1_TX. Much faster for solid fills.

## Demo

Cycles through: **Happy → Surprised → Angry → Sad → Neutral**

Each face has procedural eyes, eyebrows, and mouth shapes. Blink and look-around animations between emotions.

## Known Bugs

| Bug | File | Fix |
|-----|------|-----|
| SPI2 CS uses PA12 instead of PB12 | `SPI_drive.c` | Change to `W_GP(PB,12,0)` |
| `set_pos()` hardcodes 239/319 | `tft_drive.c` | Use `LCD_WIDTH-1` / `LCD_HEIGHT-1` |
| No Y bounds check in text render | `tft_drive.c` | Add `y + 7 &lt; LCD_HEIGHT` check |

## Build

1. Add all `.c` files to STM32 project
2. Include header paths
3. Flash to STM32F103 @ 72 MHz

## Performance

- Pixel-by-pixel fill: ~2-3 FPS
- Box-optimized: ~15-20 FPS
- DMA (35-row chunks): ~30-40 FPS

---

Built from scratch for learning.
