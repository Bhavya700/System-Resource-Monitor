#include <unistd.h>
#include <cstddef>
#include <set>
#include <string>
#include <vector>
#include <algorithm>

#include "linux_parser.h"
#include "process.h"
#include "processor.h"
#include "system.h"

using std::set;
using std::size_t;
using std::string;
using std::vector;

/**
 * Return the system's CPU. 
 * Reserved for future additional features
 */
Processor& System::Cpu() { 
  return cpu_; 
}

// Trigger a refresh of the system's process data
void System::RefreshProcesses() {
  vector<int> pids = LinuxParser::Pids();
  
  // Use a temporary vector of Process objects to leverage existing parsing and sorting logic
  vector<Process> temp_processes;
  for(int pid: pids) {
    Process p;
    p.Pid(pid);
    p.User(pid);
    p.Command(pid);
    p.CpuUtilization(pid);
    p.Ram(pid);
    p.UpTime(pid);
    temp_processes.push_back(p);
  }
  
  // Sort processes by CPU utilization (descending)
  std::sort(temp_processes.begin(), temp_processes.end(), std::greater<Process>());

  // Clear SoA vectors
  pids_.clear();
  users_.clear();
  commands_.clear();
  cpu_utilizations_.clear();
  rams_.clear();
  uptimes_.clear();

  // Populate SoA vectors from sorted data
  for (const auto& p : temp_processes) {
    pids_.push_back(p.Pid());
    users_.push_back(p.User());
    commands_.push_back(p.Command());
    cpu_utilizations_.push_back(p.CpuUtilization());
    rams_.push_back(p.Ram());
    uptimes_.push_back(p.UpTime());
  }
}

// SoA Accessors
const std::vector<int>& System::Pids() const { return pids_; }
const std::vector<std::string>& System::Users() const { return users_; }
const std::vector<std::string>& System::Commands() const { return commands_; }
const std::vector<float>& System::CpuUtilizations() const { return cpu_utilizations_; }
const std::vector<std::string>& System::Rams() const { return rams_; }
const std::vector<long>& System::Uptimes() const { return uptimes_; }

// Returns the system's kernel identifier (string)
std::string System::Kernel() { 
  return LinuxParser::Kernel();
}

// Returns the system's memory utilization
float System::MemoryUtilization() { 
  return LinuxParser::MemoryUtilization(); 
}

// Returns the operating system name
std::string System::OperatingSystem() { 
  return LinuxParser::OperatingSystem(); 
}

// Returns the number of processes actively running on the system
int System::RunningProcesses() { 
  return LinuxParser::RunningProcesses();
}

// Returns the total number of processes on the system
int System::TotalProcesses() { 
  return LinuxParser::TotalProcesses(); 
}

// Returns the number of seconds since the system started running
long int System::UpTime() { 
  return LinuxParser::UpTime(); 
}