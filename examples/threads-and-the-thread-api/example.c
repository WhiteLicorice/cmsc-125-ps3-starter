#include <pthread.h>
#include <stdio.h>

static int shared;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

/* Add this worker's private value to the shared total. Return the argument
 * so the joiner can check the result pointer. */
static void *worker(void *arg)
{
    int private_value = *(int *)arg;

    pthread_mutex_lock(&lock);
    shared += private_value;
    pthread_mutex_unlock(&lock);
    return arg;
}

int main(void)
{
    pthread_t a, b;
    int x = 1, y = 2;
    void *ra, *rb;

    if (pthread_create(&a, NULL, worker, &x) != 0) {
        fputs("pthread_create failed\n", stderr);
        return 1;
    }
    if (pthread_create(&b, NULL, worker, &y) != 0) {
        fputs("pthread_create failed\n", stderr);
        pthread_join(a, NULL);
        return 1;
    }
    pthread_join(a, &ra);
    pthread_join(b, &rb);
    printf("shared=%d private=%d,%d joined=%s\n", shared, x, y,
           ra == &x && rb == &y ? "yes" : "no");
    return 0;
}
