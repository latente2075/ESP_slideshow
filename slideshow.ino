/**
 * slideshow.ino
 * Game Boy Camera slideshow for ESP32 + ST7735 128x128
 * https://www.latente.it/blog
 *
 * SETUP:
 *   1. Run convert_to_rgb565.py on your PNG files
 *   2. Copy the slideshow_files.h into this sketch folder and generated .bin files in sketch_folder/data
 *   3. Upload the filesystem:
 *        Arduino IDE → Tools → ESP32 Sketch Data Upload (LittleFS)
 *        (requires "ESP32 LittleFS Data Upload" plugin)
 *   4. Upload the sketch
 *
 * Use as board: Adafruit QT Py ESP32-C3
 *
 * Libraries needed (all via Library Manager):
 *   - Adafruit ST7735 and ST7789 Library
 *   - Adafruit GFX Library
 *   - LittleFS (built-in with ESP32 Arduino core)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <LittleFS.h>

// Auto-generated header with file list
#include "slideshow_files.h"

// --- Pin definitions (Aliexpress ESP32 C3 Mini TV LCD) ---
#define TFT_CS   2
#define TFT_DC   0
#define TFT_RST  5
#define MOSI_PIN 4
#define SCK_PIN  3

// --- Display ---
SPIClass spi(SPI);
Adafruit_ST7735 tft = Adafruit_ST7735(&spi, TFT_CS, TFT_DC, TFT_RST);

// --- Slideshow config ---
#define SLIDE_DELAY_MS  3000   // Time each image stays on screen (ms)
#define IMG_W           128
#define IMG_H           128

// Row buffer for streaming (avoids allocating 32KB at once)
uint16_t rowBuf[IMG_W];

// --- Display one RGB565 .bin file from LittleFS ---
bool showImage(const char* path) {
  File f = LittleFS.open(path, "r");
  if (!f) {
    Serial.print("Cannot open: ");
    Serial.println(path);
    return false;
  }

  Serial.print("Showing: ");
  Serial.println(path);

  for (int y = 0; y < IMG_H; y++) {
    // Read one row (128 pixels × 2 bytes = 256 bytes)
    size_t bytesRead = f.read((uint8_t*)rowBuf, IMG_W * 2);
    if (bytesRead == 0) break;

    // Swap bytes if needed (big-endian → little-endian for pushImage)
    for (int x = 0; x < IMG_W; x++) {
      uint16_t px = rowBuf[x];
      rowBuf[x] = (px >> 8) | (px << 8);  // byte swap
    }

    tft.drawRGBBitmap(0, y, rowBuf, IMG_W, 1);
  }

  f.close();
  return true;
}

// --- Transition: fade to black (using brightness steps via fillRect overlay) ---
// Since your backlight is fixed, we simulate a "wipe" transition instead
void wipeTransition() {
  for (int x = 0; x < IMG_W; x += 4) {
    tft.fillRect(x, 0, 4, IMG_H, ST77XX_BLACK);
    delay(5);
  }
}

void setup() {
  Serial.begin(9600);
  delay(500);

  // Init display
  spi.begin(SCK_PIN, -1, MOSI_PIN, -1);
  tft.initR(INITR_144GREENTAB); // latente.it fix for correct display
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);

  // Splash screen
  tft.setCursor(10, 55);
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(1);
  tft.print("Game Boy Camera");
  tft.setCursor(30, 68);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("latente.it");

  // Init LittleFS
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed!");
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(0, 55);
    tft.setTextColor(ST77XX_RED);
    tft.setTextSize(1);
    tft.println(" LittleFS ERROR");
    tft.println(" Upload data first");
    while (true) delay(1000);
  }

  Serial.println("LittleFS mounted OK");
  Serial.print("Slide count: ");
  Serial.println(SLIDE_COUNT);

  delay(2000);
}

void loop() {
  static int currentSlide = 0;

  if (SLIDE_COUNT == 0) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 60);
    tft.setTextColor(ST77XX_RED);
    tft.print("No images found!");
    delay(2000);
    return;
  }

  // Show current image
  showImage(slideFiles[currentSlide]);

  // Wait
  delay(SLIDE_DELAY_MS);

  // Transition
  wipeTransition();

  // Advance
  currentSlide = (currentSlide + 1) % SLIDE_COUNT;
}
