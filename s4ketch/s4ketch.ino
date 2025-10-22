//caption= Code source pour detection de mouvement a l'aide de capteur PIR  ]
int pinEntree = 2; // choisir la broche d'entrée (pour capteur PIR)
int etatPir = LOW;
int val = 0; // variable pour la lecture du statut de la broche

void setup() {
    pinMode(pinEntree, INPUT); // déclarer le capteur comme entrée
    Serial.begin(9600);
}

void loop() {
    val = digitalRead(pinEntree); // lire la valeur entrée

    if (val == HIGH) { // vérifier si l'entrée est haute
        if (etatPir == LOW) {
            Serial.println("Mouvement detecte!"); // imprimer à chaque changement de sorti
            // on vient d'allumer
            etatPir = HIGH;
        }
    } else {
        if (etatPir == HIGH) {
            Serial.println("Mouvement termine!"); // imprimer à chaque changement de sorti
            // le mouvement vient de s'arrêter
            etatPir = LOW;
        }
    }
}