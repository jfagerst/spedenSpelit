#include "buttons.h"  
 
volatile unsigned long lastDebounceTime = 0; //debounce aika
volatile unsigned long debounceDelay = 100; //viive 20ms
 
void initButtonsAndButtonInterrupts(void)
{
  for(int i = firstPin;i<=lastPin;i++) {
    pinMode(i,INPUT_PULLUP);  // Arduino pinnit 2-5 INPUT_PULLUP tilaan
  }
  noInterrupts();
  //Käynnistä D-portit
  PCICR |= (1 << PCIE2);
  //Kytke päälle pinnit 2, 3, 4, 5
  PCMSK2 |= (1 << PCINT18) | (1 << PCINT19) | (1 << PCINT20) | (1 << PCINT21);
  interrupts();              
}
 
ISR(PCINT2_vect) {
  unsigned long currentTime = millis();
  if (currentTime - lastDebounceTime > debounceDelay) {
    for(int i = firstPin; i<=lastPin; i++) {   //This loops through pins 2-5 checking if pin states have changed.
      if(digitalRead(i) == LOW) {   //If pin state has changed;
        buttonNumber = i;   //This variable stores the pin number of pressed button.
        break;
        }
      }
  }
}