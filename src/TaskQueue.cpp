#include "../include/TaskQueue.h"

TaskQueue::TaskQueue(size_t num_threads) : stop_(false), active_tasks_(0) {
    // Start the specified number of worker threads
    for (size_t i = 0; i < num_threads; ++i) {
        workers_.emplace_back([this] { worker_thread(); });
    }
}

TaskQueue::~TaskQueue() {
    {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        stop_ = true; // Signal threads to stop
    }
    condition_.notify_all(); // Wake up all waiting threads

    // Join all threads to ensure clean shutdown
    for (std::thread &worker : workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

void TaskQueue::enqueue(std::function<void()> task) {
    {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        tasks_.push(std::move(task));
    }
    active_tasks_++;
    condition_.notify_one(); // Wake up one worker to take the new task
}

void TaskQueue::wait_all() {
    std::unique_lock<std::mutex> lock(queue_mutex_);
    // Wait until the queue is empty AND no active tasks are running
    wait_condition_.wait(lock, [this] { return tasks_.empty() && active_tasks_ == 0; });
}

void TaskQueue::worker_thread() {
    while (true) {
        std::function<void()> task;
        
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            
            // Wait until there's a task or we need to stop
            condition_.wait(lock, [this] { return stop_ || !tasks_.empty(); });

            // If we are stopping and queue is empty, exit thread
            if (stop_ && tasks_.empty()) {
                return;
            }

            // Take the task from the queue
            task = std::move(tasks_.front());
            tasks_.pop();
        }

        // Execute the task outside the lock
        task();
        
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            active_tasks_--;
            
            // If this was the last task and queue is empty, notify wait_all()
            if (tasks_.empty() && active_tasks_ == 0) {
                wait_condition_.notify_all();
            }
        }
    }
}
