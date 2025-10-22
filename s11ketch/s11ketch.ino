//Code source pour la commande du ventilateur à l’aide du Motor Shield L293D}]
#include <AFMotor.h>  // Bibliothèque pour le shield L293D

AF_DCMotor motor(1);  // Moteur DC connecté sur la sortie M1

int vitesse = 0;  // Variable pour stocker la valeur reçue

void setup() {
  Serial.begin(9600); // Initialisation de la communication série
  Serial.println("Entrez une valeur entre 0 et 255 pour ajuster la vitesse du ventilateur.");
  motor.setSpeed(0);   // Vitesse initiale : arrêt
  motor.run(RELEASE);  // Libère le moteur au démarrage
}

void loop() {
  if (Serial.available() > 0) {
    vitesse = Serial.parseInt();  // Lecture de la valeur saisie dans le moniteur série

    if (vitesse >= 0 && vitesse <= 255) {
      motor.setSpeed(vitesse);   // Application de la valeur PWM
      motor.run(FORWARD);        // Lancer le moteur dans le sens avant
      Serial.print("Vitesse actuelle : ");
      Serial.println(vitesse);
    } else {
      Serial.println("Valeur invalide. Entrez un nombre entre 0 et 255.");
    }
  }
}