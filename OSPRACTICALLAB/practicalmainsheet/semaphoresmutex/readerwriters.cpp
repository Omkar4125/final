#include<iostream>
#include<mutex>
#include<semaphore.h>
#include<unistd.h>
#include<thread>
using namespace std;

sem_t wrt;
mutex mtx,p_mtx;
int readcount=0;

void reader(int id){
    // ENTRY
    mtx.lock();
    readcount++;
    if(readcount==1)     // pehla reader
        sem_wait(&wrt);  // writers block
    mtx.unlock();

    // CRITICAL SECTION
    p_mtx.lock();
    cout<<"Reader "<<id<<" is reading\n";
    sleep(1);
    p_mtx.unlock();
    // EXIT
    mtx.lock();
    readcount--;
    if(readcount==0)     // last reader
        sem_post(&wrt);  // writers unblock
    mtx.unlock();
}

void writer(int id){
    // ENTRY
    sem_wait(&wrt);      // exclusive access

    // CRITICAL SECTION
    p_mtx.lock();
    cout<<"Writer "<<id<<" is writing\n";
    sleep(1);
    p_mtx.unlock();

    // EXIT
    sem_post(&wrt);      // release
}

int main(){
    sem_init(&wrt, 0, 1);

    thread r1(reader,1);
    thread r2(reader,2);
    thread r3(reader,3);
    thread w1(writer,1);
    thread w2(writer,2);

    r1.join(); r2.join(); r3.join();
    w1.join(); w2.join();

    sem_destroy(&wrt);
    return 0;
}