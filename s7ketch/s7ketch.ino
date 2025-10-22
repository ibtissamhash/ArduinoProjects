//Code source pour la visualisation de la durée d'allumage sur la LED sans le mode repeatable trigger]
    int pinEntree = 2;    // Broche d'entrée du capteur PIR
int led = 13;         // LED intégrée (ou LED externe sur D13)
int etatPir = LOW;    // État précédent du capteur
int val = 0;          // Valeur lue sur la broche

// Durée d'allumage fixe pour le mode "single trigger"
unsigned long dureeSingle = 3000; // 3 secondes
unsigned long tempsAllumage = 0;  // Mémorise le temps d'allumage

void setup() {
  pinMode(pinEntree, INPUT);  // Capteur PIR en entrée
  pinMode(led, OUTPUT);       // LED en sortie
  Serial.begin(9600);
  Serial.println("Systeme pret - Test du mode repeatable trigger");
}

void loop() {
  val = digitalRead(pinEntree);  // Lire la valeur du capteur PIR

  if (val == HIGH) {  // Si un mouvement est détecté
    digitalWrite(led, HIGH); // Allume la LED

    if (etatPir == LOW) { // Si c'est un nouveau mouvement
      Serial.println("Mouvement detecte !");
      etatPir = HIGH;
      tempsAllumage = millis(); // Sauvegarder le moment où le mouvement a été détecté
    }

  } else {  // Si aucun mouvement détecté
    // Mode SINGLE TRIGGER : la LED reste allumée un court instant après la fin du signal
    if (etatPir == HIGH) {
      Serial.println("Mouvement termine !");
      etatPir = LOW;
      tempsAllumage = millis(); // Note le moment de la fin du mouvement
    }

    // Éteindre la LED après la durée définie (seulement en single trigger)
    if (millis() - tempsAllumage >= dureeSingle) {
      digitalWrite(led, LOW);
    }
  }
}
