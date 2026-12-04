# ESP32 Game Boy Camera Slideshow

A simple 128x128 slideshow for an ESP32-C3 and ST7735 TFT display. The sketch reads RGB565 image files from LittleFS and cycles through them automatically.

![Slideshow preview](slideshow.jpg)

## Hardware

- Adafruit QT Py ESP32-C3 or another compatible ESP32-C3
- ST7735 128x128 TFT display
- SPI connections:

| TFT | ESP32-C3 |
| --- | --- |
| CS | GPIO 2 |
| DC | GPIO 0 |
| RST | GPIO 5 |
| MOSI | GPIO 4 |
| SCK | GPIO 3 |

## Arduino Libraries

Install these from the Arduino Library Manager:

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library

The ESP32 Arduino core also provides `LittleFS`.

## Prepare the Images

1. Install Python and Pillow:

   ```bash
   pip install Pillow
   ```

2. Place PNG images in this project folder or in another folder.

3. Convert them:

   ```bash
   python convert_to_rgb565.py
   ```

   Or specify a folder or individual files:

   ```bash
   python convert_to_rgb565.py path/to/images/
   python convert_to_rgb565.py image1.png image2.png
   ```

The converter resizes images to 128x128, letterboxes them on a black background, and writes raw RGB565 `.bin` files to `data/`. It also creates `data/slideshow_files.h`.

Copy `data/slideshow_files.h` to the project sketch folder as `slideshow_files.h`.

## Upload

1. In the Arduino IDE, select the appropriate ESP32-C3 board.
2. Upload the contents of `data/` to the ESP32 LittleFS filesystem using the ESP32 LittleFS Data Upload tool.
3. Upload `slideshow.ino` to the board.
4. Open the serial monitor at 9600 baud if you want slideshow status messages.

Each slide stays visible for three seconds by default. Change `SLIDE_DELAY_MS` in `slideshow.ino` to adjust the timing.

## License

This project is released under CC0 1.0 Universal. See [LICENSE](LICENSE).
