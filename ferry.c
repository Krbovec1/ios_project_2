#include "proj2.h"

void ferryProcess(int K, int TP) {
    srand(time(NULL) * getpid());//seeds prng
    while (sv->vehiclesRemaining > 0) {
        usleep(rand() % (TP + 1));//simulated travel time
        int port = sv->portNum;
        syncPrint("P: arrived to %d", port);
        for(int i = sv->vehiclesLoaded; i > 0; i--){//unloads vehicles if there are any
            sem_post(unload);
            sem_wait(unloaded);
        }
        sem_wait(mutex);
        sv->spaceLeft = K;//reset ferry space
        sem_post(mutex);
        for(int i = 0; i < (sv->carsWaiting[port] + sv->trucksWaiting[port]); i++){
            sem_wait(mutex);
            if(sv->spaceLeft >= 1 && (sv->carTruckAlteration == 0 || sv->spaceLeft < 3 || sv->trucksWaiting[port] == 0) && sv->carsWaiting[port] >= 1){
                if(port == 0){//load car at port 0
                    sem_post(carCanLoadPort0);
                    sem_wait(loaded);
                    sv->vehiclesLoaded++;
                    sv->spaceLeft--;
                    sv->carTruckAlteration = 1;
                    sv->carsWaiting[port]--;
                }
                else{//load car at port 1
                    sem_post(carCanLoadPort1);
                    sem_wait(loaded);
                    sv->vehiclesLoaded++;
                    sv->spaceLeft--;
                    sv->carTruckAlteration = 1;
                    sv->carsWaiting[port]--;
                }
            }
            if(sv->spaceLeft >= 3 && (sv->carTruckAlteration == 1 || sv->carsWaiting[port] == 0) && sv->trucksWaiting[port] >= 1){
                if(port == 0){//load truck at port 0
                    sem_post(truckCanLoadPort0);
                    sem_wait(loaded);
                    sv->vehiclesLoaded++;
                    sv->spaceLeft = sv->spaceLeft -3;
                    sv->carTruckAlteration = 0;
                    sv->trucksWaiting[port]--;
                }
                else{//load truck at port 1
                    sem_post(truckCanLoadPort1);
                    sem_wait(loaded);
                    sv->vehiclesLoaded++;
                    sv->spaceLeft = sv->spaceLeft -3;
                    sv->carTruckAlteration = 0;
                    sv->trucksWaiting[port]--;
                }
            }//break loop if no more vehicles can board
            if(sv->spaceLeft == 0 || (sv->carsWaiting[port] == 0 && sv->trucksWaiting[port] == 0)){
                sem_post(mutex);
                break;
            }
            sem_post(mutex);
        }

        syncPrint("P: leaving %d", sv->portNum);
        sv->portNum = (sv->portNum + 1) % 2;//change port
    }
    syncPrint("P: finish");
}