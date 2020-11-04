/*!
 * @file mprls_simpletest.ino
 *
 * A basic test of the sensor with default settings
 * 
 * Designed specifically to work with the MPRLS sensor from Adafruit
 * ----> https://www.adafruit.com/products/3965
 *
 * These sensors use I2C to communicate, 2 pins (SCL+SDA) are required
 * to interface with the breakout.
 *
 * Adafruit invests time and resources providing this open source code,
 * please support Adafruit and open-source hardware by purchasing
 * products from Adafruit!
 *
 * Written by Limor Fried/Ladyada for Adafruit Industries.  
 *
 * MIT license, all text here must be included in any redistribution.
 * 
 * Code is based on the above, with added functionality for an override button,
 * and an LED indicator
 * 
 */
 
#include <Wire.h>
#include "Adafruit_MPRLS.h"

// You dont *need* a reset and EOC pin for most uses, so we set to -1 and don't connect
#define RESET_PIN  -1  // set to any GPIO pin # to hard-reset on begin()
#define EOC_PIN    -1  // set to any GPIO pin to read end-of-conversion by pin
Adafruit_MPRLS mpr = Adafruit_MPRLS(RESET_PIN, EOC_PIN);
const int ledPin =  22;
const int buttonPin = 2;
const int relayPin = 26;
int buttonState = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("MPRLS Simple Test");
  if (! mpr.begin()) {
    Serial.println("Failed to communicate with MPRLS sensor, check wiring?");
    while (1) {
      delay(10);
    }
  }
  Serial.println("Found MPRLS sensor");
  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buttonPin, INPUT);
}


void loop() {
  buttonState = digitalRead(buttonPin);
  if (buttonState == HIGH) {
    float pressure_hPa = mpr.readPressure();
    Serial.print("Pressure (hPa): "); Serial.println(pressure_hPa);
    float pressurePsi = pressure_hPa / 68.947572932;
    Serial.print("Pressure (PSI): "); Serial.println(pressurePsi);
    if (pressurePsi <= 14) {
      // Turn on the LED to indicate we're going to flip on the vacuum
      digitalWrite(ledPin, HIGH);
      digitalWrite(relayPin, HIGH);
    } else {
      digitalWrite(ledPin, LOW);
      digitalWrite(relayPin, LOW);
    }
  } else if (buttonState == HIGH) {
    digitalWrite(ledPin, LOW);
    digitalWrite(relayPin, LOW);
  } else {
    digitalWrite(ledPin, HIGH);
    digitalWrite(relayPin, HIGH);
  }
  delay(1000);
  /* we're going to need to read the pressure, and then decide if we need to trigger the relay for the vacuum
   *  once we trigger the vacuum, we want to check the pressure every second until it hits the expected pressure,
   *  once it goes above the preferred pressure, it will close the relay again.
   */
}
