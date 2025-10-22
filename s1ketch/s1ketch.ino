// Déclaration de la broche de la LED
int led = 2;      

// Variable pour stocker le caractère reçu du PC
char octet_rx = 0;  

void setup() {
  // Initialisation de la communication série à 9600 bauds
  Serial.begin(9600);     

  // Configuration de la broche 9 en sortie (pour la LED)
  pinMode(led, OUTPUT);   
}

void loop() {
  // Vérifie si au moins un octet a été reçu sur le port série
  if (Serial.available() > 0) {
    // Lecture d’un octet envoyé depuis le PC (Moniteur Série)
    octet_rx = Serial.read();  

    // Petite pause pour la stabilité de la communication
    delay(500);               

    // Si le caractère reçu est 'a', on allume la LED
    if (octet_rx == 'a') {
      digitalWrite(led, HIGH);           // LED ON
      Serial.println("LED allumee");     // Message envoyé au PC
    }

    // Si le caractère reçu est 'e', on éteint la LED
    if (octet_rx == 'e') {
      digitalWrite(led, LOW);            // LED OFF
      Serial.println("LED eteinte");     // Message envoyé au PC
    }
  }
}