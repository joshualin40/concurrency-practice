#include <iostream> 
#include <thread> 
#include <mutex> 

std::mutex mu; 
int main() {
    int counter = 0; 
    auto work = [&counter]() {
        for (int i = 0; i < 10000; i++) {
            std::unique_lock<std::mutex> lock(mu); 
            counter += 1;
        }
    };

    std::thread t1(work);
    std::thread t2(work); 
    t1.join();
    t2.join(); 
    // data race condition here 

    std::cout << counter << '\n';  
    return 0; 
}