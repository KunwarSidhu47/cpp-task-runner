#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <vector>
#include <thread>
#include <atomic>

class TaskQueue {
public:
    // Initialize the thread pool with a specific number of workers
    TaskQueue(size_t num_threads);
    
    // Destructor cleanly shuts down all threads
    ~TaskQueue();

    // Add a new task to the queue
    void enqueue(std::function<void()> task);

    // Wait until all enqueued tasks are completed
    void wait_all();

private:
    // The loop that each worker thread executes
    void worker_thread();

    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;

    std::mutex queue_mutex_;
    std::condition_variable condition_;
    std::condition_variable wait_condition_;

    bool stop_;
    std::atomic<size_t> active_tasks_;
};
