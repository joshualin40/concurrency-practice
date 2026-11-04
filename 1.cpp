#include <iostream> 
#include <thread> 

using namespace std;

void function_1() {
    cout << "Beauty is only skin-deep" << endl; 
}

int main() {
    std::thread t(function_1); 
    t.detach(); // allows thread to run independently in background, 
                // but you lose control of it. it becomes a daemon process 
    if (t.joinable())
        t.join(); // crashes if not joinable 
    return 0; 
}
// if t is still joinable when mainexists, runtime calls std::terminate()