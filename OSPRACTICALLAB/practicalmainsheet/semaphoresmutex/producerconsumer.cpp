#include<iostream>
#include<thread>
#include<mutex>
#include<semaphore.h>
#include<unistd.h>

using namespace std;

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];

int in = 0;
int out = 0;

sem_t emptys, filleds;

mutex mtx;

void producer(){

    for(int item = 1; item <= 10; item++){

        // wait for empty slot
        sem_wait(&emptys);

        // critical section
        mtx.lock();

        buffer[in] = item;

        cout << "Producer produced: " << item << endl;

        in = (in + 1) % BUFFER_SIZE;

        mtx.unlock();

        // increase filled slots
        sem_post(&filleds);

        sleep(1);
    }
}

void consumer(){

    for(int i = 1; i <= 10; i++){

        // wait for filled slot
        sem_wait(&filleds);

        // critical section
        mtx.lock();

        int item = buffer[out];

        cout << "Consumer consumed: " << item << endl;

        out = (out + 1) % BUFFER_SIZE;

        mtx.unlock();

        // increase empty slots
        sem_post(&emptys);

        sleep(1);
    }
}

int main(){

    // initialize semaphores
    sem_init(&emptys, 0, BUFFER_SIZE);
    sem_init(&filleds, 0, 0);

    // create threads
    thread p(producer);
    thread c(consumer);

    // wait for threads
    p.join();
    c.join();

    // destroy semaphores
    sem_destroy(&emptys);
    sem_destroy(&filleds);

    return 0;
}