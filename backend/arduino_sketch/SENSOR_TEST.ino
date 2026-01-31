// ARDUINO SETUP & TESTING GUIDE
// Use this sketch to test individual sensors before running main CIPA_Sensor.ino

#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

#define ONE_WIRE_BUS 2
#define DHTPIN 3
#define DHTTYPE DHT22
#define GSR_PIN A0

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  delay(2000);
  
  Serial.println("=== CIPA SENSOR TEST ===");
  Serial.println("Testing all sensors...\n");
  
  ds18b20.begin();
  dht.begin();
}

void loop() {
  delay(2000);
  
  Serial.println("\n--- SENSOR READINGS ---");
  
  // Test DS18B20 Temperature
  Serial.print("DS18B20 Temp: ");
  ds18b20.requestTemperatures();
  float skinTemp = ds18b20.getTempCByIndex(0);
  if (isnan(skinTemp) || skinTemp < -50 || skinTemp > 50) {
    Serial.println("ERROR or DISCONNECTED");
  } else {
    Serial.print(skinTemp, 2);
    Serial.println("°C");
  }
  
  // Test DHT22 Temperature
  Serial.print("DHT22 Temp: ");
  float dhtTemp = dht.readTemperature();
  if (isnan(dhtTemp)) {
    Serial.println("ERROR or DISCONNECTED");
  } else {
    Serial.print(dhtTemp, 2);
    Serial.println("°C");
  }
  
  // Test DHT22 Humidity
  Serial.print("DHT22 Humidity: ");
  float humidity = dht.readHumidity();
  if (isnan(humidity)) {
    Serial.println("ERROR or DISCONNECTED");
  } else {
    Serial.print(humidity, 2);
    Serial.println("%");
  }
  
  // Test GSR Sensor
  int gsr = analogRead(GSR_PIN);
  Serial.print("GSR (A0): ");
  Serial.println(gsr);
  
  // Format for dashboard
  Serial.print("\nDashboard Format: ");
  float tempOut = skinTemp;
  if (isnan(tempOut) || tempOut < -50) tempOut = dhtTemp;
  if (isnan(tempOut)) tempOut = 0.0;
  
  float humOut = humidity;
  if (isnan(humOut)) humOut = 0.0;
  
  Serial.print(tempOut, 1);
  Serial.print(",");
  Serial.print(humOut, 1);
  Serial.print(",");
  Serial.println(gsr);
  
  // Status
  Serial.println("\n--- SENSOR STATUS ---");
  Serial.println(isnan(skinTemp) ? "❌ DS18B20: FAIL" : "✓ DS18B20: OK");
  Serial.println(isnan(dhtTemp) || isnan(humidity) ? "❌ DHT22: FAIL" : "✓ DHT22: OK");
  Serial.println(gsr > 10 ? "✓ GSR: OK" : "⚠ GSR: LOW (check connection)");
}
