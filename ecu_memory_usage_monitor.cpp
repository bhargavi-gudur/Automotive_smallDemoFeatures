/**
 * @file ecu_memory_usage_monitor.cpp
 * @author Gandla Bhargavi
 * @brief Monitors simulated ECU RAM allocation and utilization.
 * @date 22-12-2026
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <unordered_map>
#include <stdexcept>

using namespace std;

class MemoryBlock {
private:
    string moduleName;
    int sizeKB;

public:
    MemoryBlock(const string& name, int size)
        : moduleName(name), sizeKB(size) {}

    string getModuleName() const {
        return moduleName;
    }

    int getSizeKB() const {
        return sizeKB;
    }
};

class MemoryUsageMonitor {
private:
    int totalMemoryKB;
    int usedMemoryKB;
    int peakMemoryKB;
    double warningThreshold;

    unordered_map<int, MemoryBlock> allocations;

public:
    MemoryUsageMonitor(int capacity, double threshold)
        : totalMemoryKB(capacity),
          usedMemoryKB(0),
          peakMemoryKB(0),
          warningThreshold(threshold) {

        if (capacity <= 0 ||
            !(threshold > 0.0 && threshold <= 100.0)) {
            throw invalid_argument("Invalid monitor configuration");
        }
    }

    bool allocateMemory(int id,
                        const string& module,
                        int sizeKB) {

        if (sizeKB <= 0) {
            cout << "Allocation rejected: invalid size\n";
            return false;
        }

        if (allocations.count(id) != 0) {
            cout << "Allocation rejected: duplicate ID\n";
            return false;
        }

        if (sizeKB > getAvailableMemory()) {
            cout << "Allocation rejected: insufficient RAM\n";
            return false;
        }

        allocations.emplace(id, MemoryBlock(module, sizeKB));
        usedMemoryKB += sizeKB;

        if (usedMemoryKB > peakMemoryKB) {
            peakMemoryKB = usedMemoryKB;
        }

        cout << "Allocated " << sizeKB
             << " KB to " << module << "\n";

        return true;
    }

    bool releaseMemory(int id) {
        auto it = allocations.find(id);

        if (it == allocations.end()) {
            cout << "Release rejected: ID not found\n";
            return false;
        }

        usedMemoryKB -= it->second.getSizeKB();

        cout << "Released " << it->second.getSizeKB()
             << " KB from " << it->second.getModuleName()
             << "\n";

        allocations.erase(it);
        return true;
    }

    int getAvailableMemory() const {
        return totalMemoryKB - usedMemoryKB;
    }

    double calculateUtilization() const {
        return (static_cast<double>(usedMemoryKB)
                / totalMemoryKB) * 100.0;
    }

    void generateReport() const {
        double utilization = calculateUtilization();

        cout << "\nECU MEMORY USAGE REPORT\n";
        cout << "----------------------------------------\n";

        cout << "Total RAM       : "
             << totalMemoryKB << " KB\n";

        cout << "Used RAM        : "
             << usedMemoryKB << " KB\n";

        cout << "Available RAM   : "
             << getAvailableMemory() << " KB\n";

        cout << "Peak RAM Usage  : "
             << peakMemoryKB << " KB\n";

        cout << "Active Blocks   : "
             << allocations.size() << "\n";

        cout << "RAM Utilization : "
             << fixed << setprecision(2)
             << utilization << "%\n";

        cout << "----------------------------------------\n";

        if (utilization >= warningThreshold) {
            cout << "Status: HIGH MEMORY USAGE\n";
        } else {
            cout << "Status: NORMAL MEMORY USAGE\n";
        }
    }
};

int main() {
    MemoryUsageMonitor monitor(1024, 80.0);

    monitor.allocateMemory(101, "Communication", 200);
    monitor.allocateMemory(102, "Diagnostics", 150);
    monitor.allocateMemory(103, "Event Logger", 300);
    monitor.allocateMemory(104, "Task Scheduler", 200);

    monitor.generateReport();

    // Release memory and check updated utilization.
    monitor.releaseMemory(103);

    monitor.generateReport();

    // Test insufficient memory.
    monitor.allocateMemory(105, "Data Buffer", 600);

    // Test duplicate allocation ID.
    monitor.allocateMemory(101, "Temporary Buffer", 50);

    return 0;
}