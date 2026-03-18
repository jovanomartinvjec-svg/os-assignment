#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>

atomic_int lock = 0;

void acquire_lock() {
    int expected;
    do {
        expected = 0;
    } while (!atomic_compare_exchange_strong(&lock, &expected, 1));
}

void release_lock() {
    atomic_store(&lock, 0);
}

void* critical_section(void* arg) {
    int id = *(int*)arg;

    acquire_lock();
    printf("Thread %d entered critical section\n", id);

    for (volatile int i = 0; i < 100000000; i++); // delay

    printf("Thread %d leaving critical section\n", id);
    release_lock();

    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5];

    for (int i = 0; i < 5; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, critical_section, &ids[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
