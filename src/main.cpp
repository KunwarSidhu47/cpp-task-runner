#include "../include/TaskQueue.h"
#include <iostream>
#include <vector>
#include <chrono>

// A simple CPU-intensive task to simulate work
void cpu_intensive_task() {
    volatile int sum = 0; // volatile to prevent aggressive compiler optimization
    for (int i = 0; i < 10000; ++i) {
        bool is_prime = true;
        if (i < 2) is_prime = false;
        for (int j = 2; j * j <= i; ++j) {
            if (i % j == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime) {
            sum += i;
        }
    }
}

void run_benchmark(size_t num_workers, size_t num_tasks) {
    auto start_time = std::chrono::high_resolution_clock::now();

    if (num_workers == 0) {
        // Sequential mode
        for (size_t i = 0; i < num_tasks; ++i) {
            cpu_intensive_task();
        }
    } else {
        // Concurrent mode
        TaskQueue queue(num_workers);
        for (size_t i = 0; i < num_tasks; ++i) {
            queue.enqueue(cpu_intensive_task);
        }
        queue.wait_all(); // Wait for all tasks to finish
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

    std::cout << "Workers: " << (num_workers == 0 ? "Sequential" : std::to_string(num_workers)) << "\n";
    std::cout << "Tasks: " << num_tasks << "\n";
    std::cout << "Execution time: " << duration_ms << " ms\n";
    std::cout << "----------------------------------------\n";
}

int main() {
    std::cout << "Starting Linux Concurrent Task Runner Benchmark...\n\n";

    size_t num_tasks = 500; // Adjust task count for meaningful execution time

    // 1. Run sequential
    run_benchmark(0, num_tasks);

    // 2. Run with different worker counts
    std::vector<size_t> worker_counts = {1, 2, 4, 8};
    for (size_t workers : worker_counts) {
        run_benchmark(workers, num_tasks);
    }

    std::cout << "Benchmark complete!\n";
    return 0;
}
