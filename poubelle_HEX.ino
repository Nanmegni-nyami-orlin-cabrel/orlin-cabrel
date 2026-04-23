#include <Servo.h>

// Définition des broches
const int trigPin = 2;
const int echoPin = 3;
const int servoPin = 7;
const int potPin = A0;

Servo monServo;

// Variables
long duree;
int distance;
int distanceSeuil;

void setup() {
  pinMode(trigPin, OUTPUT); // Le Trig émet des ondes
  pinMode(echoPin, INPUT);  // L'Echo reçoit les ondes
  monServo.attach(servoPin);
  
  monServo.write(0); // Fermer la poubelle au démarrage
  Serial.begin(9600);
}

void loop() {
  // 1. Lire le potentiomètre pour ajuster la sensibilité (entre 5cm et 50cm)k
  
  int valeurPot = analogRead(potPin);
  distanceSeuil = map(valeurPot, 0, 1023, 5, 50);

  // 2. Mesurer la distance avec le HC-SR04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duree = pulseIn(echoPin, HIGH);
  distance = duree * 0.034 / 2; // Calcul de la distance en cm

  // 3. Logique d'ouverture
  if (distance > 0 && distance < distanceSeuil) {
    monServo.write(90);  // Ouvre le couvercle (90 degrés)
    delay(3000);         // Reste ouvert 3 secondes
  } else {
    monServo.write(0);   // Ferme le couvercle
  }

  delay(100); // Petite pause pour la stabilité
}