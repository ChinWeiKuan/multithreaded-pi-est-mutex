/*
 * Project: Multithreading Pi estimation with Mutex Locks
 * Authors: Kuan, Chin-Wei (官京緯)
 * Date: May 12, 2026
 * Description:
 * This program estimates the value of Pi using a multithreading approach. It creates multiple threads to perform the estimation in parallel.
 * Each thread will compute a portion of the total number of points used for the estimation with mutex locks, and the results will be combined to produce the final estimate of Pi.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_POINTS 1000000000 // Maximum number of points for estimation
#define NUM_THREADS 4 // Number of threads to use

long valid_count = 0;
long total_count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* count_pi(void* param) {
    long thread_pts = (long)param;
    
    long local_valid_count = 0; // Local count for this thread
    unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)(unsigned long)pthread_self(); // Use thread ID and time to generate a unique seed for each thread

    for (long i = 0; i < thread_pts; i++) {
        double x = rand_r(&seed) / (double)RAND_MAX; // Generate x coordinate
        double y = rand_r(&seed) / (double)RAND_MAX; // Generate y coordinate

        if (x * x + y * y <= 1.0) {
            local_valid_count++;
        }
    }

    pthread_mutex_lock(&mutex);
    valid_count += local_valid_count;
    pthread_mutex_unlock(&mutex);
    
    pthread_exit(0);
}

int main() {
    printf("Please input the number of sample points for the Pi simulation: ");
    if (scanf("%ld", &total_count) != 1 || total_count <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    if (total_count > MAX_POINTS) {
    printf("Value too large. Capping at %d points for stability.\n", MAX_POINTS);
    total_count = MAX_POINTS;
    }

    pthread_t tid[NUM_THREADS];
    long thread_pts = total_count / NUM_THREADS;
    long remaining_pts = total_count % NUM_THREADS;

    // Create threads to perform the Pi estimation
    for (int i = 0; i < NUM_THREADS; i++) {
        long pts_to_assign = (i == NUM_THREADS - 1) ? (thread_pts + remaining_pts) : thread_pts;
        if (pthread_create(&tid[i], NULL, count_pi, (void*)pts_to_assign) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for all child threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(tid[i], NULL);
    }

    // Calculate Pi
    double pi = 4.0 * (double)valid_count / total_count;
    printf("Estimated value of Pi: %lf\n", pi);

    pthread_mutex_destroy(&mutex);
    return 0;
}
