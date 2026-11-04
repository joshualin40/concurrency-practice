#include <iostream> 
#include <thread> 
#include <functional> 
using namespace std;

void function_1() {
    std::cout << "Beauty is only skin-deep" << std::endl; 
    throw std::runtime_error("Test");
}

class Fctor {
    public:
        void operator()(string& msg) {
            cout << "T1 says: " << msg << endl; 
            msg = "B"; 
        }
};

int main() {
    // std::thread t1{Fctor()}; // t1 starts running 
    // // avoid most mexing parse by intialize t1 with braces

    string s = "Fd";
    // std::thread t1{Fctor(), s}; 
        // doesn't compile since thread holds a copy of s, 
        // and you cannot bind a non-const reference to itf
        // Note: MSVC comipler copied s into the thread and bound msg to the copy and compiled
    // std::thread t1{Fctor(), std::move(s)}; // here s is no longer valid in main
        // doesn't compile for a similar reason, wihtout a std::reference_wrapper,
        // std::thread makes internal copy as r-value which cannot bind to non-const lval ref
    
    std::thread t1{Fctor(), std::ref(s)};


    t1.join(); 

    return 0; 
}

// std::ref -> wraps object into a small copyable object that holds reference
// since std::thread decays its arguments which strips the refernce, we know std::ref 
// to wrap it to 

/* 
    Creates a new std::thread object and associates it with a thread of execution. The new thread of execution starts executing:
    INVOKE(decay-copy(std::forward<F>(f)), decay-copy(std::forward<Args>(args))...)
    (until C++23)   
    std::invoke(auto(std::forward<F>(f)), auto(std::forward<Args>(args))...) (since C++23)
*/
