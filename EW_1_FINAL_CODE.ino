#include <OneWire.h>
#include <DallasTemperature.h>
#include <SoftwareSerial.h>  // Library for SoftwareSerial

// Data wire is connected to Arduino digital pin 2
#define ONE_WIRE_BUS 2

// Setup a oneWire instance to communicate with any OneWire devices
OneWire oneWire(ONE_WIRE_BUS);

// Pass the oneWire reference to DallasTemperature library
DallasTemperature sensors(&oneWire);

// SoftwareSerial for HC-05 Bluetooth module
SoftwareSerial bluetooth(4, 5); // RX (to TXD of HC-05), TX (to RXD of HC-05)

void setup(void) {
  Serial.begin(9600);        // Start serial communication for debugging
  bluetooth.begin(9600);     // Start Bluetooth communication
  sensors.begin();           // Initialize the temperature sensor
  pinMode(8, OUTPUT);        // Relay 1 control pin (fan)
  pinMode(9, OUTPUT);        // Relay 2 control pin (motor)
  pinMode(3, OUTPUT);        // LED control for ALARM

  // Initialize relays to OFF state (HIGH) because by default LOW means ON for the relay
  digitalWrite(8, HIGH);  // Fan OFF
  digitalWrite(9, HIGH);  // Motor OFF
}

void loop(void) {
  sensors.requestTemperatures();  // Request temperatures from sensors
  float temperatureC = sensors.getTempCByIndex(0);  // Get temperature in Celsius

  // Print temperature to the Serial Monitor for debugging
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  // Send the temperature to the phone via Bluetooth
  bluetooth.print("Temperature: ");
  bluetooth.print(temperatureC);
  bluetooth.println(" °C");

  // If temperature is greater than or equal to 24°C, turn ON fan and motor
  if (temperatureC >= 55.00 || temperatureC == -127.00) {
    digitalWrite(8, LOW);  // Turn ON fan
    digitalWrite(9, LOW);  // Turn ON motor
    digitalWrite(3, HIGH); // Turn ON alarm LED
    Serial.println("Fan and motor ON");
    bluetooth.println("Fan and motor ON");
  }

  // If temperature is less than or equal to 23°C, turn OFF fan and motor
  else if (temperatureC <= 35.00 || temperatureC == -127.00) {
    digitalWrite(8, HIGH);  // Turn OFF fan
    digitalWrite(9, HIGH);  // Turn OFF motor
    digitalWrite(3, LOW);   // Turn OFF alarm LED
    Serial.println("Fan and motor OFF");
    bluetooth.println("Fan and motor OFF");
  }

  delay(1000);  // Wait for 1 second before taking another reading
}