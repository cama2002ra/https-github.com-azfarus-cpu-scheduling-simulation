#include "Emulator.hpp"
#include <iostream>
#include <iomanip>

Emulator::Emulator(Scheduler* sched) : scheduler(sched), curTick(0) {}

void Emulator::loadProcess(const Process& process) {
    ram.addProcess(process);
}

void Emulator::run() {
    std::cout << "Starting Emulation..." << std::endl;
    
    bool running = true;
    while (running) {
        // Check for new arrivals
        for (auto* p : ram.getAllProcesses()) {
            if (p->getState() == ProcessState::CREATED && p->getArrivalTime() <= curTick) {
                scheduler->addProcess(p);
                // Scheduler usually sets it to READY
            }
        }

        // Scheduler decides
        Process* next = scheduler->nextProcess();
        
        cpu.setProcess(next);
        
        // Execute CPU
        bool busy = cpu.execute();
        
        // Record history
        if (busy && cpu.getCurrentProcess()) {
            history.push_back({curTick, cpu.getCurrentProcess()->getId()});
        } else {
            history.push_back({curTick, -1}); // -1 for IDLE
        }
        
        curTick++;

        // Stop condition:
        // If CPU is idle AND scheduler has no more processes
        bool allTerminated = true;
        for (auto* p : ram.getAllProcesses()) {
            if (p->getState() != ProcessState::TERMINATED) {
                allTerminated = false;
                break;
            }
        }
        if (allTerminated) {
            running = false;
        }
    }
    std::cout << "Emulation Finished at tick " << curTick << "." << std::endl;
}

void Emulator::printGanttChart() const {
    std::cout << "\n=== Gantt Chart ===\n";
    // Simple text visualization: [ P1 ] [ P2 ] [ P1 ]
    if (history.empty()) return;

    int lastId = history[0].second;
    int startTick = history[0].first;
    
    for (size_t i = 1; i < history.size(); ++i) {
        int currentId = history[i].second;
        if (currentId != lastId) {
            std::cout << "| " << startTick << " - " << history[i].first << ": ";
            if (lastId == -1) std::cout << "IDLE";
            else std::cout << "P" << lastId;
            std::cout << " \n";
            
            lastId = currentId;
            startTick = history[i].first;
        }
    }
    // Last entry
    std::cout << "| " << startTick << " - " << history.back().first + 1 << ": ";
    if (lastId == -1) std::cout << "IDLE";
    else std::cout << "P" << lastId;
    std::cout << " \n";
    std::cout << "===================\n";
}
