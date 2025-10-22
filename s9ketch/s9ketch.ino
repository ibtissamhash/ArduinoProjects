//Code source pour la mesure de l'humidité à l'aide de capteur d'humidité]
    #define SENSOR_PIN A0

int sensorValue;

void setup() {
  Serial.begin(9600);
}

void loop() {
  sensorValue = analogRead(SENSOR_PIN);
  Serial.print("Humidité du sol: ");
  Serial.println(sensorValue);
  delay(1000);
}
