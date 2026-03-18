#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>

atomic_int next_ticket = 0;
atomic_int now_serving = 0;

int fetch_and_increment(atomic_int *var) {
    return atomic_fetch_add(var, 1);
}

void acquire_lock(int *my_ticket) {
    *my_ticket = fetch_and_increment(&next_ticket);

    while (atomic_load(&now_serving) != *my_ticket);
}

void release_lock() {
    atomic_fetch_add(&now_serving, 1);
}

void* critical_section(void* arg) {
    int id = *(int*)arg;
    int my_ticket;

    acquire_lock(&my_ticket);

    printf("Thread %d (Ticket %d) entered\n", id, my_ticket);

    for (volatile int i = 0; i < 100000000; i++);

    printf("Thread %d leaving\n", id);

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
