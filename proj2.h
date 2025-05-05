#ifndef PROJ2_H
#define PROJ2_H

#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <sys/wait.h>

extern sem_t *mutex;
extern sem_t *loaded;
extern sem_t *unload;
extern sem_t *unloaded;
extern sem_t *carCanLoadPort0;
extern sem_t *carCanLoadPort1;
extern sem_t *truckCanLoadPort0;
extern sem_t *truckCanLoadPort1;
extern FILE* file;

typedef struct {
    int vehiclesLoaded;
    int actionNum;
    int portNum;
    int spaceLeft;
    int carsWaiting[2];
    int trucksWaiting[2];
    int vehiclesRemaining;
    int carTruckAlteration;
} SharedValues;
extern SharedValues *sv;

void ferryProcess(int K, int TP);
void truckProcess(int id, int TA);
void carProcess(int id, int TA);
void syncPrint(const char *format, ...);
void destroy();
void start(int N, int O, int K);
int inRange(int N, int O, int K, int TA, int TP);

#endif //PROJ2_H