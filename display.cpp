#include "display.h"
 
//Taulukot numeroille ilman pistettä ja pisteellä
volatile uint8_t lista[10] = {0b00111111, 0b00000110, 0b01011011, 0b01001111, 0b01100110, 0b01101101, 0b01111101, 0b00000111, 0b01111111, 0b01101111};
volatile uint8_t listaP[10] = {0b10111111, 0b10000110, 0b11011011, 0b11001111, 0b11100110, 0b11101101, 0b11111101, 0b10000111, 0b11111111, 0b11101111};
 
void initializeDisplay(void)
{
  //Alustetaan pinnit
  pinMode(12, OUTPUT);  //srclr-pinni, kytketty siirtorekisteriin paikkaan 10
  pinMode(11, OUTPUT);  //srclk-pinni, kytketty siirtorekisteriin paikkaan 11 KELLO
  pinMode(10, OUTPUT);  //rclk-pinni, kytketty siirtorekisteriin paikkaan 12 LATCH
  pinMode(9, OUTPUT);   //oe-pinni, kytketty siirtorekisteriin paikkaan 13
  pinMode(8, OUTPUT);   //ser-pinni, kytketty siirtorekisteriin paikkaan 14 DATA
  digitalWrite(12, HIGH); //srclr-pinni asetetaan HIGH-asentoon
  digitalWrite(9, LOW); //oe-pinni asetetaan LOW-asentoon
}
 
void writeByte(uint8_t bits,bool last) //Lähteenä oli Arduinon oma language referencestä funktiot ja shiftOut()
{
  //Kierrosten luku määrä <= 99 --> molemmissa pisteetön luku
  if (rounds <= 99){
    //Asetetaan latch arvoon LOW tiedonsiirron ajaksi
    digitalWrite(10, LOW);  
    //Siirrä data
    shiftOut(8, 11, MSBFIRST, lista[bits]);  //shiftOut(datapinni, kellopinni, bittien järjestys, numero);
    //Jos last == true --> näyttöihin uusi luku
    if(last){
      //Nostetaan latch arvoon HIGH tiedonsiirron lopettamiseksi
      digitalWrite(10, HIGH);  
      rounds++; //Lisätään kierroksia
    }
  //Kierrosten luku määrä 100-199 --> vasemmalla pisteetön luku ja oikealla pisteellinen luku
  } else if (rounds <= 199 && rounds >= 100){
    if(!last){
      digitalWrite(10, LOW);
      shiftOut(8, 11, MSBFIRST, listaP[bits]);  //Pisteellinen luku, kirjoitetaan mutta ei näytetä heti
      if(last){
        digitalWrite(10, HIGH);  
      }
    } else {
      digitalWrite(10, LOW);  
      shiftOut(8, 11, MSBFIRST, lista[bits]); //Pisteetön luku
      if(last){
        digitalWrite(10, HIGH);  
        rounds++;
      }
    }
  //Kierrosten luku määrä >=199 --> molemmissa pisteellinen luku
  } else if (rounds > 199){
    digitalWrite(10, LOW);  
    shiftOut(8, 11, MSBFIRST, listaP[bits]);  //Pisteellinen luku
    if(last){
      digitalWrite(10, HIGH);
      rounds++;
      Serial.println(rounds);
    }
    if (rounds >= 300){
      //Nollataan kierrokset
      rounds = 0;
    }
  }
}
 
void writeHighAndLowNumber(uint8_t tens,uint8_t ones)
{
  //Kutsutaan aliohjelmaa näyttääkseen numerot
  writeByte(ones, false);
  writeByte(tens, true);
}
 
void showValues(int number)
{
  //Erotellaan ykköset jakojäännöksellä
  uint8_t ones = number % 10;
 
  //Erotellaan kymmenet jakamalla
  uint8_t tens = number / 10;
 
  //Kutsu aliohjelmaa kirjoittaakseen näytölle
  writeHighAndLowNumber(tens, ones);
}
 
void showEmpty(){
  //Sammutetaan näytön kaikki ledit
  digitalWrite(10, LOW);
 
  //Asetetaan kaikkien ledien arvoksi nolla
  shiftOut(8, 11, MSBFIRST, 0b00000000);  
  shiftOut(8, 11, MSBFIRST, 0b00000000);
 
  digitalWrite(10, HIGH);  
}