#include "proj2.h"

void carProcess(int id, int TA) {
    syncPrint("O %d: started", id);
    srand(time(NULL) * getpid());//seed prng
    usleep(rand() % (TA + 1));//simulated travel time
    
    int port = rand() % 2;//choose random port
    syncPrint("O %d: arrived to %d", id, port);
    sem_wait(mutex);
    sv->carsWaiting[port]++;
    sem_post(mutex);
    if(port == 0)//wait for loading signaĺ
        sem_wait(carCanLoadPort0);
    else
        sem_wait(carCanLoadPort1);
    fprintf(file, "%d: O %d: boarding\n",sv->actionNum, id);
    sv->actionNum++;
    sem_post(loaded);

    sem_wait(unload);//wait for unloading signal and then unload
    syncPrint("O %d: leaving in %d", id, ((port + 1) % 2));
    sem_wait(mutex);
    sv->vehiclesLoaded--;
    sv->vehiclesRemaining--;
    sem_post(mutex);
    sem_post(unloaded);
}