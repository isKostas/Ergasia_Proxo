#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4

long results[N];

void *thread_sum(void *);
void create_threads(pthread_t *);
void join_threads(pthread_t *);

int main(){

    pthread_t threads[N];

    create_threads(threads);
    join_threads(threads);

    return 0;

}

void *thread_sum(void *arg){

    int i = *(int *)arg;
    free(arg);

    if (i < 1 || i > N){//αυτό ποιο πολύ για ασφάλεια είναι
        fprintf(stderr, "invalid thread argument: %d\n", i);
        pthread_exit(NULL);
    }

    int n = i * 10;
    long sum = 0;

    for (int k = 1;k <= n;k++){
        sum += (long)k * i;//μπορεί να κάνει overflow το int οπότε καλύτερα long
    }

    results[i - 1] = sum;

    pthread_exit(&results[i - 1]);
}

void create_threads(pthread_t *threads){

    for (int t = 0;t < N;t++){

        int *arg = malloc(sizeof(int));
        if (arg == NULL){
            perror("failed malloc");
            exit(1);
        }
        *arg = t + 1;

        if (pthread_create(&threads[t],NULL,thread_sum,arg) != 0){
            fprintf(stderr, "failed thread\n");//έκανα το perror σε fprintf επειδή διαφορετικά θα έβγαζε ένα λάθος error δηλαδή του τύπου "failed thread: Success"
            free(arg);//ο bro πρέπει να απελευθερωθεί από την μνήμη
            exit(1);
        }
    }

}

void join_threads(pthread_t *threads){

    void *status;

    for (int t = 0;t < N;t++){
        if (pthread_join(threads[t],&status) != 0){
            fprintf(stderr, "failed join\n");
            exit(1);
        }
        if (status == NULL){//αυτό υπάρχει για όταν κάνεις *(long *)status εδώ κάνει dereference και μπορεί να crasharei οπότε είναι καλύτερα να το ποιάσουμε από δω
            fprintf(stderr, "thread %d returned NULL\n", t + 1);
            continue;
        }
        printf("Thread %d: result = %ld\n",t + 1,*(long *)status);
    }

}