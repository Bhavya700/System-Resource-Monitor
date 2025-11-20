# System Resource Monitor

A real-time system monitoring tool in C++17 that parses the /proc filesystem to collect CPU, memory, and process metrics, featuring an htop-like ncurses terminal UI with advanced performance optimizations.

![System Monitor](images/system_monitor.png)

## Features

### Core Functionality
- **Real-time Metrics**: Monitors CPU utilization, memory usage, running processes, and system uptime
- **/proc Filesystem Parsing**: Efficiently reads system statistics from Linux /proc virtual filesystem
- **ncurses Terminal UI**: Interactive text-based display similar to htop
- **Process Management**: Lists and sorts processes by CPU utilization

### Performance Optimizations
- **C++17**: Leverages modern C++ features and standards
- **Struct-of-Arrays (SoA) Layout**: Optimized memory layout for better cache locality during display loops
- **Shared Memory IPC**: Inter-process communication enables concurrent metric logging
- **Concurrent Logger**: Separate `logger` executable reads metrics via shared memory with microsecond-precision timestamps

## Architecture

### Components
1. **`monitor`**: Main executable with ncurses UI that displays system metrics and updates shared memory
2. **`logger`**: Concurrent logging daemon that reads from shared memory and outputs timestamped metrics

### Data Flow
```
/proc filesystem → LinuxParser → System (SoA) → NCursesDisplay
                                      ↓
                              Shared Memory IPC
                                      ↓
                                   Logger
```

## Building

### Prerequisites
- C++17 compatible compiler (GCC 7+ or Clang 5+)
- CMake 3.10+
- ncurses development library

**Install ncurses on Ubuntu/Debian:**
```bash
sudo apt install libncurses5-dev libncursesw5-dev
```

### Build Instructions
```bash
# Clone the repository
git clone <your-repo-url>
cd SystemResourceMonitor

# Build with CMake
mkdir build && cd build
cmake ..
make

# Run the monitor
./monitor

# In a separate terminal, run the logger
./logger
```

### Make Targets
The included Makefile provides the following targets:
- `make build`: Compile and generate executables
- `make format`: Apply ClangFormat to source code
- `make debug`: Build with debugging symbols
- `make clean`: Remove build artifacts

## Usage

### Monitor
Launch the main system monitor:
```bash
./build/monitor
```
The UI will display:
- System information (OS, Kernel)
- CPU and memory utilization bars
- Process count and uptime
- Top processes sorted by CPU usage

Press `Ctrl+C` to exit.

### Concurrent Logger
Launch the logger in a separate terminal:
```bash
./build/logger
```
The logger will:
- Connect to the shared memory segment created by `monitor`
- Output real-time metrics with microsecond timestamps
- Update every 500ms

## System Information Sources

The monitor reads from the following system files:

**System-wide:**
- Kernel: `/proc/version`
- OS: `/etc/os-release`
- Memory: `/proc/meminfo`
- Processes: `/proc/stat`
- Uptime: `/proc/uptime`
- CPU: `/proc/stat`

**Per-process:**
- PID: `/proc/[pid]/`
- UID: `/proc/[pid]/status`
- Username: `/etc/passwd`
- CPU utilization: `/proc/[pid]/stat`
- Memory: `/proc/[pid]/status`
- Command: `/proc/[pid]/cmdline`

For more details, see the [proc man page](http://man7.org/linux/man-pages/man5/proc.5.html) or run `man proc`.

## Technical Highlights

- **Struct-of-Arrays Pattern**: Process data stored in parallel vectors (`pids_`, `users_`, `cpu_utilizations_`, etc.) for improved cache performance
- **IPC with Shared Memory**: Uses POSIX shared memory (`shm_open`, `mmap`) for zero-copy data sharing
- **Microsecond Timestamps**: `std::chrono` provides high-resolution logging timestamps
- **Minimal Overhead**: Efficient parsing and display update strategy minimizes resource consumption

## Platform Support

**Primary:** Linux (requires /proc filesystem)  
**Development:** macOS compatibility layer included for testing (uses mock data)

## Credits

Based on the starter code from the [Udacity C++ Nanodegree Program](https://www.udacity.com/course/c-plus-plus-nanodegree--nd213), enhanced with modern C++ practices and performance optimizations.

## License

See LICENSE file for details.