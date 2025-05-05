#include "proj2.h"

void truckProcess(int id, int TA) {
    syncPrint("N %d: started", id);
    srand(time(NULL) * getpid());//seed prng
    usleep(rand() % (TA + 1));//simulated travel time
    
    int port = rand() % 2;//choose random port
    syncPrint("N %d: arrived to %d", id, port);
    sem_wait(mutex);
    sv->trucksWaiting[port]++;
    sem_post(mutex);
    if(port == 0)//wait for loading signal
        sem_wait(truckCanLoadPort0);
    else
        sem_wait(truckCanLoadPort1);
    fprintf(file, "%d: N %d: boarding\n",sv->actionNum, id);
    sv->actionNum++;
    sem_post(loaded);

    sem_wait(unload);//wait for unloading signal and then unload
    syncPrint("N %d: leaving in %d", id, ((port + 1) % 2));
    sem_wait(mutex);
    sv->vehiclesLoaded--;
    sv->vehiclesRemaining--;
    sem_post(mutex);
    sem_post(unloaded);
}