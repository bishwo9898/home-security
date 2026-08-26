#include <wiringPi.h>
#include "remote.h"

#define IR_PIN 0

volatile int remotePressed = 0;

void remoteISR(void)
{
     remotePressed = 1;
}

void remoteSetup()
{
     pinMode(IR_PIN, INPUT);
     pullUpDnControl(IR_PIN, PUD_UP);
     wiringPiISR(IR_PIN, INT_EDGE_FALLING, &remoteISR);
}

int remoteWasPressed()
{
     if (remotePressed == 1)
     {
          remotePressed = 0;
          return 1;
     }

     return 0;
}