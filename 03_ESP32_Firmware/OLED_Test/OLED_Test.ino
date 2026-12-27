#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
// User-reported working wiring, controller not independently confirmed.
Adafruit_SSD1306 display(128, 64, 23, 18, 17, 16, -1);
void setup() {
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println("OLED init failed"); return;
  }
  display.clearDisplay(); display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1); display.setCursor(0,0);
  display.println("SolarGuard AI"); display.println("OLED test");
  display.println("Check screen visually"); display.display();
  Serial.println("OLED begin returned OK; visual confirmation required.");
}
void loop(){}
