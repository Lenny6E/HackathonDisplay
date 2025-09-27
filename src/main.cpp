#include <SPI.h>
#include <TFT_eSPI.h>

#define firstScreenCS 14

TFT_eSPI tft = TFT_eSPI();  // Shared instance

const int minValue = 0;
const int maxValue = 100;
bool bigNumber = true;

const int centerX = 120;
const int centerY = 120;
const int radius = 100;

// Per-display tracking
int lastValue1 = -1;
int lastValue2 = -1;

// --- Helper to select one screen ---
void selectScreen(int csPin) {
  digitalWrite(firstScreenCS, HIGH);
  digitalWrite(csPin, LOW);
}

void deselectScreens() {
  digitalWrite(firstScreenCS, HIGH);
}

// --- Draw static gauge elements ---
void drawGaugeBackground() {
  tft.fillScreen(TFT_BLACK);

  for (int i = -135; i <= 135; i++) {
    int r = radius - 8;
    int x = centerX + cos(radians(i)) * r;
    int y = centerY + sin(radians(i)) * r;
    tft.drawPixel(x, y, TFT_DARKGREY);
  }

  for (int i = 0; i <= 100; i += 5) {
    int angle = map(i, 0, 100, -135, 135);
    int x0 = centerX + cos(radians(angle)) * (radius - 20);
    int y0 = centerY + sin(radians(angle)) * (radius - 20);
    int x1 = centerX + cos(radians(angle)) * (radius - 10);
    int y1 = centerY + sin(radians(angle)) * (radius - 10);
    uint16_t color = (i % 10 == 0) ? TFT_CYAN : TFT_DARKCYAN;
    tft.drawLine(x0, y0, x1, y1, color);

    if (i % 20 == 0) {
      int tx = centerX + cos(radians(angle)) * (radius - 30);
      int ty = centerY + sin(radians(angle)) * (radius - 30);
      tft.setTextColor(TFT_CYAN);
      tft.setTextSize(bigNumber ? 2 : 1);
      bigNumber = !bigNumber;
      tft.setTextDatum(MC_DATUM);
      tft.drawNumber(i, tx, ty);
    }
  }
}

// --- Draw and erase needle per screen ---
void drawGaugeNeedle(int value, int lastValue) {
  // Erase old needle
  if (lastValue >= 0 && lastValue <= 100) {
    float angleOld = map(lastValue, minValue, maxValue, -140, 140);
    int oldX = centerX + cos(radians(angleOld)) * (radius - 20);
    int oldY = centerY + sin(radians(angleOld)) * (radius - 20);
    tft.drawLine(centerX, centerY, oldX, oldY, TFT_BLACK);
  }

  // Draw new needle
  float angle = map(value, minValue, maxValue, -140, 140);
  int x = centerX + cos(radians(angle)) * (radius - 20);
  int y = centerY + sin(radians(angle)) * (radius - 20);
  tft.drawLine(centerX, centerY, x, y, TFT_RED);

  // Draw value number
  tft.fillRect(0, 100, 80, 30, TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(3);
  tft.drawString(String(value), 50, 115);
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0));

  pinMode(firstScreenCS, OUTPUT);
  deselectScreens();

  // Init both displays
  digitalWrite(firstScreenCS, LOW);
  tft.init();
  tft.setRotation(2);
  deselectScreens();

  selectScreen(firstScreenCS);
  drawGaugeBackground();
//   drawGaugeNeedle(50, -1);
  deselectScreens();

  drawGaugeBackground();
//   drawGaugeNeedle(50, -1);
  deselectScreens();
}

void loop() {
  // Generate random values for both screens
  int value1 = random(minValue, maxValue + 1);

  Serial.printf("Display 1 = %d\n", value1);

  // Update display 1
  selectScreen(firstScreenCS);
  drawGaugeNeedle(value1, lastValue1);
  deselectScreens();
  lastValue1 = value1;

  delay(1000);
}
