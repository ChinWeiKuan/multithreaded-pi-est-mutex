# multithreaded Pi estimation with Mutex
## 1. Team Members and Responsibility
As this is an individual assignment, all tasks were performed by a single member:
* **Kuan, Chin-Wei (官京緯)**: 隨班附讀 (ID: 114054811)
## 2. Project Overview
This project implements the **Monte Carlo method** to estimate the value of pi. The algorithm works by generating random (x, y) coordinates within a unit square and counting how many points fall inside an inscribed unit circle. 

The implementation utilizes the POSIX Threads (`pthreads`) library to offload the computation-heavy simulation across multiple worker threads. It demonstrates basic multithreading concepts such as thread creation, workload distribution, and synchronization using `pthread_join` and **mutex locks** (`pthread_mutex_t`) to safely update shared global memory without race conditions.

## 3. Features
* **Multithreaded Execution**: Offloads random point generation and calculation to multiple dedicated worker threads to perform the estimation in parallel.
* **Thread-Safe Randomization:**: Uses `rand_r()` with a unique seed (combined from time and `pthread_self`) to ensure statistical independence
* **Mutex Synchronization**: Implements `pthread_mutex_lock` and `pthread_mutex_unlock` to safely accumulate the total valid points calculated by each thread into a global variable.

## 4. Compilation and Configuration Instructions
### Environment
* **Test environment**: macOS(Apple Silicon) / Linux (Ubuntu/Debian recommended)
* **Requirements**: `gcc` or `clang` compiler and `pthread` library.

### Build the Project
Enter the project folder and use the following command to compile:
```bash
gcc -o pi pi.c -lpthread
```
### Run the Program
Execute the binary:
```Bash
./pi
```

## 5. Test Results
* Normal case:
  
![alt text](snapshot/snapshot_normal_case.png)

* Invalid input:
  
![alt text](snapshot/snapshot_invalid.png)

* Input too large:

![alt text](snapshot/snapshot_large_input.png)

## 6. File Structure
* `pi.c`: Core source code.
* `README.md`: Project documentation.
* `documentation`: PDF version of `README.md`.
* `snapshot/`: Test results.
---
Author: Kuan, Chin-Wei (官京緯)
Date: May 12, 2026