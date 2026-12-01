#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
using namespace std;

#define SIZE 5
#define ITEMS 5

int buffer[SIZE];
int in = 0, out = 0;

sem_t emptySlots, full;
mutex mtx;

// Producer function
void producer()
{
    for(int i = 1; i <= ITEMS; i++)
    {
        sem_wait(&emptySlots);   // Wait for empty slot

        mtx.lock();              // Acquire lock

        buffer[in] = i;
        cout << "Producer produced: " << i << endl;

        in = (in + 1) % SIZE;

        mtx.unlock();            // Release lock

        sem_post(&full);         // Increase full slots
    }
}

// Consumer function
void consumer()
{
    for(int i = 1; i <= ITEMS; i++)
    {
        sem_wait(&full);         // Wait for full slot

        mtx.lock();              // Acquire lock

        int item = buffer[out];
        cout << "Consumer consumed: " << item << endl;

        out = (out + 1) % SIZE;

        mtx.unlock();            // Release lock

        sem_post(&emptySlots);   // Increase empty slots
    }
}

int main()
{
    sem_init(&emptySlots, 0, SIZE);
    sem_init(&full, 0, 0);

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    sem_destroy(&emptySlots);
    sem_destroy(&full);

    cout << "\nProducer-Consumer completed.";

    return 0;
}

                                                                                                                                          1,0-1         Top
