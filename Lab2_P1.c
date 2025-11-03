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


} Node;


Node* createNode(char* pros, int pid){

    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->PID = pid;
    newNode->next = NULL;
    newNode->prev = NULL;
    newNode->process = strdup(pros);
    return newNode;
}


Node* addProcess(Node** head, Node** tail, char* pros, int pid, Node** cur_node_star, int add_tail ){

    Node* newNode = createNode(pros,pid);

    Node* cur_node = *cur_node_star;

    if (*head == NULL){
        *head = newNode;
        *tail = newNode;
        
    }
    else if(add_tail){
        newNode->prev = *tail;
        (*tail)->next = newNode;
        *tail = newNode;
    }
    
    else if(cur_node->prev == NULL){
        newNode->next = cur_node;
        cur_node->prev = newNode;
        *head = newNode;
        
    }
    else{
        newNode->next = cur_node;
        newNode->prev = cur_node->prev;
        cur_node->prev = newNode;
    }
    return newNode;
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
    char* name = node->process;
    printf("Process Name: %s\nProcess ID: %d\n",name,pid);
    return;
}

Node* findProcessPID(Node* cur_node, int pid){

    
    while(cur_node->PID != pid){
        
        if (cur_node->next == NULL){
            return NULL;
        }

        cur_node = cur_node->next;
    }

    return cur_node;
}

Node* findProcessName(Node* cur_node, char* name){

    while(strcmp(cur_node->process,name) != 0){

        if (cur_node->next == NULL){
            return NULL;
        }
        cur_node = cur_node->next;
    }
    

    return cur_node;
}





void addNode(Node** head, Node** tail, Node** cur_node){

    int input = 0;

    char name[64];
    int pid;
    

    while(TRUE){
       
        printf("Current Process\n");
        if(*cur_node == NULL){
            printf("No Processes\n");
        }else{
            printProcess(*cur_node);
        }
        printf("Where to add\nBefore Current Node: 1\nAfter Current Node:2\nBeginning: 3\nEnd: 4\nBack to Main Menu: 5\n");

        while(scanf("%d", &input) != 1){
            printf("Invalid Option Try Again\n");
            
            while(getchar() != '\n'){continue;}
        }

        if(input == 5){
            return;
        }

        printf("Input New Process Name\n");
        scanf("%s",name);
        printf("Inpute New Process ID\n");
        while(scanf("%d",&pid) != 1){
            printf("Invalid PID try again\n");
            printf("Inpute Process ID\n");
            while(getchar() != '\n'){continue;}
        }

        switch(input){

            case 5:
                return;

            


            case 1:
                
                *cur_node = addProcess(head,tail,name,pid,cur_node,FALSE);
                break;
            
            case 2:
                if(*head == NULL){
                    *cur_node = addProcess(head,tail,name,pid,cur_node,FALSE);
                }
                else if((*cur_node)->next == NULL){
                    *cur_node = addProcess(head,tail,name,pid,tail,TRUE);
                }else{
                    *cur_node = addProcess(head,tail,name,pid,&(*cur_node)->next,FALSE);
                }
                break;

            case 3:
                *cur_node = addProcess(head,tail,name,pid,head,FALSE);
                break;

            case 4:
                *cur_node = addProcess(head,tail,name,pid,tail,TRUE);
                break;

            

            default:
                printf("Invalid Option Try Again\n");
                
        }

        
    }
    return;

}


void deleteNode(Node** head, Node** tail, Node** cur_node){

    int input = 0;
    Node* temp;
    char name[64];


    if(*head == NULL){
        printf("\nNo Processes to Delete\n");
        return;
    }

    while(TRUE){
        if(*cur_node == NULL){
            printf("No Processes Left\n");
            return;
        }
        printf("Current Process\n");
        printProcess(*cur_node);
        printf("Where to Delete\nCurrent Node: 1\nBy Process name: 2\nBy Process ID: 3\nBack to Main Menu: 4\n");

        while(scanf("%d", &input) != 1){
            printf("Invalid Option Try Again\n");
            
            while(getchar() != '\n'){continue;}
        }
        switch(input){
            case 1:
                
                deleteProcess(cur_node,head,tail);
                *cur_node = *head;
                break;
            
            case 2:
                temp = NULL;
                printf("Input Name\n");
                scanf("%s", name);
                temp = findProcessName(*head,name);
                if (temp == NULL){
                    printf("No Process with name %s\n", name);
                }else{
                    deleteProcess(&temp,head,tail);
                    *cur_node = *head;
                }
                break;
                
            case 3:

                temp = NULL;
                int pid;
                printf("Input PID\n");
                if(scanf("%d", &pid) != 1){
                    printf("PID Must be an integer try again\n");
            
                    while(getchar() != '\n'){continue;}
                }
                temp = findProcessPID(*head,pid);

                if (temp == NULL){
                    printf("No Process with pid %d\n", pid);
                }else{
                    deleteProcess(&temp,head,tail);
                    *cur_node = *head;
                }
                break;

            case 4:
                return;

            default:
                printf("Invalid Option Try Again\n");
                
        }

    }
    return;

}



void processNav(Node** head, Node** tail, Node** cur_node){

    if(*cur_node == NULL){
        printf("No Processes\n");
        return;
    }

    int input = 0;
    Node* temp;
    char name[64];
    while(TRUE){
        printf("Where to Navigate\nNext Process: 1\nPrevious Process: 2 \nBy Process name: 3\nBy Process ID: 4\nBack to Main Menu: 5\n");

        while(scanf("%d", &input) != 1){
            printf("Invalid Option Try Again\n");
            
            while(getchar() != '\n'){continue;}
        }
    
        switch(input){

            case 1:
                if((*cur_node)->next == NULL){
                    printf("Current Process is the last process\n");
                }else{
                    *cur_node = (*cur_node)->next;
                }
                break;

            case 2:
            if((*cur_node)->prev == NULL){
                    printf("Current Process is the first process\n");
                }else{
                    *cur_node = (*cur_node)->prev;
                }
                break;

            case 3:
                temp = NULL;
                
                printf("Input Name\n");
                scanf("%s", name);
                temp = findProcessName(*head,name);
                if (temp == NULL){
                    printf("No Process with name %s\n", name);
                }else{
                    *cur_node = temp;
                }
                break;

            case 4:
                temp = NULL;
                int pid;
                printf("Input PID\n");
                if(scanf("%d", &pid) != 1){
                    printf("PID Must be an integer try again\n");
            
                    while(getchar() != '\n'){continue;}
                }
                temp = findProcessPID(*head,pid);

                if (temp == NULL){
                    printf("No Process with pid %d\n", pid);
                }else{
                    *cur_node = temp;
                }
                break;

            case 5:
                return;

                

            default:
                printf("Invalid Option\n");
        }
    
        printf("Current Process\n");
        printProcess(*cur_node);

    }
}

void displayProcessList(Node* cur_node){
    char* temp;
    if(cur_node == NULL){
        printf("No Processes\n");
        return;
    }
    int i = 1;
    printf("----------Start of List----------\n");
    while(cur_node != NULL){
        printf("Process number %d\n",i);
        printProcess(cur_node);
        cur_node= cur_node->next;
        i++;
    }
    
    printf("----------End of List----------\n");
    
    return;


}


void main(){

    Node* head = NULL;
    Node* tail = NULL;
    Node* cur_node = NULL;
    int input;
    while(TRUE){
        
        printf("Current Process\n");

        if(cur_node == NULL){printf("No Processes\n");}
        else{printProcess(cur_node);}

        printf("Commands\nAdd Process:1\nDelete Process: 2\nNavigate: 3\nDisplay All Processes: 4\nExit: 5\n");

        if(scanf("%d", &input) != 1){
            printf("Invalid Input try again\n");

            while(getchar() != '\n'){
                continue;
            }
        }

        switch(input){
            
            case 1:
                addNode(&head,&tail,&cur_node);
                break;

            case 2:
                deleteNode(&head,&tail,&cur_node);
                break;

            case 3:
                processNav(&head,&tail,&cur_node);
                break;

            case 4:
                displayProcessList(head);
                break;

            case 5:
                return;
            default:
                printf("Invalid Input\n");
        }
    }
return;
}