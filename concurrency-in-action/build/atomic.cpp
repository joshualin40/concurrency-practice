#include <iostream> 
#include <thread> 
#include <mutex> 
#include <atomic>

std::mutex mu; 
int main() {
    std::atomic<int> counter = 0; 
    auto work = [&counter]() {
        for (int i = 0; i < 10000; i++) {
            // std::unique_lock<std::mutex> lock(mu); // one way of preventing data race. 
            counter += 1; // it is possible for both threads to read the same value and increment i once while both
                        // threads increment it in their loops. 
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

// std::atomic: provides thread-safe, indivisible operations on shared variables without needing syncrhonization tools
