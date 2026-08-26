#include <wiringPi.h>
#include <softTone.h>
#include "buzzer.h"
#define BUZZER_PIN 1

#define CM1 262
#define CM5 393

int buzzerReady = 0;

int buzzerSetup()
{
     if (softToneCreate(BUZZER_PIN) == -1)
     {
          buzzerReady = 0;
          return -1;
     }

     buzzerReady = 1;
     return 0;
}

void buzzerOn()
{
     static int count = 0;

     if (buzzerReady == 1)
     {
          /* Each call flips to the other note and the main loop creates the siren pattern. */
          if (count == 0)
          {
               softToneWrite(BUZZER_PIN, CM1);
               count = 1;
          }
          else
          {
               softToneWrite(BUZZER_PIN, CM5);
               count = 0;
          }
     }
}

void buzzerOff()
{
     if (buzzerReady == 1)
     {
          softToneWrite(BUZZER_PIN, 0);
     }
}
