#include <Arduino.h>

// Linear Regression model coefficients
float coefficients[] = {0.00028257527971295004, 0.0011358733532341988, -5.317533870601923e-05, 0.20483981331099876};
float intercept = -0.04991865962508897;

void setup() {
    Serial.begin(9600);
    Serial.println("Enter sensor values in the format: humidity temperature soil_moisture infrared_movement");
}

void loop() {
    if (Serial.available() > 0) {
        // Read input from Serial Monitor
        float humidity, temperature, soil_moisture, infrared_movement;
        Serial.parseFloat();
        humidity = Serial.parseFloat();
        temperature = Serial.parseFloat();
        soil_moisture = Serial.parseFloat();
        infrared_movement = Serial.parseFloat();
        
        // Compute linear regression output
        float prediction = intercept + 
                            (coefficients[0] * humidity) +
                            (coefficients[1] * temperature) +
                            (coefficients[2] * soil_moisture) +
                            (coefficients[3] * infrared_movement);
        
        // Apply threshold to determine pest detection
        int pest_detected = (prediction >= 0.5) ? 1 : 0;
        
        // Display results on Serial Monitor
        Serial.print("Pest Detection Prediction: ");
        Serial.println(prediction);
        Serial.print("Pests Detected: ");
        Serial.println(pest_detected);
        Serial.println("Enter next values:");
    }
}
