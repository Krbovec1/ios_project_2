#include "proj2.h"

sem_t *mutex;
sem_t *loaded;
sem_t *unload;
sem_t *unloaded;
sem_t *carCanLoadPort0;
sem_t *carCanLoadPort1;
sem_t *truckCanLoadPort0;
sem_t *truckCanLoadPort1;
FILE* file;
SharedValues *sv;

int inRange(int N, int O, int K, int TA, int TP){
    if(N >= 10000){
        fprintf(stderr, "Wrong arguments - value of N out of bounds (N<10000)\n");
        return 1;
    }
    else if(O >= 10000){
        fprintf(stderr, "Wrong arguments - value of O out of bounds (0<10000)\n");
        return 1;
    }
    else if(K > 100 || K < 3){
        fprintf(stderr, "Wrong arguments - value of K out of bounds (3<=K<=100)\n");
        return 1;
    }
    else if(TA > 10000 || TA < 0){
        fprintf(stderr, "Wrong arguments - value of TA out of bounds (0<=TA<=10000)\n");
        return 1;
    }
    else if(TP > 1000 || TP < 0){
        fprintf(stderr, "Wrong arguments - value of TP out of bounds (0<=TP<=1000)\n");
        return 1;
    }
    return 0;
}

void start(int N, int O, int K){ // initializes semaphores, creates shared memory for them and sharedValues struct, sets values accordingly
    mutex = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(mutex, 1, 1);
    
    loaded = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(loaded, 1, 0);
    
    unload = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(unload, 1, 0);

    unloaded = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(unloaded, 1, 0);

    carCanLoadPort0 = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(carCanLoadPort0, 1, 0);

    carCanLoadPort1 = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(carCanLoadPort1, 1, 0);

    truckCanLoadPort0 = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(truckCanLoadPort0, 1, 0);

    truckCanLoadPort1 = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(truckCanLoadPort1, 1, 0);

    sv = mmap(NULL, sizeof(SharedValues), PROT_READ | PROT_WRITE, 
    MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    memset(sv, 0, sizeof(SharedValues));//set everything to 0
    sv->actionNum = 1; //starting on action 1
    sv->spaceLeft = K;
    sv->vehiclesRemaining = N + O;
}

void destroy(){ //destroys semaphores, shared memory and closes file
    sem_destroy(mutex);
    munmap(mutex, sizeof(sem_t));
    
    sem_destroy(loaded);
    munmap(loaded, sizeof(sem_t));
    
    sem_destroy(unload);
    munmap(unload, sizeof(sem_t));

    sem_destroy(unloaded);
    munmap(unloaded, sizeof(sem_t));

    sem_destroy(carCanLoadPort0);
    munmap(carCanLoadPort0, sizeof(sem_t));

    sem_destroy(carCanLoadPort1);
    munmap(carCanLoadPort1, sizeof(sem_t));

    sem_destroy(truckCanLoadPort0);
    munmap(truckCanLoadPort0, sizeof(sem_t));

    sem_destroy(truckCanLoadPort1);
    munmap(truckCanLoadPort1, sizeof(sem_t));

    munmap(sv, sizeof(SharedValues));
    
    if (file != NULL) {
        fclose(file);
    }
}

void syncPrint(const char *format, ...){ //prints to output file and handles semaphores
    sem_wait(mutex);//wait for semaphore
    va_list args;
    va_start(args, format);
    fprintf(file, "%d: ", sv->actionNum);
    vfprintf(file, format, args);
    sv->actionNum++; //increment action number 
    fprintf(file, "\n");
    va_end(args);
    sem_post(mutex);//post semaphore
 }