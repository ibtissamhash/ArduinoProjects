// Code source pour la imulation de repeatable trigger ][h!]
    int pinEntree = 2;       // broche du PIR
        // LED intégrée
int val = 0;

unsigned long lastTrigger = 0;
unsigned long triggerInterval = 1000; // 1 seconde entre triggers répétés

void setup() {
  pinMode(pinEntree, INPUT);

  Serial.begin(9600);
}

void loop() {
  val = digitalRead(pinEntree);

  if (val == HIGH) {
     
    // répéter le trigger toutes les triggerInterval ms
    if (millis() - lastTrigger >= triggerInterval) {
      Serial.println("Mouvement detecte!");
      lastTrigger = millis();
    }
  } else {
    Serial.println("Mouvement Terminé!");
    lastTrigger = 0; // réinitialiser pour la prochaine détection
  }
}
