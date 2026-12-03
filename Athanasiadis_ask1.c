#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/wait.h>
#include <unistd.h>

#define N 100

void partial_read(size_t);
void partial_write(size_t);
int parent_process(int *,int *,int);
int child_process(int *,int *);
int find_random_numbers(int *,int );

int main(){

    srand(time(NULL));

    int fd_1[2];
    int fd_2[2];

    if (pipe(fd_1) == -1 || pipe(fd_2) == -1){
        perror("failed pipe");
        exit(1);
    }

    int pid = fork();

    if (pid == -1){
        perror("failed process");
        exit(1);
    }


    //child process
    if (pid == 0){
        child_process(fd_1,fd_2);
    }//parent process
    else if(pid > 0){ 
        parent_process(fd_1,fd_2,pid);
    }

    return 0;

}

int find_random_numbers(int *table,int random_number){

    int counter = 0;

    for (int i = 0 ;i < N;i++){
            *table = rand() % 21;
            if (random_number == *table){
                counter++;
            }
            table++;
        }

    return counter;
}

int child_process(int fd_1[],int fd_2[]){


    close(fd_1[0]);
    close(fd_2[1]);
        
    int random_number = rand() % 21;
    int counter;
        
    size_t size = write(fd_1[1],&random_number,sizeof(int));
    partial_write(size);

    close(fd_1[1]);
        
    size = read(fd_2[0],&counter,sizeof(int));
    partial_read(size);

    close(fd_2[0]);

    printf("το πλήθος του τυχαίου αριθμού(%d), βρέθηκε στη λίστα %d φορες",random_number,counter);

    return 0;

}
int parent_process(int fd_1[],int fd_2[],int pid){

    int counter = 0;
    int random_number;
    int random_table[N];
        
    close(fd_1[1]);
    close(fd_2[0]);

    size_t size = read(fd_1[0],&random_number,sizeof(int));
    partial_read(size);

    close(fd_1[0]);

    srand(time(NULL) ^ getpid());

    counter = find_random_numbers(random_table,random_number);

    size = write(fd_2[1],&counter,sizeof(int));
    partial_write(size);

    close(fd_2[1]);

    waitpid(pid,NULL,0);

    return 0;

}

void partial_read(size_t size){
    if(size == -1){
        perror("read");
        exit(EXIT_FAILURE);
    }
    else if(size == 0){
        fprintf(stderr,"pipe closed\n");
        exit(EXIT_FAILURE);
    }
    else if(size != sizeof(int)){
        fprintf(stderr,"read %zu bytes\n",size);
        exit(EXIT_FAILURE);
    }
    }

void partial_write(size_t size){
    if(size == -1){
        perror("write");
        exit(EXIT_FAILURE);
    }
    else if(size == 0){
        fprintf(stderr,"pipe closed\n");
        exit(EXIT_FAILURE);
    }
    else if(size != sizeof(int)){
        fprintf(stderr,"write %zu bytes\n",size);
        exit(EXIT_FAILURE);
    }
    
}
