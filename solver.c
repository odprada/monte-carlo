#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<math.h>
#include<time.h>
#define MAX_THREADS 16
#define EXACT_ANS 1.2337005501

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
    int p = MAX_THREADS;
    double exact = EXACT_ANS;
    if (argc > 1){N = atol(argv[1]);}
    if (argc > 2){p = atoi(argv[2]);}
    struct timespec begin, end;
    double elapsed;

    long rem = N % p;
    double sum = 0.0;

    pthread_t pthr[p];
    work_t work[p];

    clock_gettime(CLOCK_REALTIME, &begin);
    for (int i = 0; i < p; i++){
        work[i].id = i;
        work[i].n = N / p + (i < rem ? 1 : 0);
        work[i].sum = &sum;

        rc = pthread_create(&pthr[i], NULL, start_func, &work[i]);
        if (rc) printf("ERROR; return code from pthread_create() is %d \n", rc);
    }

    for(int i = 0; i < p; i++){
        rc = pthread_join(pthr[i], NULL);
        if (rc) printf("ERROR; return code from pthread_join() is %d \n", rc);
    }
    clock_gettime(CLOCK_REALTIME, &end);
    sem_destroy(&sem);

    double result = 2.0 / N * sum;
    elapsed = end.tv_sec - begin.tv_sec;
    elapsed += (end.tv_nsec - begin.tv_nsec) / 1000000000.0;

    printf("%ld,%d,%.10f,%.10f,%.3e\n", N, p, result, fabs(result - exact), elapsed);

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
        y = 2 * sqrt(u * (1 - u)) * (double)rand_r(&y_k) / RAND_MAX;
        local_sum += x * y;
    }

    // critical section
    sem_wait(&sem);
    *sum += local_sum;
    sem_post(&sem);

    pthread_exit(NULL);
}