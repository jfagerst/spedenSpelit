#include "leds.h"
 
void initializeLeds()
{
  for(int i=0; i<4; i++) {
      pinMode(ledPinnit[i],OUTPUT);                   //määritellään käytetyt pinnit
    }
}
 
void setLed(int ledNumber, bool state)
{
  int ledPin = ledPinnit[ledNumber];                  //määritellään pinni taulukon avulla
 
  digitalWrite(ledPin, state ? HIGH : LOW);           //asetetaan led-tila: if state=true - led palaa, else state=false - led sammuu
  delay(100);
}
 
 
void clearAllLeds()
{
  for(int i=0; i<4; i++)
    {
      digitalWrite(ledPinnit[i],LOW);  //sammuttaa kaikki ledit
      delay(200);                 
    }
}
 
void setAllLeds()
{
  for(int i=0; i<4; i++)
  {
    digitalWrite(ledPinnit[i],HIGH);                  //sytyttää kaikki ledit
  }
}
 
void show1()     // näyttää luvut 0-15 binäärilukuina ledien avulla
{
  for (int i = 0; i < 16; i++)  
  {
    // Tarkistetaan, onko nappia painettu
    if (buttonNumber >= 2 && buttonNumber < 6) {
      // Keskeytetään funktion suoritus ja palataan pääohjelmaan
      clearAllLeds();
      return;
    }
 
    // Sytytetään ledit binääriluvun mukaan
    digitalWrite(A2, bitRead(i, 0));  // Vähiten merkitsevä bitti (LSB)
    digitalWrite(A3, bitRead(i, 1));        
    digitalWrite(A4, bitRead(i, 2));        
    digitalWrite(A5, bitRead(i, 3));  // Eniten merkitsevä bitti (MSB)
 
    delay(500);  // Käytetään viivettä, mutta voidaan keskeyttää ennen seuraavaa sykliä
  }
}
 
void show2(int rounds) //sytyttää ledejä kiihtyvällä tahdilla. ensin 3, toiseksi 2, kolmanneksi 1, neljänneksi 0. Kun kaikki palaa, ne sammutetaan ja uusi kierros alkaa
{
  static int laskuri = 0;            // alustetaan laskuri
  float viive = 400;
  while (laskuri<rounds)           //toistetaan niin monta kertaa kuin parametrina annettu rounds
  {
    if(buttonNumber >= 2 && buttonNumber < 6)   {
      clearAllLeds();
      rounds=0;
      laskuri=0;
      return;
    }                  
     
    for(int i = 0; i<4; i++) {
      digitalWrite(ledPinnit[i],HIGH);
      delay(viive);
    }
 
    for(int i = 0; i<4; i++){
      digitalWrite(ledPinnit[i],LOW);      //sammuttaa ledit kierroksen päätteeksi
      delay(viive);
    }
 
    laskuri++;                    // laskurin arvo kasvaa jokaisen kierroksen jälkeen niin kauan, kun laskuri<rounds
    viive/=1.5;
  }
  rounds=0;
  laskuri=0;
}