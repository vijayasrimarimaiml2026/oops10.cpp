
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
using namespace std;

queue<int> buffer;
mutex mtx;
condition_variable cv;

int MAX_ITEMS;
atomic<int> producedCount(0);
atomic<bool> finished(false);

// Producer Function
void producer()
{
    for (int i = 1; i <= MAX_ITEMS; i++)
    {
        {
            lock_guard<mutex> lock(mtx);

            buffer.push(i);
            producedCount++;

            cout << "Produced: " << i << endl;
        }

        cv.notify_one();
    }

    finished = true;
    cv.notify_all();
}

// Consumer Function
void consumer()
{
    while (true)
    {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, []
        {
            return !buffer.empty() || finished;
        });

        if (buffer.empty() && finished)
            break;

        int item = buffer.front();
        buffer.pop();

        lock.unlock();

        cout << "Consumed: " << item << endl;
    }
}

// Main Function
int main()
{
    cout << "Enter number of items: ";
    cin >> MAX_ITEMS;

    if (MAX_ITEMS <= 0)
    {
        cout << "Enter a positive number!";
        return 0;
    }

    cout << "\nProducer-Consumer System Started\n\n";

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    cout << "\nTotal Items Produced: "
         << producedCount << endl;

    cout << "Producer-Consumer System Completed\n";

    return 0;
}
