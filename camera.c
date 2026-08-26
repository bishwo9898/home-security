#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "camera.h"

#define PHOTO_PATH "/home/bishwo9898/html/webpage.jpg"

int cameraBusy = 0;

void *takePhotoThread(void *arg)
{
     char *reason;
     int result;

     reason = (char *)arg;

     printf("Taking picture...\n");

     result = system("rpicam-still -n -t 1000 -o /home/bishwo9898/html/webpage.jpg");

     if (result == 0)
     {
          system("chmod 644 /home/bishwo9898/html/webpage.jpg");

          if (strcmp(reason, "doorbell") == 0)
          {
               printf("Doorbell picture taken.\n");
          }
          else if (strcmp(reason, "alarm") == 0)
          {
               printf("Alarm picture taken.\n");
          }
          else
          {
               printf("Picture taken.\n");
          }
     }
     else
     {
          printf("Picture failed.\n");
     }

     cameraBusy = 0;

     return NULL;
}

void startPhoto(char reason[])
{
     pthread_t photoThread;

     if (cameraBusy == 0)
     {
          cameraBusy = 1;

          if (pthread_create(&photoThread, NULL, takePhotoThread, reason) == 0)
          {
               pthread_detach(photoThread);
          }
          else
          {
               cameraBusy = 0;
               printf("Camera thread failed.\n");
          }
     }
     else
     {
          printf("Camera is busy. Picture skipped.\n");
     }
}