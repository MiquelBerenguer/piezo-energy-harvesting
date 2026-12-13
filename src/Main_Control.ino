#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 

// Configuració LCD I2C (adreça 0x3F)
LiquidCrystal_I2C lcd(0x3F, 16, 2); 

// Pins de control
const int pinBateria = A0;    // Entrada per llegir el voltatge
const int transistorPin = 2;  // Pin que activa el relé (pila 9V)

// Pins del Semàfor
const int ledVermell = 11; 
const int ledGroc = 12;    
const int ledVerd = 13;    

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2); 
  lcd.backlight(); 
  
  pinMode(transistorPin, OUTPUT);
  pinMode(ledVermell, OUTPUT);
  pinMode(ledGroc, OUTPUT);
  pinMode(ledVerd, OUTPUT);
  
  digitalWrite(transistorPin, LOW); // Comença amb bateria pròpia
}

void loop() {
  // 1. Lectura i càlcul de bateria
  int medida = analogRead(pinBateria);
  float voltaje = (medida * 4.2) / 860.0; // Regla de tres: 4,2 V = 860
  int porcent = ((voltaje * 100) - 320); // Ajust per a la bateria de liti
  if (porcent < 0) porcent = 0;

  // 2. Lògica del Relé (Canvi de xarxa al 40%)
  if (porcent < 40) {
    digitalWrite(transistorPin, HIGH); // Activa pila 9V (Xarxa municipal)
  } else if (porcent > 50) {
    digitalWrite(transistorPin, LOW);  // Torna a bateria piezoelèctrica
  }

  // 3. Cicle del Semàfor (Temps segons memòria del TR)
  // Vermell (10s)
  digitalWrite(ledVermell, HIGH);
  delay(10000); 
  digitalWrite(ledVermell, LOW);
  
  // Àmbar (5s)
  digitalWrite(ledGroc, HIGH);
  delay(5000);
  digitalWrite(ledGroc, LOW);
  
  // Verd (5s)
  digitalWrite(ledVerd, HIGH);
  delay(5000);
  digitalWrite(ledVerd, LOW);
}