#ifndef NCURSES_DISPLAY_H
#define NCURSES_DISPLAY_H

#include <curses.h>

#include "process.h"
#include "system.h"

#include "ipc.h"

namespace NCursesDisplay {
void Display(System& system, SharedMetrics* shared_metrics, int n = 10);
void DisplaySystem(System& system, WINDOW* window);
void DisplayProcesses(System& system, WINDOW* window, int n);
std::string ProgressBar(float percent);
}; // namespace NCursesDisplay

#endif