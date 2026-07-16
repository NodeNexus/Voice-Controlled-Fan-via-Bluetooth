/*
 * Voice controlled fan
 * Understands "fan on", "turn it off" and "on for 30 minutes" from any
 * Bluetooth voice or terminal app.
 */
#include <SoftwareSerial.h>

const byte RELAY_PIN = 8;
const byte RELAY_ON = LOW;           // most relay boards switch on a low signal. Use HIGH if yours does not.
const unsigned long QUIET_MS = 150;  // some apps send no line ending, so a pause ends the phrase
const long MAX_TIMER_MIN = 720;

SoftwareSerial bluetooth(10, 11);  // RX from HC-05 TX, TX to HC-05 RX through a 1k/2k divider
char phrase[48];
byte length = 0;
unsigned long lastByte = 0, timerStart = 0, timerLength = 0;

void setFan(bool on, unsigned long minutes = 0) {
  digitalWrite(RELAY_PIN, on ? RELAY_ON : !RELAY_ON);
  timerStart = millis();
  timerLength = on ? minutes * 60000UL : 0;
  if (on && minutes) {
    bluetooth.print(F("Fan on for "));
    bluetooth.print(minutes);
    bluetooth.println(F(" minutes"));
  } else {
    bluetooth.println(on ? F("Fan on") : F("Fan off"));
  }
}

void handlePhrase() {
  phrase[length] = '\0';
  length = 0;
  int state = -1;
  long minutes = 0;
  for (char *word = strtok(strlwr(phrase), " *#"); word; word = strtok(nullptr, " *#")) {
    if (strcmp(word, "on") == 0) state = 1;
    else if (strcmp(word, "off") == 0) state = 0;
    else if (isdigit(word[0])) minutes = atol(word);
  }
  if (state < 0) bluetooth.println(F("Say on, off, or on for 30 minutes"));
  else setFan(state == 1, constrain(minutes, 0, MAX_TIMER_MIN));
}

void setup() {
  bluetooth.begin(9600);
  digitalWrite(RELAY_PIN, !RELAY_ON);  // set the level first so the relay does not click on at start-up
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  while (bluetooth.available()) {
    const char c = bluetooth.read();
    lastByte = millis();
    if (c == '\n' || c == '\r' || c == '#') {
      if (length > 0) handlePhrase();
    } else if (length < sizeof(phrase) - 1) {
      phrase[length++] = c;
    }
  }
  if (length > 0 && millis() - lastByte > QUIET_MS) handlePhrase();
  if (timerLength && millis() - timerStart >= timerLength) setFan(false);
}
