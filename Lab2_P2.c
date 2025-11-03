#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0


typedef struct Node{
char* process;
struct Node* next;
struct Node* prev;
int PID;
int IO;



} Node;


Node* createNode(char* pros, int pid, int IO_op){

    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->PID = pid;
    newNode->next = NULL;
    newNode->prev = NULL;
    newNode->IO = IO_op;
    newNode->process = strdup(pros);
    return newNode;
}


void addProcess(Node** head, Node** tail, char* pros, int pid, int IO){

    Node* newNode = createNode(pros,pid,IO);

    

    if (*head == NULL){
        *head = newNode;
        *tail = newNode;
        
    }
    else{
        newNode->prev = *tail;
        (*tail)->next = newNode;
        *tail = newNode;
    }
    
    return;
}

void deleteProcess(Node** target_Node_star,Node** head,Node** tail){

    Node* target_Node = *target_Node_star;

    if(*head == *tail){
        *target_Node_star = NULL;
        *head = NULL;
        *tail = NULL;
    }
    else if (target_Node == *head)
    {
        *head = target_Node->next;
        target_Node->next->prev = NULL; 
    }
    else if (target_Node == *tail)
    {
        *tail = target_Node->prev;
        target_Node->prev->next = NULL;
    }
    else{
        target_Node->next->prev = target_Node->prev;
        target_Node->prev->next = target_Node->next;

    }

    
    free(target_Node->process);
    free(target_Node);

    return;
}


void printProcess(Node* node){

    int pid = node->PID;
    int IO = node->IO;
    char* name = node->process;
    printf("Process Name: %s, Process ID: %d, IO Operations Left: %d\n",name,pid,IO);
    return;
}



void addNode(Node** head, Node** tail){

    int IO = 0;

    char name[64];
    int pid;
    
    printf("Input New Process Name\n");
    scanf("%s",name);
    printf("Inpute New Process ID\n");
    while(scanf("%d",&pid) != 1){
        printf("Invalid PID try again\n");
        printf("Inpute Process ID\n");
        while(getchar() != '\n'){continue;}
    }

    printf("Inpute Number of IO operations the Process will make\n");
    while(scanf("%d",&IO) != 1){
        printf("Invalid entry must be an integer\n");
        printf("Inpute number of IO operations th Process will make\n");
        while(getchar() != '\n'){continue;}
    }
    if (IO < 0)
    {
        IO = 0;
    }
    

    addProcess(head,tail,name,pid,IO);

    return;

}


void deleteNode(Node** running){

    

    if(*running == NULL){
        printf("\nNo Running Process\n");
        return;
    }
    else{
        Node* temp = *running;
        *running = NULL;
        free(temp->process);
        free(temp);
        
        

    }

    return;



    

}





void displayProcessList(Node* cur_node){
    char* temp;
    if(cur_node == NULL){
        printf("    Empty\n");
        return;
    }
    int i = 1;
    
    while(cur_node != NULL){
        printf("Process Position %d: ",i);
        printProcess(cur_node);
        cur_node= cur_node->next;
        i++;
    }
    
    
    return;


}

void readyToRun(Node** running,Node** head_ready,Node** tail_ready){
    
    if(*head_ready == *tail_ready){
        *running = *head_ready;
        *head_ready = NULL;
        *tail_ready = NULL;
        return;
    }

    
    *running = *head_ready;
    *head_ready = (*head_ready)->next;
    (*head_ready)->prev = NULL;
    (*running)->next = NULL;
    (*running)->prev = NULL;

}

void processRun(Node** running,Node** head_io,Node** tail_io){

    if((*running)->IO < 1){

        printf("Running Process Finished and Terminated\n");
        free((*running)->process);
        free(*running);
        *running = NULL;
        return;
        
    }else if(*head_io == NULL){
        (*running)->IO = (*running)->IO - 1;
        *head_io = *running;
        *tail_io = *running;
        *running = NULL;
    }else{
        (*running)->IO = (*running)->IO - 1;
        (*tail_io)->next = *running;
        (*running)->prev = *tail_io;
        *tail_io = *running;
        *running = NULL;

    }
    printf("Running Process is waiting for IO\n");
    return;

}


void executeProcess(Node** running,Node** head_ready,Node** tail_ready,Node** head_io,Node** tail_io){

    if(*head_ready == NULL && *running == NULL){
        printf("No Process to execute\n");
        return;
    }else if(*running == NULL){
        readyToRun(running,head_ready,tail_ready);
    }else{
        processRun(running,head_io,tail_io);
        readyToRun(running,head_ready,tail_ready);
    }
    return;
}


void ioInterupt(Node** head_ready,Node** tail_ready,Node** head_io,Node** tail_io){

    Node* temp = NULL;

    if(*head_io == NULL){
        printf("No waiting Process\n");
        return;
    }else if(*head_io == *tail_io){

        temp = *head_io;
        *head_io = NULL;
        *tail_io = NULL;
    }else{

        temp = *head_io;
        *head_io = (*head_io)->next;
        (*head_io)->prev = NULL;

    }


    if(*head_ready == NULL){
        *head_ready = temp;
        *tail_ready = temp;
        temp->next = NULL;
    }else if(*head_ready == *tail_ready){
        *head_ready = temp;
        temp->next = *tail_ready;
        (*tail_ready)->prev = temp;
    }else{

        (*head_ready)->prev = temp;
        temp->next = *head_ready;
        temp->prev = NULL;
        *head_ready = temp;

    }
    return;

}

void main(){

    Node* head_ready = NULL;
    Node* head_io = NULL;
    Node* running = NULL;

    Node* tail_ready = NULL;
    Node* tail_io = NULL;

    
    int input;
    while(TRUE){
        
        printf("Current State\n");
        printf("---Ready Queue---\n");
        displayProcessList(head_ready);
        printf("---End of Ready Queue---\n");

        printf("---IO wait Queue---\n");
        displayProcessList(head_io);
        printf("---End of IO wait Queue---\n");

        printf("---Running Process---\n");
        if(running == NULL){
            printf("    Empty\n");
        }else{
            printProcess(running);
        }
        printf("-------------------\n");

        printf("Commands\nExecute Process: 1\nAdd Process: 2\nForce Terminate: 3\nIO interupt: 4\nExit: 5\n");

        if(scanf("%d", &input) != 1){
            printf("Invalid Input try again\n");

            while(getchar() != '\n'){
                continue;
            }
        }

        switch(input){
            
            case 1:

                executeProcess(&running,&head_ready,&tail_ready,&head_io,&tail_io);
                
                break;

            case 2:
                addNode(&head_ready,&tail_ready);
                break;

            case 3:
                if(running == NULL){
                    printf("No running process\n");
                }else{
                    free(running->process);
                    free(running);
                    running = NULL;
                    printf("Current Process terminated\n");
                }
                break;

            case 4:
                
                ioInterupt(&head_ready,&tail_ready,&head_io,&tail_io);
                break;

            case 5:
                return;
            default:
                printf("Invalid Input\n");
        }
    }
return;
}