#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>


int collatzFunction(int value){
    printf("Starting Value of %d\n",value);
    int i = 0;
    while(value > 1){

        if(value % 2 == 0){
            value = value/2;
        }else{
            value = (value*3) + 1;
        }
        i++;
        printf("After iteration %d the value is now %d\n",i,value);

    }
    return value;

}

void main(){
    int status;
    int input = -1;
    printf("Collatz Conjecture, Please input a integer to start\n");

    while(scanf("%d", &input) != 1 || input < 1){
        printf("Invalid Input try again\n");

        while(getchar() != '\n'){
            continue;
        }
    }

    pid_t fork_pid = fork();

    if (fork_pid < 0){
        printf("Fork error");
    }else if(fork_pid == 0){
        int final = collatzFunction(input);
        exit(final);
    }
    wait(&status);
    printf("Finished with final value %d\n",WEXITSTATUS(status));
    return;
}