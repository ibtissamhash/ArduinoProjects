 //Code source pour la visualisation de la durée d'allumage sur la LED en fonction du mode repeatable trigger 
    int pinEntree = 2;       // broche du PIR
int ledPin = 13;         // LED intégrée
int val = 0;

unsigned long lastTrigger = 0;
unsigned long triggerInterval = 1000; // 1 seconde entre triggers répétés

void setup() {
  pinMode(pinEntree, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  val = digitalRead(pinEntree);

  if (val == HIGH) {
    digitalWrite(ledPin, HIGH); // allume la LED
    // répéter le trigger toutes les triggerInterval ms
    if (millis() - lastTrigger >= triggerInterval) {
      Serial.println("Mouvement detecte!");
      lastTrigger = millis();
    }
  } else {
    digitalWrite(ledPin, LOW); // éteindre la LED
    lastTrigger = 0; // réinitialiser pour la prochaine détection
  }
}
