/*#include <DHT.h>

#define DHTPIN 2          // DHT sensor data pin
#define DHTTYPE DHT11     // Use DHT22 if you have one
DHT dht(DHTPIN, DHTTYPE);

#define SOIL_MOISTURE_PIN A0  // Analog pin for soil sensor
#define PIR_PIN 3             // Digital pin for motion sensor

void setup() {
    Serial.begin(9600);
    dht.begin();
    
}

void loop() {
    // Read temperature & humidity
    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Read soil moisture
    int soilValue = analogRead(SOIL_MOISTURE_PIN);
    int moisturePercent = map(soilValue, 1023, 300, 0, 100);  // Adjust for your sensor

    // Read motion sensor
    int motionDetected = digitalRead(PIR_PIN);

    // Display values
    Serial.println("----- Sensor Readings -----");
    Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
    Serial.print("Soil Moisture: "); Serial.print(moisturePercent); Serial.println(" %");
    Serial.print("Motion Detected: "); Serial.println(motionDetected ? "YES" : "NO");
    Serial.println("---------------------------\n");

    delay(2000);  // Wait before next reading
}
*/