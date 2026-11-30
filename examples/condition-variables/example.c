#include <pthread.h>
#include <stdio.h>

static int full, value, consumed;
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

/* Store one item and signal the consumer. */
static void *producer(void *p)
{
    (void)p;
    pthread_mutex_lock(&m);
    value = 42;
    full = 1;
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&m);
    return NULL;
}

/* Wait in a predicate loop until the item arrives, then take it. */
static void *consumer(void *p)
{
    (void)p;
    pthread_mutex_lock(&m);
    while (!full)
        pthread_cond_wait(&cv, &m);
    consumed = value;
    full = 0;
    pthread_mutex_unlock(&m);
    return NULL;
}

int main(void)
{
    pthread_t p, c;

    if (pthread_create(&c, NULL, consumer, NULL) != 0) {
        fputs("pthread_create failed\n", stderr);
        return 1;
    }
    /* Without a producer the consumer waits forever, so skip the join.
     * The process exit ends the consumer. */
    if (pthread_create(&p, NULL, producer, NULL) != 0) {
        fputs("pthread_create failed\n", stderr);
        return 1;
    }
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    printf("consumed=%d full=%d\n", consumed, full);
    return consumed == 42 && !full ? 0 : 1;
}
