#ifndef SYSTEM_H
#define SYSTEM_H

#include <string>
#include <vector>

#include "process.h"
#include "processor.h"

class System {
 public:
  Processor& Cpu();
  // SoA Accessors
  const std::vector<int>& Pids() const;
  const std::vector<std::string>& Users() const;
  const std::vector<std::string>& Commands() const;
  const std::vector<float>& CpuUtilizations() const;
  const std::vector<std::string>& Rams() const;
  const std::vector<long>& Uptimes() const;
  
  float MemoryUtilization();
  long UpTime();
  int TotalProcesses();
  int RunningProcesses();
  std::string Kernel();
  std::string OperatingSystem();

  // Trigger a refresh of the system's process data
  void RefreshProcesses();

 private:
  Processor cpu_ = {};
  
  // Struct-of-Arrays (SoA) storage
  std::vector<int> pids_ = {};
  std::vector<std::string> users_ = {};
  std::vector<std::string> commands_ = {};
  std::vector<float> cpu_utilizations_ = {};
  std::vector<std::string> rams_ = {};
  std::vector<long> uptimes_ = {};
};

#endif