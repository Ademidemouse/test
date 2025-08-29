// // library for the LCD display
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>

// // library for the temp sensor
// #include <OneWire.h>
// #include <DallasTemperature.h>

// // GPIO where the DS18B20 data line is connected
// #define ONE_WIRE_BUS 4

// OneWire oneWire(ONE_WIRE_BUS);
// DallasTemperature sensors(&oneWire);

// void setup() {
//   Serial.begin(115200);
//   delay(1000);

//   sensors.begin();
//   Serial.println("DS18B20 Temperature Sensor started");
// }

// void loop() {
//   sensors.requestTemperatures(); // Send command to get temperature
//   float temperatureC = sensors.getTempCByIndex(0);

//   if (temperatureC == DEVICE_DISCONNECTED_C) {
//     Serial.println("Error: Could not read temperature data");
//   } else {
//     Serial.print("Temperature: ");
//     Serial.print(temperatureC);
//     Serial.println(" °C");
//   }
  
//   delay(5000); // Read every 2 seconds
// }


// libraries for the sensors

#include <Wire.h>

// library for the LCD
#include <LiquidCrystal_I2C.h>

// lib for the UV sensor
#include <Adafruit_VEML6075.h>

// lib for the temp sensor
#include <DHT.h>


// PIN positions
#define DHTPIN 4         
#define DHTTYPE DHT11

#define MQ135_PIN 34      

LiquidCrystal_I2C lcd(0x27, 16, 2);  
DHT dht(DHTPIN, DHTTYPE);
Adafruit_VEML6075 uv = Adafruit_VEML6075();



void setup() {
  Serial.begin(115200);
  dht.begin();
  uv.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  int airQuality = analogRead(MQ135_PIN);
  float uvIndex = (uv.readUVA() + uv.readUVB()) / 2.0;

  displayReadings(temp, humidity, airQuality, uvIndex);
  delay(3000);
}



void displayReadings(float t, float h, int a, float uv) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(t);
  lcd.print("C H:");
  lcd.print(h);

  delay(3000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Air:");
  lcd.print(a);
  lcd.setCursor(0, 1);
  lcd.print("UV:");
  lcd.print(uv);

  delay(3000);
}
