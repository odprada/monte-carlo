#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<math.h>
#define NUM_THREADS 16

sem_t sem;
void* start_func(void* param);

typedef struct {
    int id;
    long n;
    double* sum;
} work_t;

int main(int argc, char *argv[]){
    sem_init (&sem, 0, 1);
    int rc;
    long N = 1000000000;
    if (argc > 1){N = atol(argv[1]);}

    long rem = N % NUM_THREADS;
    double sum = 0.0;

    pthread_t pthr[NUM_THREADS];
    work_t work[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++){
        work[i].id = i;
        work[i].n = N / NUM_THREADS + (i < rem ? 1 : 0);
        work[i].sum = &sum;

        rc = pthread_create(&pthr[i], NULL, start_func, &work[i]);
        if (rc) printf("ERROR; return code from pthread_create() is %d \n", rc);
    }

    for(int i = 0; i < NUM_THREADS; i++){
        rc = pthread_join(pthr[i], NULL);
        printf("done\n");
        if (rc) printf("ERROR; return code from pthread_join() is %d \n", rc);
    }

    double result = 2.0 / N * sum;
    printf("%f", result);

    sem_destroy(&sem);
    return 0;
}

void *start_func(void *param) {
    work_t local_work = *(work_t *)param;
    int thread_id = local_work.id;
    long local_n = local_work.n;
    double* sum = local_work.sum;

    unsigned int x_k = 1234 + thread_id;
    unsigned int y_k = 5678 + thread_id;
    double u = 0.0;
    double x = 0.0;
    double y = 0.0;
    double local_sum = 0.0;

    for(long j = 0; j < local_n; j++){
        u = (double)rand_r(&x_k) / RAND_MAX;
        x = acos(1.0 - 2.0 * u);
        y = sin(x) * (double)rand_r(&y_k) / RAND_MAX;
        local_sum += x * y;
    }

    // critical section
    sem_wait(&sem);
    printf("This is thread %d\n", thread_id);
    *sum += local_sum;
    sem_post(&sem);

    pthread_exit(NULL);
}