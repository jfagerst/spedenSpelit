//WOKWI

#include "display.h"
#include "buttons.h"
#include "leds.h"
#include "SpedenSpelit.h"
 
// Use these 2 volatile variables for communicating between loop() function and interrupt handlers
volatile int buttonNumber = -1;           // for buttons interrupt handlerinterrupts
volatile bool newTimerInterrupt = false;  // for timer interrupt handler
 
volatile int taulukonIndex = 0;           //Indeksi on arvottujen lukujen tallettamista varten
volatile int taulukonIndexLuettu = 0;     //Indeksi on nappien vertaamista varten
volatile bool alkuTeksti = true;
volatile int oikeatPainallukset = 0;      //7-segmenttinäytön luku
volatile int randomNumber = 7;            //Arvotut luvut
volatile int randomNumbers[100] = {};     //Arvottujen lukujen taulukko
volatile int highScore = 0;  
volatile int timerCount = 0;              //Kierroslaskin keskeytyspalvelijaan
volatile bool peliPaalla = false;         //"Onko peli käynnissä" -muuttuja
volatile unsigned long viimeisimmanPainalluksenAika = 0;  //Viimeisen painalluksen aika
volatile unsigned long nykyHetki = 0;     //Nykyhetken aika
volatile int rounds = 0;                  //Kierroslaskuri näytöille 
 
//Muuttumattomat muuttujat
const int piezoPin = 7;                    // Piezon pinni
const int correctTone = 1000;             //Oikean vastauksen ääni (1000 Hz)
const int wrongTone = 400;                //Väärän vastauksen ääni (400 Hz)
const long aikaRaja = 5000;               //5 sekuntia
 
void setup()
{
  //Kutsutaan aliohjelmia
  initializeDisplay();
  initializeLeds();  
  initButtonsAndButtonInterrupts();
  initializeTimer();
  Serial.begin(9600);
}
 
void loop()
{
  //Tila, kun peli ei ole päällä. Alussa ennen ensimmäistä peliä sekä pelien välissä
  while(peliPaalla == false) {  
    //Tulosta aloitusteksti pelaajalle, kun se on ladattu Arduinoon
    if(alkuTeksti){
      Serial.println("Spedenspeli");
      Serial.println("\nTervetuloa pelaamaan!");
      Serial.println("Paina haluamaasi painiketta aloittaaksesi pelin");
      alkuTeksti = false;
    }
 
    //Tervetulon ja väliajan ledinäytös
    show1();
 
    //Lopetusehto while-loopille
    if(buttonNumber >= 2 && buttonNumber < 6) {
      //Viive jotta pelajaa kerkee orientoitua pelin aloitukseen
      delay(100);
      break;
    }
  }
 
  if(buttonNumber>=0){
    //Pelin aloitustila, peli alkaa mitä tahansa painiketta painamalla
    if(buttonNumber != -1 && peliPaalla == false){
      Serial.println("\n---Peli alkaa---");
      startTheGame();
      buttonNumber = -1;
     
    //Pelitila
    } else if (buttonNumber >= 2 && buttonNumber < 6) { 
      delay(150);
      checkGame(buttonNumber);
    } 

    //Otetaan talteen viimeisimmän painalluksen aika
    viimeisimmanPainalluksenAika = millis();    
  }
 
  if(newTimerInterrupt == true)
  {
    //Arvo lukuja 0-3 väliltä
    randomNumber = random(0, 4);
    
    //Sammutetaan ledit, jotta nähdään mikä ledeistä syttyy
    clearAllLeds();
 
    //Sytytetään arvottua numeroa vastaava ledi
    setLed(randomNumber, true);  
    
    //Lisätään luku kaksi, jotta alkaa samasta luvusta kuin napit
    randomNumber = randomNumber + 2;
 
    //Tekoäly ehdotti ringbufferia taulukon ylivuodon estämiseksi. Tässä on ryhmän muunnelma siitä.
    if(taulukonIndex < 99){
      //Lisätään sytetyt ledin tiedot taulukkoon ja siirretään taulukon indeksiä eteenpäin
      randomNumbers[taulukonIndex] = randomNumber;
      taulukonIndex++;  
    } else{
      taulukonIndex = 0;
      randomNumbers[taulukonIndex] = randomNumber;
    }  
 
    //Muutetaan falseksi, jotta seuraava luku arvotaan vasta keskeytyksen tultua
    newTimerInterrupt = false;  
 
    //Kun keskytyksiä on tullut 10 kertaa peli ollessa käynnissä, lisätään nopeutta
    if (timerCount % 10 == 0 && peliPaalla == true && timerCount != 0) {
      Serial.println("\n---Pelin haastavuutta lisättiin---\n");
    }
  }
 
  //Tutkikaan onko pelaaja painanut nappia liian hitaasti
  //Haetaan nykyhetken aika millis-funktiolla
  nykyHetki = millis();
  //Jos kesto on vähintään 5 sekuntia, lopetetaan peli liian hitaan vastauksen takia
  if(nykyHetki - viimeisimmanPainalluksenAika >= aikaRaja){
    Serial.println("--Vastasit liian hitaasti---");
    stopTheGame();
  }
}
 
void initializeTimer(void)
{
  noInterrupts();
  //Nollataan rekisterit
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0; //laskentarekisteri
 
  //Alustetaan ajastin
  TCCR1B |= (1 << WGM12) | (1 << CS12) | (1 << CS10); //CTC
  OCR1A = 15624; // 1 keskeytys per sekunti                  
  TIMSK1 |= (1 << OCIE1A);
 
  //Käynnistetään keskeytykset
  interrupts();  
}
 
ISR(TIMER1_COMPA_vect)
{
  //Lisätään kierroslaskimeen
  timerCount++;  
  //Käynnistetään tauolta lukujen arvonta. Tarkoituksena, että luku arvotaan kun keskeytys on tullut.
  newTimerInterrupt = true;            
 
  noInterrupts();
  //Nostetaan ajastimen nopeutta pelin ollessa käynnissä, kun 10 kierrosta on mennyt
  if (timerCount % 10 == 0 && peliPaalla == true) {
    OCR1A = OCR1A * 0.9; // nosta nopeutta 10%
  }
  interrupts();
}
 
void checkGame(int nbrOfButtonPush)
{
  //Tarkistetaan painikkeen painallaus
 
  //Pelaaja painoi oikein
  if (nbrOfButtonPush == randomNumbers[taulukonIndexLuettu]) {
    Serial.print("-->Painoit oikein painiketta ");
    Serial.println(nbrOfButtonPush);
    Serial.println("Sait yhden pisteen!");
   
    // Oikean painalluksen ääni
    tone(piezoPin, correctTone, 200); //tone(pinnin numero, hertsit, äänen kesto ms)
 
    //Annetaan pelaajalle piste
    if(oikeatPainallukset < 99){
      oikeatPainallukset++;
    } else {
      oikeatPainallukset = 0;
    } 
   
    //Päivitä 7-segmenttinäytössä olevaan luku
    showValues(oikeatPainallukset);
 
    //Nollataan tieto, siitä mikä painike painettiin
    buttonNumber = -1;

    if(taulukonIndexLuettu < 99){
      taulukonIndexLuettu++;  
    } else{
      taulukonIndex = 0;
    }
 
  //Pelajaa painoi väärin
  } else {
    //Väärän painalluksen ääni
    tone(piezoPin, wrongTone, 500);
    //Kerrotaan pelaajalle väärin painalluksesta
    Serial.print("-->Painoit väärää painiketta ");
    Serial.print(buttonNumber);
    Serial.print(" ja sinun olisi pitänyt painaa painiketta ");
    Serial.println(randomNumbers[taulukonIndexLuettu]);
 
    //Lopetetaan peli
    stopTheGame();
  }
}
 
 
void initializeGame()
{
  //Alustetaan tarvittavat arvot ja/tai nollataan arvot
  buttonNumber = -1;
  taulukonIndex = 0;
  taulukonIndexLuettu = 0;
  oikeatPainallukset = 0;
  randomNumber = 7;
  timerCount = 0;
  newTimerInterrupt = true;
  peliPaalla = true;
  viimeisimmanPainalluksenAika = 0;
  nykyHetki = 0;
  rounds = 0;
 
  //Alustetaan satunnaislukugeneraattori, jotta se lähtee eri luvuista liikkeelle
  randomSeed(analogRead(A0));
 
  //Sammutetaan ledit
  clearAllLeds();
 
  //Laitetaan nollat näyttöihin
  showValues(oikeatPainallukset);
}
 
void startTheGame()
{
  initializeGame();
 
  //Ääni pelin aloitukselle
  tone(piezoPin, 1500, 300);
}
 
void stopTheGame() {
  //Nollataan arvoja ja lopetaan peli
  newTimerInterrupt = false;
  peliPaalla = false;
  buttonNumber = -1;
 
  // Pelin lopetusääni
  tone(piezoPin, wrongTone, 500);
  Serial.println("\n---Peli loppui---");
 
  //Sammutetaan ledit
  clearAllLeds();

  //Viluta tulosta 7-segmenttinäytössä for-loopin kierrosmäärän mukaan
  for (int i = 0; i<=4; i++){
    showValues(oikeatPainallukset);
    delay(400);
    showEmpty();  
    delay(400);
  }
 
  //Lopun ledinäytös
  show2(oikeatPainallukset);

  //Kutsutaan ennätyspisteet-aliohjelmaa
  showHighScore();
 
  //jos show2 keskeytetään nappia painamalla, nollataan painallus tässä, jotta peli ei heti ala alusta huippupisteruudun jälkeen
  buttonNumber = -1;
 
  //Tyhjennetään näyttö
  showEmpty();
 
  Serial.println("\nHaluatko aloittaa uuden pelin? Paina haluaamaasi pelin painiketta");
}
 
void showHighScore()
{
  //Näytä high score
 
  //Uusi ennätys
  if (highScore < oikeatPainallukset) {
    //Kerro käyttäjälle hänen tehneen ennätyksen ja kerro hänen pisteensä
    Serial.println("Teit ennätyksen!");
    Serial.print("Sinun pisteesi ");
    Serial.println(oikeatPainallukset);
 
    //Näytä 7-segmenttinäytössä tulos
    showValues(oikeatPainallukset);
 
    //Päivitetään ennätys
    highScore = oikeatPainallukset;
 
  //Ei uutta ennätystä
  } else {
    //Näytetään pelaajan pisteet
    Serial.print("Sinun pisteesi ");
    Serial.println(oikeatPainallukset);
 
    //Näytetään huippupisteet
    Serial.print("Pelin ennätys ");
    Serial.println(highScore);
    showValues(highScore);
  }
  delay(2000);
}
 