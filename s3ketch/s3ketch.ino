       // Déclaration des broches utilisées pour les deux LEDs
int ledR = 2;   // LED rouge connectée à la broche 2
int ledV = 4;   // LED verte connectée à la broche 4

// Variables pour stocker les périodes d’allumage/clignotement
unsigned long P1, P2;

// Variables qui gardent en mémoire le dernier instant où chaque LED a changé d’état
unsigned long previousMillis1 = 0, previousMillis2 = 0;

// Fonction qui vérifie si une chaîne contient uniquement des chiffres
// Retourne true si tous les caractères sont numériques, sinon false
bool estNumerique(String s) {
  for (int i = 0; i < s.length(); i++) {
    if (!isDigit(s[i])) return false; // retourne false si un caractère n’est pas un chiffre
  }
  return true; // Tous les caractères sont numériques → vrai
}

// Fonction qui demande à l’utilisateur une valeur valide via le moniteur série
// - nom : le nom de la variable à saisir (ex : "P1")
// - minVal / maxVal : limites autorisées
// Elle vérifie que la saisie est numérique et dans l’intervalle
int lireValeur(String nom, int minVal, int maxVal) {
  String input;
  int valeur = 0;
  bool valide = false;

  while (!valide) { // Tant qu'une valeur valide n’est pas saisie
    Serial.print("Entrez ");
    Serial.print(nom);
    Serial.print(" (entre ");
    Serial.print(minVal);
    Serial.print(" et ");
    Serial.print(maxVal);
    Serial.println(") :");

    // Attendre que l’utilisateur saisisse une valeur dans le moniteur série
    while (!Serial.available());

    // Lire la ligne saisie jusqu’à appui sur Entrée
    input = Serial.readStringUntil('\n');
    input.trim(); // Supprime les espaces et retours à la ligne

    // Vérifie si la saisie est bien numérique
    if (estNumerique(input)) {
      valeur = input.toInt(); // Convertit en entier

      // Vérifie si la valeur est dans la plage autorisée
      if (valeur >= minVal && valeur <= maxVal) {
        valide = true; // Saisie correcte
      } else {
        Serial.println("Valeur hors intervalle, veuillez ressaisir.");
      }
    } else {
      Serial.println("Erreur : saisie non numérique, veuillez ressaisir.");
    }
  }
  return valeur; // Retourne la valeur correcte saisie
}

void setup() {
  Serial.begin(9600); // Démarrage de la communication série à 9600 bauds

  // Configuration des broches des LEDs en sortie
  pinMode(ledR, OUTPUT);
  pinMode(ledV, OUTPUT);

  // Lecture des périodes d’allumage depuis le moniteur série
  P1 = lireValeur("P1", 1000, 9000); // Période LED rouge (entre 1s et 9s)
  P2 = lireValeur("P2", 1000, 9000); // Période LED blanche

  // Affichage des valeurs confirmées
  Serial.println();
  Serial.print("P1 = ");
  Serial.println(P1);
  Serial.print("P2 = ");
  Serial.println(P2);
}

void loop() {
  // Temps actuel en millisecondes depuis le démarrage de la carte
  unsigned long currentMillis = millis();

  //Gestion du clignotement de la LED rouge
  if (currentMillis - previousMillis1 >= P1) { // Si la durée P1 s’est écoulée
    if (digitalRead(ledR) == HIGH)             // Si la LED est allumée
      digitalWrite(ledR, LOW);                 // l’éteindre
    else
      digitalWrite(ledR, HIGH);                // sinon l’allumer
    previousMillis1 = currentMillis;           // Met à jour le dernier temps
  }

  // Gestion du clignotement de la LED verte
  if (currentMillis - previousMillis2 >= P2) { // Même logique pour LED verte
    if (digitalRead(ledV) == HIGH)
      digitalWrite(ledV, LOW);
    else
      digitalWrite(ledV, HIGH);
    previousMillis2 = currentMillis;
  }
}
