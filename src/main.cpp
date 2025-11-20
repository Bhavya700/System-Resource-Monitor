#include "ncurses_display.h"
#include "system.h"
#include "ipc.h"

int main() {
  // Initialize Shared Memory
  int shm_fd = CreateSharedMemory();
  SharedMetrics* shared_metrics = MapSharedMemory(shm_fd);

  System system;
  NCursesDisplay::Display(system, shared_metrics);
  
  // Cleanup (unreachable in current infinite loop, but good practice)
  UnmapSharedMemory(shared_metrics);
  RemoveSharedMemory();
}
