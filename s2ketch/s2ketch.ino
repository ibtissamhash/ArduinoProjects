/*------- Envoi et réception d'un message sur le port série -------*/

int led = 2;        // Broche de la LED
char octet_rx = 0;  // Variable pour stocker l'octet reçu

void setup() {
  Serial.begin(9600);      // Initialisation de la communication série
  pinMode(led, OUTPUT);    // Définir la broche 9 comme sortie
  Serial.println("Pret a recevoir ('a' = allumer, 'e' = eteindre, 'c' = clignoter, 'i' = inverser)");
}

// Fonction pour faire clignoter la LED 5 fois
void clignoterLed() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(led, HIGH);
    delay(500);
    digitalWrite(led, LOW);
    delay(500);
  }
}

// Fonction pour inverser l'état actuel de la LED
void inverse(int pin) {
  int etat = digitalRead(pin);   // Lire l'état actuel
  digitalWrite(pin, !etat);      // Mettre l'état inverse
}


void loop() {
  if (Serial.available() > 0) {
    octet_rx = Serial.read(); // Lire l’octet reçu

    // Allumer la LED
    if (octet_rx == 'a') { 
      digitalWrite(led, HIGH);
      Serial.println("LED allumée");
    }

    // Éteindre la LED
    if (octet_rx == 'e') { 
      digitalWrite(led, LOW);
      Serial.println("LED éteinte");
    }

    // Clignoter la LED
    if (octet_rx == 'c') { 
      clignoterLed();
      Serial.println("LED clignote");
    }

    // Inverser l'état de la LED
    if (octet_rx == 'i') { 
      inverse(led); 
      Serial.println("LED inversée");
    }
  }
}

