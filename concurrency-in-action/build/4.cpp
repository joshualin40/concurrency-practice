#include <iostream> 
#include <mutex> 
#include <thread> 
#include <fstream> 

using namespace std;

class LogFile {
    std::mutex m_mutex; 
    std::mutex m_mutex2; 
    ofstream f; 
    public: 
        LogFile() {
            f.open("log.txt");
        }
        void shared_print(string id, int value) {
            std::lock(m_mutex, m_mutex2); 
            std::lock_guard<mutex> locker(m_mutex, std::adopt_lock); 
            // std::adopt_lock tells lock_guard that calling thread already owns mutex, and that the mutex is already locked
            std::lock_guard<mutex> locker2(m_mutex2, std::adopt_lock);
            f << "From " << id << ": " << value << endl; 
        }

        void shared_print2(string id, int value) {
            std::lock_guard<mutex> locker2(m_mutex2);
            std::lock_guard<mutex> locker(m_mutex); 
            f << "From " << id << ": " << value << endl; 
        }
}; 

void function_1(LogFile& log) {
    for (int i = 0; i > -100; i--) 
        log.shared_print(string("t1: "), i); 
}

int main() {
    LogFile log; 
    std::thread t1(function_1, std::ref(log)); 

    for (int i = 0; i < 100; i++) {
        log.shared_print2(string("From main: "), i);
    }

    t1.join(); 
    return 0; 
}

// std::lock_guard 
/* 
The class lock_guard is a mutex wrapper that provides a convenient RAII-style mechanism for owning a mutex for the 
duration of a scoped block.
When a lock_guard object is created, it attempts to take ownership of the mutex it is given. When control leaves 
the scope in which the lock_guard object was created, the lock_guard is destructed and the mutex is released.
*/

// deadlock: state wher two or more threads or processes are permantly blocked, each waiting for a resource that is 
// held by another process in the set

/*
- t1 locks mutex mu, before t1 locks mu2, main thread locks mu2 so t1 doesn't have access to it
- when main thread tries to gain access mu and then lock it, t1 had already locked mu so it can't do that

- deadlock can be caused by two threads that depend on each other's mutexes 
*/

// std::lock()
 // -used to lock arbitrary number of lockable items in a way that avoids deadlock
 // at the beginning of thread function, you can lock both mutexes that encompass the resource
 // then pass in std::adopt_lock as second parameter of lock_guard to signify that the calling thread already
 // owns the mutex
/* 
Avoiding deadlock:
    1. Prefer locking single mutex at at time
    2. Avoid locking a mutex and then calling a user provided function
        // you won't know what the user-provided function will do 
    3. use std::lock to lock more than one mutex
    4. Lock the mutex in same order. 

Locking granularity:
- Fine-grained lock: protects small amount of data
- Coarse-grained lock: protects big amount of data
*/