#ifndef IPC_H
#define IPC_H

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

static const char* SHM_NAME = "/monitor_shm";
static const size_t SHM_SIZE = 4096;

struct SharedMetrics {
    long timestamp; // Microseconds since epoch
    float cpu_utilization;
    float memory_utilization;
    int running_processes;
};

inline int CreateSharedMemory() {
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        std::cerr << "Shared memory failed: " << strerror(errno) << std::endl;
        return -1;
    }
    ftruncate(shm_fd, SHM_SIZE);
    return shm_fd;
}

inline int OpenSharedMemory() {
    int shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (shm_fd == -1) {
        std::cerr << "Open shared memory failed: " << strerror(errno) << std::endl;
        return -1;
    }
    return shm_fd;
}

inline SharedMetrics* MapSharedMemory(int shm_fd) {
    void* ptr = mmap(0, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        std::cerr << "Map failed: " << strerror(errno) << std::endl;
        return nullptr;
    }
    return (SharedMetrics*)ptr;
}

inline void UnmapSharedMemory(SharedMetrics* ptr) {
    munmap(ptr, SHM_SIZE);
}

inline void RemoveSharedMemory() {
    shm_unlink(SHM_NAME);
}

#endif
