#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>





void main(){

    int status;
    int shared_data = 10;

    printf("PARENT: I am the parent process!\n");
    printf("PARENT: Here's my PID: %d\n", getpid());

    pid_t child_pid = fork();

    if(child_pid < 0){
        printf("Fork error\n");
        return;
    }


    if(child_pid > 0){
        
        
        printf("Parent: my copy of childpid is: %d\n",child_pid);
        printf("Parent: I will now wait for my child to exit\n\n");
        wait(&status);
        printf("Parent: childs exit code is %d\n",WEXITSTATUS(status));
        printf("Parent: Shared Data = %d\n",shared_data);
        printf("Parent: Goodbye\n");

    }else{

        printf("Child: I am the Child\n");
        printf("Child: My pid is %d\n",getpid());
        printf("Child: my parents pid is %d\n",getppid());
        printf("Child: SharedData = %d\n",shared_data);
        shared_data = 20;
        printf("Child: Changed SharedData to %d\n",shared_data);
        printf("Child: Creating a grandchild\n\n");

        child_pid = fork();

        if(child_pid < 0){
            printf("Fork error\n");
            return;
        }else if(child_pid > 0){
            wait(&status);
            exit(45);
        }else{
            printf("GrandChild: Heres my PID %d\nGrandChild: My parents PID is %d\n",getpid(),getppid());
            printf("GrandChild: Sleeping for 2 seconds\n\n");
            sleep(2);
            exit(0);
        }
        
    }

    
    return;


}