#define _DEFAULT_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define CARS 50
#define SPOTS 15

sem_t spots;
sem_t mutex;
int parked = 0;
unsigned int seed0;

void *car(void *);
void enter_parking(int);
void leave_parking(int);

int main(){

    pthread_t threads[CARS];

    if (sem_init(&spots,0,SPOTS) == -1 || sem_init(&mutex,0,1) == -1){//
        perror("failed init");
        exit(1);
    }
    seed0 = time(NULL);

    for (int i = 0;i < CARS;i++){

        int *id = (int *)malloc(sizeof(int));//αυτό (int *) ποιό πολύ λεπτομέρεια είναι αλλά δεν κακό να υπάρχει εφόσων c ποτέ δεν ξέρεις τι μπορεί να θέλει να κάνει
        if (id == NULL){
            perror("failed malloc");
            exit(1);
        }
        *id = i + 1;

        if (pthread_create(&threads[i],NULL,car,id) != 0){
            perror("failed thread");
            free(id);
            exit(1);
        }
    }

    for (int i = 0;i < CARS;i++){
        if(pthread_join(threads[i],NULL) != 0){//
            perror("failed thread join");
            exit(1);
        }
    }

    printf("Vehicles left.\n");

    sem_destroy(&spots);
    sem_destroy(&mutex);

    return 0;

}

void *car(void *arg){

    int id = *(int *)arg;
    free(arg);

    unsigned int seed = seed0 + id;

    sleep_ms(rand_r(&seed) % 4000);

    while (sem_wait(&spots) == -1) {//μπορεί το EINTR να ξεκινήσει να κλέει
        if (errno != EINTR) { perror("failed spots wait"); exit(1); }
    }

    enter_parking(id);

    sleep_ms(1000 + rand_r(&seed) % 3000);

    leave_parking(id);
    if (sem_post(&spots) == -1) {//
        perror("failed spots post");
        exit(1);
    }

    return NULL;
}

void enter_parking(int id){

    if(sem_wait(&mutex) == -1){//
        perror("failed mutex wait");
        exit(1);
    }
    parked++;
    printf("Vehicle with ID: %d has entered (spots occupied: %d/%d)\n",id,parked,SPOTS);
    if(sem_post(&mutex) == -1){//
        perror("failed mutex post");
        exit(1);
    };

}

void leave_parking(int id){

    if(sem_wait(&mutex) == -1){//
        perror("failed mutex wait");
        exit(1);
    }
    parked--;
    printf("Vehicle with ID: %d has left (spots occupied: %d/%d)\n",id,parked,SPOTS);
    if(sem_post(&mutex) == -1){//
        perror("failed mutex post");
        exit(1);
    };

}

static void sleep_ms(long ms){//αυτό το έκανα για 2 λόγους, 1 είναι ποιο κενούργιος από το usleep και 2 επειδή γουστάρω
    struct timespec req , rem;
    req.tv_sec = ms / 1000;
    req.tv_nsec = (ms % 1000) * 1000000L;

    while (nanosleep(&req , &rem) == -1 && errno == EINTR){
        req = rem;
    }
}