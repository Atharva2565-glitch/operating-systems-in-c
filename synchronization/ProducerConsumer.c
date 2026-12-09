/*
 * Producer–Consumer Problem (bounded buffer) using C11 threads.
 *
 * A producer thread puts items into a fixed-size buffer and a consumer
 * thread removes them, coordinated with one mutex and two condition
 * variables:
 *   notFull  — signalled when there is space to produce
 *   notEmpty — signalled when there is an item to consume
 *
 * Compile:  gcc -std=c11 ProducerConsumer.c -o ProducerConsumer -pthread
 *           (works with GCC/Clang on Linux/macOS and Zig cc on Windows)
 */

#include <stdio.h>
#include <time.h>
#include <threads.h>

#define BUFFER_SIZE 5
#define ITEMS 10

static int buffer[BUFFER_SIZE];
static int in = 0, out = 0, count = 0;

static mtx_t mutex;
static cnd_t notFull, notEmpty;

static int producer(void *arg) {
    (void)arg;
    for (int item = 1; item <= ITEMS; item++) {
        mtx_lock(&mutex);
        while (count == BUFFER_SIZE) {
            cnd_wait(&notFull, &mutex);
        }
        buffer[in] = item;
        printf("Producer produced item %d (buffer count %d)\n", item, count + 1);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        cnd_signal(&notEmpty);
        mtx_unlock(&mutex);
        thrd_sleep(&(struct timespec){0, 20000000}, NULL); /* 20 ms */
    }
    return 0;
}

static int consumer(void *arg) {
    (void)arg;
    for (int i = 0; i < ITEMS; i++) {
        mtx_lock(&mutex);
        while (count == 0) {
            cnd_wait(&notEmpty, &mutex);
        }
        int item = buffer[out];
        printf("Consumer consumed item %d (buffer count %d)\n", item, count - 1);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        cnd_signal(&notFull);
        mtx_unlock(&mutex);
        thrd_sleep(&(struct timespec){0, 20000000}, NULL); /* 20 ms */
    }
    return 0;
}

int main(void) {
    mtx_init(&mutex, mtx_plain);
    cnd_init(&notFull);
    cnd_init(&notEmpty);

    thrd_t prodThread, consThread;
    thrd_create(&prodThread, producer, NULL);
    thrd_create(&consThread, consumer, NULL);

    thrd_join(prodThread, NULL);
    thrd_join(consThread, NULL);

    printf("Final buffer count: %d\n", count);

    mtx_destroy(&mutex);
    cnd_destroy(&notFull);
    cnd_destroy(&notEmpty);
    return 0;
}
