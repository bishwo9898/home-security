#include <stdio.h>
#include <signal.h>
#include <pthread.h>
#include <wiringPi.h>

#include "lcd_i2c.h"
#include "reed_switch.h"
#include "buzzer.h"
#include "camera.h"
#include "remote.h"
#include "doorbell.h"

typedef enum
{
    DISARMED,
    ARMED,
    TRIGGERED
} SystemState;

volatile SystemState state = DISARMED;
volatile int running = 1;

/* These are shared with the signal handler and worker threads */
const char *getStateText()
{
    if (state == DISARMED)
    {
        return "DISARMED";
    }
    else if (state == ARMED)
    {
        return "ARMED";
    }
    else
    {
        return "TRIGGERED";
    }
}

void stopProgram(int signalNumber)
{
    (void)signalNumber;
    running = 0;
}

void printStatus()
{
    printf("Status: %s\n", getStateText());
}

void handleRemote()
{
    if (state == DISARMED)
    {
        state = ARMED;
    }
    else if (state == ARMED)
    {
        state = DISARMED;
    }
    else
    {
        state = DISARMED;
        buzzerOff();
    }

    printStatus();
}

void handleDoorSensor()
{
    if (state == ARMED)
    {
        state = TRIGGERED;
        printStatus();
        startPhoto("alarm");
    }
}

void handleDoorbell()
{
    startPhoto("doorbell");
}

void *sensorThread(void *arg)
{
    int sensorOpen;
    int oldSensorOpen;

    (void)arg;

    sensorOpen = 0;
    oldSensorOpen = 0;

    while (running == 1)
    {
        sensorOpen = reedSwitchTripped();

        if (sensorOpen == 1 && oldSensorOpen == 0)
        {
            handleDoorSensor();
        }

        oldSensorOpen = sensorOpen;

        delay(50);
    }

    return NULL;
}

void *doorbellThread(void *arg)
{
    int buttonNow;
    int buttonBefore;

    (void)arg;

    buttonNow = 0;
    buttonBefore = 0;

    while (running == 1)
    {
        buttonNow = doorbellPressed();

        if (buttonNow == 1 && buttonBefore == 0)
        {
            handleDoorbell();
        }

        buttonBefore = buttonNow;

        delay(50);
    }

    return NULL;
}

int main()
{
    pthread_t sensorThreadId;
    pthread_t doorbellThreadId;

    signal(SIGINT, stopProgram);

    wiringPiSetup();

    lcd_init(0x27);
    lcd_clear();

    remoteSetup();
    reedSwitchSetup();
    doorbellSetup();
    buzzerSetup();

    buzzerOff();

    pthread_create(&sensorThreadId, NULL, sensorThread, NULL);
    pthread_create(&doorbellThreadId, NULL, doorbellThread, NULL);

    printStatus();

    while (running == 1)
    {
        if (remoteWasPressed() == 1)
        {
            handleRemote();
            delay(500);
        }

        if (state == TRIGGERED)
        {
            buzzerOn();
        }
        else
        {
            buzzerOff();
        }

        lcd_update_status(getStateText());

        delay(200);
    }

    pthread_join(sensorThreadId, NULL);
    pthread_join(doorbellThreadId, NULL);

    buzzerOff();
    lcd_clear();
    lcd_close();

    printf("System stopped.\n");

    return 0;
}
