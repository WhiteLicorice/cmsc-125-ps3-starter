#include <pthread.h>
#include <stdio.h>

#define LOOPS 10000

static int count;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

/* Add one to the shared counter LOOPS times. */
static void *worker(void *unused)
{
    (void)unused;
    for (int i = 0; i < LOOPS; i++) {
        pthread_mutex_lock(&lock);
        count++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t a, b;

    if (pthread_create(&a, NULL, worker, NULL) != 0) {
        fputs("pthread_create failed\n", stderr);
        return 1;
    }
    if (pthread_create(&b, NULL, worker, NULL) != 0) {
        fputs("pthread_create failed\n", stderr);
        pthread_join(a, NULL);
        return 1;
    }
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("count=%d expected=%d\n", count, 2 * LOOPS);
    return count == 2 * LOOPS ? 0 : 1;
}
