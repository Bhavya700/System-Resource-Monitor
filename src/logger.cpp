#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

#include "ipc.h"

int main() {
    std::cout << "Logger started. Waiting for shared memory..." << std::endl;

    // Open Shared Memory
    int shm_fd = -1;
    while (shm_fd == -1) {
        shm_fd = OpenSharedMemory();
        if (shm_fd == -1) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    SharedMetrics* shared_metrics = MapSharedMemory(shm_fd);
    if (!shared_metrics) {
        return 1;
    }

    std::cout << "Connected to shared memory. Logging metrics..." << std::endl;
    std::cout << "Timestamp (us) | CPU (%) | Mem (%) | Processes" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;

    while (true) {
        std::cout << std::left << std::setw(15) << shared_metrics->timestamp
                  << std::setw(10) << std::fixed << std::setprecision(2) << (shared_metrics->cpu_utilization * 100)
                  << std::setw(10) << (shared_metrics->memory_utilization * 100)
                  << std::setw(10) << shared_metrics->running_processes
                  << std::endl;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    UnmapSharedMemory(shared_metrics);
    return 0;
}
