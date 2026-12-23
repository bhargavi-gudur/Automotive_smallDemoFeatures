/**
 * @file ecu_memory_fragmentation_simulator.cpp
 * @author Gandla Bhargavi
 * @brief Simulates ECU RAM allocation and external memory fragmentation.
 * @date 24-12-2026
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

class MemoryBlock {
public:
    int allocationId;
    string moduleName;
    int sizeKB;
    bool isFree;

    MemoryBlock(int id, const string& name,
                int size, bool freeStatus)
        : allocationId(id),
          moduleName(name),
          sizeKB(size),
          isFree(freeStatus) {}
};

class MemoryFragmentationSimulator {
private:
    int totalMemoryKB;
    vector<MemoryBlock> memory;

    bool allocationIdExists(int id) const {
        for (const auto& block : memory) {
            if (!block.isFree && block.allocationId == id) {
                return true;
            }
        }
        return false;
    }

    void mergeAdjacentFreeBlocks() {
        for (size_t i = 0; i + 1 < memory.size();) {
            if (memory[i].isFree && memory[i + 1].isFree) {
                memory[i].sizeKB += memory[i + 1].sizeKB;
                memory.erase(memory.begin() + i + 1);
            } else {
                ++i;
            }
        }
    }

public:
    explicit MemoryFragmentationSimulator(int capacity)
        : totalMemoryKB(capacity) {

        if (capacity <= 0) {
            throw invalid_argument("Memory capacity must be positive");
        }

        memory.emplace_back(0, "FREE", capacity, true);
    }

    bool allocateMemory(int id,
                        const string& module,
                        int requestedKB) {

        if (id <= 0 || requestedKB <= 0 || module.empty()) {
            cout << "Allocation rejected: invalid input\n";
            return false;
        }

        if (allocationIdExists(id)) {
            cout << "Allocation rejected: duplicate ID\n";
            return false;
        }

        // First-Fit allocation
        for (size_t i = 0; i < memory.size(); ++i) {
            if (memory[i].isFree &&
                memory[i].sizeKB >= requestedKB) {

                int remainingKB = memory[i].sizeKB - requestedKB;

                memory[i] = MemoryBlock(
                    id, module, requestedKB, false
                );

                if (remainingKB > 0) {
                    memory.insert(
                        memory.begin() + i + 1,
                        MemoryBlock(0, "FREE", remainingKB, true)
                    );
                }

                cout << "Allocated " << requestedKB
                     << " KB to " << module << "\n";

                return true;
            }
        }

        cout << "Allocation failed for " << module
             << " (" << requestedKB << " KB)";

        if (getTotalFreeMemory() >= requestedKB) {
            cout << ": external fragmentation\n";
        } else {
            cout << ": insufficient free memory\n";
        }

        return false;
    }

    bool releaseMemory(int id) {
        for (auto& block : memory) {
            if (!block.isFree && block.allocationId == id) {
                cout << "Released " << block.sizeKB
                     << " KB from " << block.moduleName << "\n";

                block.allocationId = 0;
                block.moduleName = "FREE";
                block.isFree = true;

                mergeAdjacentFreeBlocks();
                return true;
            }
        }

        cout << "Release failed: allocation ID not found\n";
        return false;
    }

    int getTotalFreeMemory() const {
        int totalFree = 0;

        for (const auto& block : memory) {
            if (block.isFree) {
                totalFree += block.sizeKB;
            }
        }

        return totalFree;
    }

    int getLargestFreeBlock() const {
        int largest = 0;

        for (const auto& block : memory) {
            if (block.isFree) {
                largest = max(largest, block.sizeKB);
            }
        }

        return largest;
    }

    double calculateFragmentation() const {
        int totalFree = getTotalFreeMemory();

        if (totalFree == 0) {
            return 0.0;
        }

        return (1.0 -
                static_cast<double>(getLargestFreeBlock()) /
                totalFree) * 100.0;
    }

    void displayMemoryLayout() const {
        cout << "\nECU MEMORY LAYOUT\n";
        cout << "----------------------------------------\n";

        for (const auto& block : memory) {
            if (block.isFree) {
                cout << "[ FREE : " << block.sizeKB << " KB ]\n";
            } else {
                cout << "[ " << block.moduleName
                     << " : " << block.sizeKB << " KB ]\n";
            }
        }

        cout << "----------------------------------------\n";
    }

    void generateReport() const {
        cout << "\nECU MEMORY FRAGMENTATION REPORT\n";
        cout << "----------------------------------------\n";

        cout << "Total RAM          : "
             << totalMemoryKB << " KB\n";

        cout << "Total Free RAM     : "
             << getTotalFreeMemory() << " KB\n";

        cout << "Largest Free Block : "
             << getLargestFreeBlock() << " KB\n";

        cout << "Fragmentation      : "
             << fixed << setprecision(2)
             << calculateFragmentation() << "%\n";

        if (getTotalFreeMemory() == 0) {
            cout << "Status             : NO FREE MEMORY\n";
        } else if (getLargestFreeBlock() <
                   getTotalFreeMemory()) {
            cout << "Status             : FRAGMENTED MEMORY\n";
        } else {
            cout << "Status             : CONTIGUOUS FREE MEMORY\n";
        }

        cout << "----------------------------------------\n";
    }
};

int main() {
    MemoryFragmentationSimulator simulator(1000);

    // Allocate memory blocks.
    simulator.allocateMemory(101, "EngineControl", 200);
    simulator.allocateMemory(102, "Communication", 100);
    simulator.allocateMemory(103, "Diagnostics", 200);
    simulator.allocateMemory(104, "DataLogger", 300);
    simulator.allocateMemory(105, "TaskManager", 200);

    // Release two separated blocks.
    simulator.releaseMemory(102);
    simulator.releaseMemory(104);

    simulator.displayMemoryLayout();
    simulator.generateReport();

    // This request fails because the largest free block is 300 KB.
    simulator.allocateMemory(106, "LargeBuffer", 350);

    // Release the middle allocated block to merge free regions.
    simulator.releaseMemory(103);

    simulator.displayMemoryLayout();
    simulator.generateReport();

    // Now 600 KB is available as one contiguous block.
    simulator.allocateMemory(106, "LargeBuffer", 350);

    simulator.displayMemoryLayout();
    simulator.generateReport();

    return 0;
}