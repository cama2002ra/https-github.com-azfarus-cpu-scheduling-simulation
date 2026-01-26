#include <iostream>
#include <vector>
#include "Process.hpp"
#include "Scheduler.hpp"
#include "Emulator.hpp"

int main() {
    std::cout << "Vibe CPU Emulator" << std::endl;

    // Create Scheduler
    FCFSScheduler fcfs;
    // SJFScheduler sjf;
    // PreemptiveSJFScheduler psjf;
    // PriorityScheduler prioritySched;

    // Create Emulator
    Emulator emulator(&fcfs);

    int numProcesses;
    std::cout << "Enter number of processes: ";
    if (!(std::cin >> numProcesses)) return 1;

    for (int i = 0; i < numProcesses; ++i) {
        int arrivalTime, burstTime, priority;


        std::cout << "Process " << (i + 1) << " Arrival Time | Burst Time | Priority: ";
        std::cin >> arrivalTime >> burstTime >> priority;
        
        std::vector<Instruction> instructions;
        for (int j = 0; j < burstTime; ++j) {
            instructions.emplace_back(1); // Standard duration 1 tick
        }
        
        Process p(i + 1, arrivalTime, priority, instructions);
        emulator.loadProcess(p);
    }

    // Run
    emulator.run();

    // Show results
    emulator.printGanttChart();

    return 0;
}
