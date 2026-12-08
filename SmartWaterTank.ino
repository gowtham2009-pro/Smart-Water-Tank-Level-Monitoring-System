
#define TRIG_PIN 5
#define ECHO_PIN 18

// Tank dimensions
const float tankHeight = 30.0;  // Tank height in cm
const float tankCapacity = 100.0; // Capacity in litres

float distance;
float waterLevel;
float percentage;
float litres;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Smart Water Tank Monitoring System");
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Measure echo time
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    Serial.println("Sensor reading error!");
    delay(1000);
    return;
  }

  // Calculate distance
  distance = duration * 0.0343 / 2;

  // Calculate water level
  waterLevel = tankHeight - distance;

  waterLevel = constrain(waterLevel, 0, tankHeight);

  // Calculate percentage and litres
  percentage = (waterLevel / tankHeight) * 100;
  litres = (percentage / 100) * tankCapacity;

  // Display results
  Serial.println("----------------------");
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Water Level: ");
  Serial.print(waterLevel);
  Serial.println(" cm");

  Serial.print("Water Percentage: ");
  Serial.print(percentage);
  Serial.println(" %");

  Serial.print("Available Water: ");
  Serial.print(litres);
  Serial.println(" Litres");

  if (percentage >= 90) {
    Serial.println("ALERT: Tank Almost FULL!");
  }
  else if (percentage <= 20) {
    Serial.println("ALERT: Low Water Level!");
  }
  else {
    Serial.println("Water Level: NORMAL");
  }

  delay(2000);
}
