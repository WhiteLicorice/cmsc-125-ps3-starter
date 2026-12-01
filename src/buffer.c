#include "ps3.h"

#include <stdlib.h>

struct producer_arg {
    struct work_queue *queue;
    int id;
    int item_count;
    int failed;
};

struct consumer_arg {
    struct work_queue *queue;
    int count;
    long sum;
};

static int queue_init(struct work_queue *queue, enum queue_kind kind,
                      int capacity)
{
    (void)queue;
    (void)kind;
    (void)capacity;
    /* TODO: Store the queue kind. */
    /* TODO: Store the queue capacity. */
    /* TODO: Set the head index to its initial value. */
    /* TODO: Set the tail index to its initial value. */
    /* TODO: Set the item count to its initial value. */
    /* TODO: Allocate storage for exactly capacity items. */
    /* TODO: Initialize the queue mutex. */
    /* TODO: Initialize the not_empty condition variable. */
    /* TODO: Initialize the not_full condition variable. */
    /* TODO: Build both semaphore names from a fixed prefix and the process ID, and store them in the queue. */
    /* TODO: Unlink both names before you open them. */
    /* TODO: Initialize the free-slot semaphore to the queue capacity. */
    /* TODO: Initialize the queued-item semaphore to zero. */
    /* TODO: Release every initialized resource when setup fails. */
    return -1;
}

static void queue_destroy(struct work_queue *queue)
{
    (void)queue;
    /* TODO: Close the free-slot semaphore after a successful open. */
    /* TODO: Close the queued-item semaphore after a successful open. */
    /* TODO: Unlink the free-slot semaphore path after creating it. */
    /* TODO: Unlink the queued-item semaphore path after creating it. */
    /* TODO: Destroy the not_empty condition variable when initialized. */
    /* TODO: Destroy the not_full condition variable when initialized. */
    /* TODO: Destroy the mutex after all worker threads have joined. */
    /* TODO: Free the queue's item storage. */
}

static int queue_put(struct work_queue *queue, int value)
{
    (void)queue;
    (void)value;
    /* TODO: Lock a condition-variable queue before the predicate test. */
    /* TODO: Wait in a predicate loop while a condition-variable queue is full. */
    /* TODO: Reserve a free slot before locking a semaphore queue. */
    /* TODO: Lock a semaphore queue before changing its storage or indices. */
    /* TODO: Store the new item at the tail index. */
    /* TODO: Advance the tail index and wrap it at the capacity boundary. */
    /* TODO: Increase the item count after storing the item. */
    /* TODO: Signal not_empty after changing a condition-variable queue. */
    /* TODO: Unlock the queue after the state change. */
    /* TODO: Post the queued-item semaphore after unlocking a semaphore queue. */
    /* TODO: Call sem_wait again after EINTR. Return an error for any other wait failure. */
    /* TODO: Return an error when a lock or unlock fails. */
    /* TODO: Return an error when a signal or post fails. */
    return -1;
}

static int queue_get(struct work_queue *queue, int *value)
{
    (void)queue;
    (void)value;
    /* TODO: Lock a condition-variable queue before the predicate test. */
    /* TODO: Wait in a predicate loop while a condition-variable queue is empty. */
    /* TODO: Reserve a queued item before locking a semaphore queue. */
    /* TODO: Lock a semaphore queue before reading its storage or indices. */
    /* TODO: Copy the item at the head index to the caller's output. */
    /* TODO: Advance the head index and wrap it at the capacity boundary. */
    /* TODO: Decrease the item count after removing the item. */
    /* TODO: Signal not_full after changing a condition-variable queue. */
    /* TODO: Unlock the queue after the state change. */
    /* TODO: Post the free-slot semaphore after unlocking a semaphore queue. */
    /* TODO: Call sem_wait again after EINTR. Return an error for any other wait failure. */
    /* TODO: Return an error when a lock or unlock fails. */
    /* TODO: Return an error when a signal or post fails. */
    return -1;
}

static void *produce(void *data)
{
    struct producer_arg *arg = data;
    /* TODO: Form each item from this producer's assigned range. */
    /* TODO: Add each item through the queue operation. */
    /* TODO: Preserve an error result when an enqueue fails. */
    /* TODO: Set failed and stop this producer when an enqueue fails. */
    (void)arg;
    return NULL;
}

static void *consume(void *data)
{
    struct consumer_arg *arg = data;
    /* TODO: Remove items until this consumer receives the stop marker. */
    /* TODO: Add each ordinary item to this consumer's count. */
    /* TODO: Add each ordinary item to this consumer's sum. */
    /* TODO: Stop this consumer when a dequeue fails. */
    (void)arg;
    return NULL;
}

int run_queue(enum queue_kind kind, int producers, int consumers,
              int items_per_producer, int capacity, int *items_consumed,
              long *sum)
{
    (void)kind;
    (void)producers;
    (void)consumers;
    (void)items_per_producer;
    (void)capacity;
    (void)items_consumed;
    (void)sum;
    /* TODO: Reject queue settings outside the run contract. */
    /* TODO: Allow zero items while rejecting negative item counts. */
    /* TODO: Reject null result pointers. */
    /* TODO: Initialize queue fields before allocating worker arrays. */
    /* TODO: Allocate handles for consumer threads. */
    /* TODO: Allocate handles for producer threads. */
    /* TODO: Allocate argument records for consumers. */
    /* TODO: Allocate argument records for producers. */
    /* TODO: Before each consumer starts, store the queue pointer in its
       argument and set its count and sum to zero. */
    /* TODO: Start consumers and record how many started. */
    /* TODO: Store the queue pointer in each producer argument. */
    /* TODO: Store each producer's range identifier in its argument. */
    /* TODO: Store each producer's item count in its argument. */
    /* TODO: Set each producer's failed flag to zero. */
    /* TODO: Start producers only after all consumers start. */
    /* TODO: Join every producer before sending any stop marker. */
    /* TODO: Send one stop marker for each consumer that started. */
    /* TODO: Join every consumer that started. */
    /* TODO: Combine the completed consumers' counts and sums. */
    /* TODO: Store the combined results through the output pointers. */
    /* TODO: Free the consumer thread handles. */
    /* TODO: Free the producer thread handles. */
    /* TODO: Free the consumer argument records. */
    /* TODO: Free the producer argument records. */
    /* TODO: Release initialized queue resources. */
    /* TODO: Return -1 when setup fails, a producer failed, or a stop
       marker can't be stored. Record a join error, keep joining the
       other workers, and return -1. */
    (void)queue_init;
    (void)queue_destroy;
    (void)queue_put;
    (void)queue_get;
    (void)produce;
    (void)consume;
    return -1;
}
