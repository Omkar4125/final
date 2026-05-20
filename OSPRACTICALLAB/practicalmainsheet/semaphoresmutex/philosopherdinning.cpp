#include<iostream>
#include<semaphore.h>
#include<mutex>
#include<thread>
#include<unistd.h>
using namespace std;

#define N 5
#define THINKING 0
#define HUNGRY 1
#define EATING 2
#define LEFT  (i+N-1)%N
#define RIGHT (i+1)%N

int state[N];
sem_t s[N];
mutex mtx;

void test(int i){
    if(state[i]==HUNGRY &&
       state[LEFT]!=EATING &&
       state[RIGHT]!=EATING){
        state[i]=EATING;
        sem_post(&s[i]);
    }
}

void takeForks(int i){
    mtx.lock();
    state[i]=HUNGRY;
    cout<<"Philosopher "<<i<<" is HUNGRY\n";
    test(i);
    mtx.unlock();
    sem_wait(&s[i]);
}

void putForks(int i){
    mtx.lock();
    state[i]=THINKING;
    cout<<"Philosopher "<<i<<" is THINKING\n";
    test(LEFT);
    test(RIGHT);
    mtx.unlock();
}

void philosopher(int i){
    // Hardcoded — 3 veles kha
    for(int k=0;k<3;k++){
        cout<<"Philosopher "<<i<<" is THINKING\n";
        sleep(1);
        takeForks(i);
        cout<<"Philosopher "<<i<<" is EATING\n";
        sleep(2);
        putForks(i);
    }
    cout<<"Philosopher "<<i<<" DONE\n";
}

int main(){

    // ============================================
    // HARDCODED VERSION — directly run hoto
    // N=5 philosophers, 3 veles khato
    // ============================================
    cout<<"=== DINING PHILOSOPHER ===\n";
    cout<<"Philosophers: 5\n";
    cout<<"Each eats: 3 times\n\n";

    // Uncomment below for INPUT DRIVEN version
    // ============================================
    // INPUT DRIVEN VERSION
    // ============================================
    // int meals;
    // cout<<"Enter number of meals each philosopher eats: ";
    // cin>>meals;
    // (philosopher() function madhe
    //  for(int k=0;k<3;k++) → for(int k=0;k<meals;k++) karo)
    // ============================================

    // Semaphores initialize
    for(int i=0;i<N;i++)
        sem_init(&s[i], 0, 0);

    // Threads create
    thread t[N];
    for(int i=0;i<N;i++)
        t[i]=thread(philosopher, i);

    // Wait for all
    for(int i=0;i<N;i++)
        t[i].join();

    // Cleanup
    for(int i=0;i<N;i++)
        sem_destroy(&s[i]);

    return 0;
}