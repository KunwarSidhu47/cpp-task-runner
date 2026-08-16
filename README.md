# Linux Concurrent Task Runner

A lightweight, multi-threaded task runner built in C++ to demonstrate concurrency primitives (`std::thread`, `std::mutex`, `std::condition_variable`) on Linux. This project creates a thread-safe task queue where a configurable number of worker threads pull tasks and execute them concurrently.

## What I learned from this project

This project serves as a foundational exercise to understand:
- **Thread management:** How to spawn, manage, and cleanly shut down multiple `std::thread` workers.
- **Synchronization:** Why a `std::mutex` is necessary to protect shared resources (the queue) from race conditions.
- **Efficient waiting:** How `std::condition_variable` allows threads to sleep efficiently when the queue is empty, instead of burning CPU cycles with a while loop (polling).
- **Clean shutdown:** The importance of notifying waiting threads and `join()`ing them during destruction to avoid undefined behavior or memory leaks.

## Architecture

1. **`TaskQueue`**: The core thread-safe queue. 
2. **Workers**: A pool of threads spawned at initialization. They loop indefinitely, waiting for a task.
3. **Tasks**: Packaged as `std::function<void()>`.
4. **Mutex (`std::mutex`)**: Ensures only one thread can add or remove tasks from the underlying `std::queue` at any given time.
5. **Condition Variables (`std::condition_variable`)**:
   - `condition_`: Used to wake up worker threads when a new task is added.
   - `wait_condition_`: Used by the main thread to wait until the queue is completely empty and all workers are idle.

## How to build on Linux

This project includes both `CMakeLists.txt` and a `Makefile`.

**Using Makefile (Recommended for simplicity):**
```bash
make
```

**Using CMake:**
```bash
mkdir build
cd build
cmake ..
make
```

## How to run it

Once built, you can run the executable directly. The executable includes a built-in benchmark that runs a sequence of CPU-intensive tasks.

```bash
./task_runner
```

## Example Output

*(You can replace this with actual numbers after running on your system)*

```
Starting Linux Concurrent Task Runner Benchmark...

Workers: Sequential
Tasks: 500
Execution time: XXX ms
----------------------------------------
Workers: 1
Tasks: 500
Execution time: XXX ms
----------------------------------------
Workers: 2
Tasks: 500
Execution time: XXX ms
----------------------------------------
Workers: 4
Tasks: 500
Execution time: XXX ms
----------------------------------------
Workers: 8
Tasks: 500
Execution time: XXX ms
----------------------------------------
Benchmark complete!
```
