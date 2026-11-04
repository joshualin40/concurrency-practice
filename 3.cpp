#include <iostream> 
#include <thread> 
#include <mutex> 
#include <chrono> 
#include <fstream>
using namespace std;

 // mutex should be bounded together with the resource its protecting
 // mutex: 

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
        // Never return f to the outside world
        // ofstream& getStream() { return f; } 
            // a very bad idea: user can access f without unlocking mutex
        // Never pass f as an argument to user provided fucntion 
        void processF(void fun(ofstream&)) {
            fun(f); 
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

// What is a data race? 
//  when two threads are competing for the same resource such as cout and execute at the 
// same time, the result can be non-deterministic. thus we use a mutex to protect that 
// resource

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


class myStack {
    int* _data; 
    std::mutex _mu; 
    public: 
        void pop(); // pops off the item on top of the stack 
        int& top(); // returns item on top
        // ... 
};

void function_0(myStack& st) {
    int v = st.top(); 
    st.pop();
    // do_something(v); 
} // function_0 will be used to launch a bunch of threads
// is this code thread safe?
 // thread-safe: function, object, piece of code can be accessed and used simultaenously by multiple threads
 // wihtout data corruption, crahses, etc. 
        // no. two threads can access the same reference to top(). 
        // the culprit is the interface itself. inherently not thread-safe. 
        // pop and top should be combined

// In summary, to avoid Data Race:
    // 1. Use mutex to synchronize data access
    // 2. Never leak a handle of data to outside
    // 3. Design interface appropriately


// what exactly is a mutex and what happens when you call .lock()
    // a syncrhonization object for multi-threading 
    // when a thread owns a mutex, it is the only thread that can execute
    // some specific critical code section 

    // when thread B calls .lock() when thread A already owns it, thread B blocks
    // and goes to sleep until owner thread releases lock through .unlock()   