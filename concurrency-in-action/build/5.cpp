#include <mutex> 
#include <fstream> 
#include <string> 

using namespace std; 

class LogFile {
    mutex _mu; 
    std::once_flag _flag; 
    // protects the code of opening, ensuring only one thread can open the file at a time 
    ofstream _f;
public: 
    LogFile() {
    }
    void shared_print(string id, int value) {
        // {
        //     std::unique_lock<mutex> locker2(_mu_open);  
        //     if (!_f.is_open()) {
        //         _f.open("log.txt"); 
        //     }
        // }
        std::call_once(_flag, [&](){_f.open("log.txt"); }); 
        // file will be opened only once by one thread 
        std::unique_lock<mutex> locker(_mu, std::defer_lock);
        // do something else
        
        locker.lock();
        _f << "From " << id << ": " << value << endl; 
        locker.unlock();
        // ... 

        locker.lock(); 

        std::unique_lock<mutex> locker2 = std::move(locker); 
    }
};

// third way to lock a mutex: std::unique_lock<mutex> 
    // you can construct unique_lock locker without locking mutex by passing std::defer_lock as second parameter
    // you can lock/unlock an arbitrary amount of times, unlike lock_guard

// mutex wrappers, such as std::lock_guard and std::unique_lock can never be copied
    // std::unique_lock can be moved through std::move 

// std::unique_lock has slightly worse performance 

// lazy initialization: delays the creation of an object/calculation of value
// until it is first needed

// mutex: protects shared data, by making sure only one thread runs a critical section 
// that touches it at a time 

// std::call_once
// ensures that 