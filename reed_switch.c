#include <wiringPi.h>
#include "reed_switch.h"

#define REED_PIN 2

void reedSwitchSetup()
{
     pinMode(REED_PIN, INPUT);
     pullUpDnControl(REED_PIN, PUD_UP);
}

int reedSwitchTripped()
{
     int firstRead;
     int secondRead;

     firstRead = digitalRead(REED_PIN);
     delay(10);
     secondRead = digitalRead(REED_PIN);

     if (firstRead == HIGH && secondRead == HIGH)
     {
          return 1;
     }
     else
     {
          return 0;
     }
}