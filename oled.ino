#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define SDA_PIN 21  // SDK on OLED = SDA on ESP32
#define SCL_PIN 22  // SLC on OLED = SCL on ESP32

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found! Check connections."));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // ---- Line 1 ----
  display.setTextSize(2);
  display.setCursor((SCREEN_WIDTH - 7 * 12) / 2, 5); // Center "Welcome"
  display.print("Welcome");

  // ---- Line 2 ----
  display.setTextSize(1);
  display.setCursor((SCREEN_WIDTH - 2 * 6) / 2, 30); // Center "to"
  display.print("to");

  // ---- Line 3 ----
  display.setTextSize(2);
  display.setCursor((SCREEN_WIDTH - 11 * 12) / 2, 42); // Center "Surya-Setu"
  display.print("Surya-Setu");

  display.display();
}

void loop() {
  // Nothing here
}
