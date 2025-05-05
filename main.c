#include "proj2.h"

int main(int argc, char *argv[]){
    if(argc != 6){ // check number of arguments
        fprintf(stderr, "Wrong arguments - usage: ./proj2 N O K TA TP\n");
        exit(1);
    }

    int N, O, K, TA, TP;
    N = atoi(argv[1]);
    O = atoi(argv[2]);
    K = atoi(argv[3]);
    TA = atoi(argv[4]);
    TP = atoi(argv[5]);

    int err = inRange(N, O, K, TA, TP);// check validity of arguments
    if(err == 1){
        exit(1);
    }
    
    file = fopen("proj2.out", "w"); // open file
    if (file == NULL) {
        perror("Error opening output file");
        exit(1);
    }
    start(N, O, K);
    setbuf(file, NULL);//turn of buffering

    pid_t ferryPid = fork();//ferry process creation
    if (ferryPid < 0) {
        perror("Fork failed");
        destroy();
        exit(1);
    } else if (ferryPid == 0) {
        syncPrint("P: started");
        ferryProcess(K, TP);
        exit(0);
    }

    for(int i = 1; i <= N; i++){//truck proccesses creation loop
        pid_t truckpid = fork();
        if (truckpid < 0) {
            perror("Fork failed");
            destroy();
            exit(1);
        }
        else if (truckpid == 0) {
            truckProcess(i, TA);
            exit(0);
        } 
    }

    for(int i = 1; i <= O; i++){//car processes creation loop
        pid_t carpid = fork();
        if (carpid < 0) {
            perror("Fork failed");
            destroy();
            exit(1);
        }
        else if (carpid == 0) {
            carProcess(i, TA);
            exit(0);
        } 
    }

    while(wait(NULL) > 0);
    destroy();
    return 0;
}