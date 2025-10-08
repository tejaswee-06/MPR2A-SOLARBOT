#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define the screen dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);

  // Initialize the OLED display using I2C address 0x3C
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Loop forever if allocation fails
  }

  // Clear the display buffer
  display.clearDisplay();

  // Set text properties
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  // Set the cursor position (column 0, row 0)
  display.setCursor(0, 0);

  // Print the text
  display.println(F("Hello,"));
  display.println(F("World!"));

  // Send the buffer content to the display hardware
  display.display(); 
}

void loop() {
  // This part is empty because we only need to write to the screen once.
}