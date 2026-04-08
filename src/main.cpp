#include <Arduino.h>
#include <stdint.h>

#define LED_RED 18
#define LED_BLUE 16
#define BUTTON_EXT 19

#define DEBOUNCE_DELAY 20

const uint16_t blinkModes[] = {700, 400, 200, 100};
const uint8_t modeCount = sizeof(blinkModes) / sizeof(blinkModes[0]);

uint8_t currentMode = 0;
bool lastButtonState = LOW;

void changeMode();
void blinkLeds();
void printCurrentMode();

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(BUTTON_EXT, INPUT);

  Serial.begin(9600);
  Serial.println("System started");
  printCurrentMode();
}

void loop() {
  bool buttonState = digitalRead(BUTTON_EXT);

  if (lastButtonState == LOW && buttonState == HIGH) {
    changeMode();
    delay(DEBOUNCE_DELAY);
  }

  lastButtonState = buttonState;

  blinkLeds();
}

void changeMode() {
  currentMode++;

  if (currentMode >= modeCount) {
    currentMode = 0;
  }

  printCurrentMode();
}

void printCurrentMode() {
  Serial.print("Current mode: ");
  Serial.print(currentMode + 1);
  Serial.print(" | Blink delay: ");
  Serial.print(blinkModes[currentMode]);
  Serial.println(" ms");
}

void blinkLeds() {
  uint16_t blinkDelay = blinkModes[currentMode];

  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_BLUE, LOW);
  delay(blinkDelay);

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_BLUE, HIGH);
  delay(blinkDelay);
}