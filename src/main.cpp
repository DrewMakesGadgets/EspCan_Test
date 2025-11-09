#include <Adafruit_NeoPixel.h>

#define LED_PIN    2
#define LED_COUNT  1
#define BUZZER_PIN 3
#define BUTTON_PIN 0
#define COLOR_CYCLE_SPEED_MS 15  // Time between color updates in milliseconds

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Function to generate rainbow colors (0-255 input for full spectrum)
uint32_t Wheel(byte pos) {
  pos = 255 - pos;
  if (pos < 85) {
    return strip.Color(255 - pos * 3, 0, pos * 3);
  }
  if (pos < 170) {
    pos -= 85;
    return strip.Color(0, pos * 3, 255 - pos * 3);
  }
  pos -= 170;
  return strip.Color(pos * 3, 255 - pos * 3, 0);
}

void playSoundPattern() {
  // Warbling high-pitch alert followed by descending eerie tones
  // Warble: rapid alternation for attention
  for (int i = 0; i < 5; i++) {
    tone(BUZZER_PIN, 2000, 50);  // High pitch
    delay(60);
    tone(BUZZER_PIN, 2100, 50);  // Slightly higher for warble
    delay(60);
  }
  // Descending tones for troublesome feel
  tone(BUZZER_PIN, 1200, 200);  // High tone
  delay(250);
  tone(BUZZER_PIN, 1000, 200);  // Medium tone
  delay(250);
  tone(BUZZER_PIN, 800, 300);   // Low tone, longer for emphasis
  delay(350);
  noTone(BUZZER_PIN);
}

void setup() {
  randomSeed(analogRead(0));  // Seed random number generator with noise from unconnected pin
  strip.begin();
  strip.show();  // Initialize LED to off
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  static uint8_t colorPos = random(256);  // Start at random position (0-255)
  static unsigned long lastLEDUpdate = 0;
  static unsigned long lastSoundTime = 0;
  static unsigned long lastDebounceTime = 0;
  static int lastButtonState = HIGH;
  unsigned long currentTime = millis();

  // Button handling with simple debounce
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState != lastButtonState) {
    lastDebounceTime = currentTime;
  }
  if ((currentTime - lastDebounceTime) > 50) {  // 50ms debounce
    if (buttonState == LOW) {
      playSoundPattern();
    }
  }
  lastButtonState = buttonState;

  // Update LED color cycle based on COLOR_CYCLE_SPEED_MS
  if (currentTime - lastLEDUpdate >= COLOR_CYCLE_SPEED_MS) {
    lastLEDUpdate = currentTime;
    strip.setPixelColor(0, Wheel(colorPos));
    strip.show();
    colorPos++;  // Wraps around automatically (uint8_t overflow)
  }

  // Play sound pattern every 15 seconds
  if (currentTime - lastSoundTime >= 15000) {
    lastSoundTime = currentTime;
    //playSoundPattern();
  }
}