/**
 * @file ecu_stack_memory_monitor.cpp
 * @author Gandla Bhargavi
 * @brief Monitors simulated stack memory usage for automotive ECU tasks.
 * @date 26-12-2026
 */

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <iomanip>
#include <stdexcept>

using namespace std;

class StackFrame {
private:
    string functionName;
    int memoryKB;

public:
    StackFrame(const string& name, int size)
        : functionName(name), memoryKB(size) {}

    string getFunctionName() const {
        return functionName;
    }

    int getMemoryKB() const {
        return memoryKB;
    }
};

class TaskStack {
private:
    string taskName;
    int stackCapacityKB;
    int currentUsageKB;
    int peakUsageKB;
    int overflowCount;

    vector<StackFrame> frames;

public:
    TaskStack(const string& name, int capacity)
        : taskName(name),
          stackCapacityKB(capacity),
          currentUsageKB(0),
          peakUsageKB(0),
          overflowCount(0) {

        if (name.empty() || capacity <= 0) {
            throw invalid_argument("Invalid task stack configuration");
        }
    }

    bool pushFrame(const string& functionName, int memoryKB) {
        if (functionName.empty() || memoryKB <= 0) {
            cout << "Rejected: invalid stack frame\n";
            return false;
        }

        if (memoryKB > stackCapacityKB - currentUsageKB) {
            ++overflowCount;

            cout << "STACK OVERFLOW: " << taskName
                 << " - " << functionName << "\n";

            return false;
        }

        frames.emplace_back(functionName, memoryKB);

        currentUsageKB += memoryKB;

        if (currentUsageKB > peakUsageKB) {
            peakUsageKB = currentUsageKB;
        }

        cout << "Stack frame added: "
             << taskName << " -> " << functionName
             << " (" << memoryKB << " KB)\n";

        return true;
    }

    bool popFrame() {
        if (frames.empty()) {
            cout << "Stack underflow: "
                 << taskName << "\n";
            return false;
        }

        const StackFrame& frame = frames.back();

        cout << "Stack frame removed: "
             << taskName << " -> "
             << frame.getFunctionName()
             << " (" << frame.getMemoryKB() << " KB)\n";

        currentUsageKB -= frame.getMemoryKB();

        frames.pop_back();

        return true;
    }

    string getTaskName() const {
        return taskName;
    }

    int getCapacity() const {
        return stackCapacityKB;
    }

    int getCurrentUsage() const {
        return currentUsageKB;
    }

    int getPeakUsage() const {
        return peakUsageKB;
    }

    int getOverflowCount() const {
        return overflowCount;
    }

    int getAvailableMemory() const {
        return stackCapacityKB - currentUsageKB;
    }

    double getUtilization() const {
        return (static_cast<double>(currentUsageKB)
                / stackCapacityKB) * 100.0;
    }
};

class StackMemoryMonitor {
private:
    unordered_map<string, TaskStack> taskStacks;
    double warningThreshold;

public:
    explicit StackMemoryMonitor(double threshold)
        : warningThreshold(threshold) {

        if (!(threshold > 0.0 && threshold <= 100.0)) {
            throw invalid_argument("Invalid warning threshold");
        }
    }

    void registerTask(const string& name, int capacityKB) {
        if (taskStacks.find(name) != taskStacks.end()) {
            cout << "Task already registered: " << name << "\n";
            return;
        }

        taskStacks.emplace(
            piecewise_construct,
            forward_as_tuple(name),
            forward_as_tuple(name, capacityKB)
        );

        cout << "Task registered: " << name
             << " (" << capacityKB << " KB)\n";
    }

    bool functionCall(const string& taskName,
                      const string& functionName,
                      int memoryKB) {

        auto it = taskStacks.find(taskName);

        if (it == taskStacks.end()) {
            cout << "Unknown task: " << taskName << "\n";
            return false;
        }

        return it->second.pushFrame(functionName, memoryKB);
    }

    bool functionReturn(const string& taskName) {
        auto it = taskStacks.find(taskName);

        if (it == taskStacks.end()) {
            cout << "Unknown task: " << taskName << "\n";
            return false;
        }

        return it->second.popFrame();
    }

    void generateReport() const {
        cout << "\nECU STACK MEMORY REPORT\n";

        cout << "---------------------------------------------------------------\n";

        cout << left << setw(20) << "Task"
             << right << setw(12) << "Capacity"
             << setw(12) << "Used"
             << setw(12) << "Peak"
             << setw(12) << "Free"
             << setw(12) << "Load"
             << "\n";

        for (const auto& entry : taskStacks) {
            const TaskStack& stack = entry.second;

            cout << left << setw(20) << stack.getTaskName()
                 << right << setw(12) << stack.getCapacity()
                 << setw(12) << stack.getCurrentUsage()
                 << setw(12) << stack.getPeakUsage()
                 << setw(12) << stack.getAvailableMemory()
                 << setw(11) << fixed << setprecision(2)
                 << stack.getUtilization() << "%"
                 << "\n";
        }

        cout << "---------------------------------------------------------------\n";

        for (const auto& entry : taskStacks) {
            const TaskStack& stack = entry.second;

            if (stack.getOverflowCount() > 0) {
                cout << stack.getTaskName()
                     << ": STACK OVERFLOW DETECTED ("
                     << stack.getOverflowCount()
                     << " attempt(s))\n";
            } else if (stack.getUtilization() >= warningThreshold) {
                cout << stack.getTaskName()
                     << ": HIGH STACK USAGE WARNING\n";
            } else {
                cout << stack.getTaskName()
                     << ": NORMAL STACK USAGE\n";
            }
        }
    }
};

int main() {
    StackMemoryMonitor monitor(80.0);

    monitor.registerTask("EngineControl", 512);
    monitor.registerTask("SensorProcessing", 256);

    // EngineControl function calls.
    monitor.functionCall("EngineControl", "ReadSensors", 120);
    monitor.functionCall("EngineControl", "CalculateTorque", 80);
    monitor.functionCall("EngineControl", "UpdateActuator", 100);

    // SensorProcessing function calls.
    monitor.functionCall("SensorProcessing", "ReadADC", 64);
    monitor.functionCall("SensorProcessing", "FilterSignal", 96);

    // Return from the most recently called function.
    monitor.functionReturn("EngineControl");

    // Attempt to exceed the EngineControl stack capacity.
    monitor.functionCall("EngineControl", "DeepFunction", 350);

    monitor.generateReport();

    return 0;
}