#include <deque> 
#include <mutex>
#include <thread> 
#include <iostream> 

std::deque<int> q; 
std::mutex mu; 
std::condition_variable cond; 

using namespace std; 

void function_1() {
    int count = 10; 
    while (count > 0) {
        std::unique_lock<mutex> locker(mu);
        q.push_front(count);
        locker.unlock(); 
        cond.notify_one(); // Notify one waiting thread, if there is one. 
        cond.notify_all(); 
        std::this_thread::sleep_for(chrono::seconds(1));
        count--; 
    }
}

void function_2() {
    int data = 0; 
    while (data != 1) {
        std::unique_lock<mutex> locker(mu);
        cond.wait(locker, [](){ return !q.empty();}); // spurious wake
        // puts thread 2 to sleep until notified by thread 1. 
        // condition varaible enforces that thread 2 fetches data only after thread 1 pushes 1 in the queue
        data = q.back(); 
        q.pop_back(); 
        locker.unlock(); 
        cout << "t2 got a value from t1: " << data << endl; 
    
    }
}

int main() {
    std::thread t1(function_1);
    std::thread t2(function_2); 
    t1.join(); 
    t2.join(); 
}

// std::condition_variable
// lets one or more threads sleep and wait until another thread sends a notification that a specirfic condition 
// or state as changed 
// good for synchronizing execution sequence of threads 