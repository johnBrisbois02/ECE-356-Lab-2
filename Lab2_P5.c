#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>



int takeOff(){

    printf("Process with PID %d handling Take Off\nDrone Taking Off\n",getpid());
    sleep(2);
    printf("Take Off Successful\n");
    return 1;

}

int landing(){

    printf("Process with PID %d handling Landing\nLanding Drone\n",getpid());
    sleep(2);
    printf("Landing Successful\n");
    return 1;


}


void main(){

    int status;


    pid_t fork_pid = fork();


    if(fork_pid == 0){
        int take_off = takeOff();
        exit(take_off);
    }
    wait(&status);
    if(WEXITSTATUS(status) == 1){
        int landing_val = landing();
    }else{
        printf("Take Off failed cannot land\n");
        return;
    }
    printf("Drone took off and landed successfully, exiting\n");
    return;

}