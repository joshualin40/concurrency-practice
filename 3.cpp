#include <iostream> 
#include <thread> 
#include <mutex> 
#include <chrono> 
#include <fstream>
using namespace std;

 // mutex should be bounded together with the resource its protecting

class LogFile {
    std::mutex m_mutex; 
    ofstream f; 
    public: 
        LogFile() {
            f.open("log.txt");
        }
        void shared_print(string id, int value) {
            std::lock_guard<mutex> locker(m_mutex); 
            f << "From " << id << ": " << value << endl; 
        }

        
}; 

void function_1(LogFile& log) {
    for (int i = 0; i > -100; i--) 
        log.shared_print(string("From t1: "), i); 
}

int main() {
    LogFile log; 
    std::thread t1(function_1, std::ref(log)); 

    for (int i = 0; i < 100; i++) {
        log.shared_print(string("From main: "), i);
    }

    t1.join(); 
}

// why doesn't t1 and main interleave?
    // the lock is almost never free as printing to cout is slow. after it is unlocked there is only a few nanoseconds
    // in the few nanoseconds, t1 takes longer to wake up, a few microseconds 
// added the sleep line gives the other thread enough time to wake up and unlock the mutex for itself

// not recommended to use mutex lock/unlock in case the code after locking throws an exception
// which makes mu lock forever. so we lock in in a lock_guard

// std::lock_guard 
/* 
The class lock_guard is a mutex wrapper that provides a convenient RAII-style mechanism for owning a mutex for the 
duration of a scoped block.
When a lock_guard object is created, it attempts to take ownership of the mutex it is given. When control leaves 
the scope in which the lock_guard object was created, the lock_guard is destructed and the mutex is released.
*/

// can threads take function parameters by reference? 
    // if you pass a function that takes a non const reference, it fails to compile
    // if you pass a function that tkaes a const refernece, it silently copies the thread into it's internal storage
    // and then passes a const reference of that internal copy to teh function 

    // then why can we pass log into t1?
        // std::ref 