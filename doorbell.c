#include <wiringPi.h>
#include "doorbell.h"

#define BUTTON_PIN 4

void doorbellSetup()
{
     pinMode(BUTTON_PIN, INPUT);
     pullUpDnControl(BUTTON_PIN, PUD_UP);
}

int doorbellPressed()
{
     if (digitalRead(BUTTON_PIN) == LOW)
     {
          delay(10);

          if (digitalRead(BUTTON_PIN) == LOW)
          {
               return 1;
          }
     }

     return 0;
}