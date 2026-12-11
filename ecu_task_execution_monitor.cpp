/**
 * @file ecu_task_execution_monitor.cpp
 * @author Gandla Bhargavi
 * @brief Monitors ECU task execution time and detects deadline violations.
 * @date 11-12-2026
 */

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;
using namespace chrono;

class TaskStatistics {
public:
    double maximumAllowedTime;
    double totalExecutionTime = 0.0;
    double lastExecutionTime = 0.0;

    int executionCount = 0;
    int violationCount = 0;

    explicit TaskStatistics(double limit)
        : maximumAllowedTime(limit) {}

    void recordExecution(double executionTime) {
        lastExecutionTime = executionTime;
        totalExecutionTime += executionTime;
        executionCount++;

        if (executionTime > maximumAllowedTime) {
            violationCount++;

            cout << "DEADLINE VIOLATION: Execution time "
                 << executionTime << " ms exceeds limit "
                 << maximumAllowedTime << " ms\n";
        } else {
            cout << "Execution completed within limit: "
                 << executionTime << " ms\n";
        }
    }

    double getAverageTime() const {
        if (executionCount == 0) {
            return 0.0;
        }

        return totalExecutionTime / executionCount;
    }
};

class ECUTaskExecutionMonitor {
private:
    unordered_map<string, TaskStatistics> tasks;

public:
    void registerTask(
        const string& taskName,
        double maximumAllowedTime
    ) {
        if (maximumAllowedTime <= 0.0) {
            cout << "Invalid execution-time limit\n";
            return;
        }

        if (tasks.find(taskName) != tasks.end()) {
            cout << "Task already registered: "
                 << taskName << endl;
            return;
        }

        tasks.emplace(
            piecewise_construct,
            forward_as_tuple(taskName),
            forward_as_tuple(maximumAllowedTime)
        );

        cout << "Registered task: " << taskName << endl;
    }

    template <typename Function>
    void executeTask(
        const string& taskName,
        Function operation
    ) {
        auto it = tasks.find(taskName);

        if (it == tasks.end()) {
            cout << "Unknown task: " << taskName << endl;
            return;
        }

        auto startTime = steady_clock::now();

        operation();

        auto endTime = steady_clock::now();

        double executionTime =
            duration<double, milli>(
                endTime - startTime
            ).count();

        it->second.recordExecution(executionTime);
    }

    void displayStatistics() const {
        cout << "\n===== ECU TASK STATISTICS =====\n";

        cout << fixed << setprecision(3);

        for (const auto& entry : tasks) {
            const auto& stats = entry.second;

            cout << "\nTask: " << entry.first << endl;
            cout << "Execution count: "
                 << stats.executionCount << endl;

            cout << "Last execution time: "
                 << stats.lastExecutionTime << " ms\n";

            cout << "Average execution time: "
                 << stats.getAverageTime() << " ms\n";

            cout << "Maximum allowed time: "
                 << stats.maximumAllowedTime << " ms\n";

            cout << "Deadline violations: "
                 << stats.violationCount << endl;
        }
    }
};

int main() {
    ECUTaskExecutionMonitor monitor;

    monitor.registerTask("SensorTask", 10.0);
    monitor.registerTask("CommunicationTask", 20.0);
    monitor.registerTask("DiagnosticTask", 15.0);

    cout << "\n===== TASK EXECUTION =====\n";

    monitor.executeTask("SensorTask", []() {
        volatile int result = 0;

        for (int i = 0; i < 100000; i++) {
            result += i;
        }
    });

    monitor.executeTask("CommunicationTask", []() {
        volatile int result = 0;

        for (int i = 0; i < 200000; i++) {
            result += i;
        }
    });

    monitor.executeTask("DiagnosticTask", []() {
        volatile int result = 0;

        for (int i = 0; i < 150000; i++) {
            result += i;
        }
    });

    monitor.displayStatistics();

    return 0;
}