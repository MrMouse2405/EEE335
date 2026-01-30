/*

   EEE335 Assignment 1
   OCdt Syed, 30774

   Implements a simple pthreads
   program that traverses the 
   array in 8 threads and sums
   all values present in the
   array.

*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 100000
#define NUM_THREADS 8

typedef struct {
    int task_id;
    int *start;
    int *end;
    int partial_sum;
} ThreadData;


void* sum(void* arg) {
    ThreadData *data = (ThreadData*) arg;
    printf("Running Task %d\n", data->task_id);

    int *current = data->start;
    int current_sum = 0;

    while (current != data->end) {
        current_sum += (*current);
        current++;
    }

    data->partial_sum = current_sum;
    printf("Finished Running %d\n", data->task_id);
    fflush(stdout);
    return NULL;
}


ThreadData *create_thread_state(int *arr, const int task_id) {
    const int chunk_size = ARRAY_SIZE / NUM_THREADS;
    ThreadData* data = malloc(sizeof(ThreadData));

    if (!data) {
        perror("Failed to allocate Thread state");
        exit(1);
    }

    data->task_id = task_id;
    data->start = arr + (chunk_size * task_id);
    // Ensure the last thread covers any remaining elements
    data->end = (task_id == NUM_THREADS - 1) ? (arr + ARRAY_SIZE) : (data->start + chunk_size);
    data->partial_sum = 0;

    return data;
}

int main(int argc, const char* argv[]) {
    puts("Initializing Array");

    int *array = malloc(sizeof(int) * ARRAY_SIZE);
    if (!array) return 1;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = 1;
    }

    puts("Array Initialized");
    printf("Spawning %d Threads", NUM_THREADS);

    pthread_t threads[NUM_THREADS];
    ThreadData* states[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        states[i] = create_thread_state(array, i);
        pthread_create(&threads[i], NULL, sum, (void*)states[i]);
    }

    // Join threads and aggregate results
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += states[i]->partial_sum;
        free(states[i]);
    }

    printf("Final Sum: %d\n", total_sum);

    free(array);
    return 0;
}
