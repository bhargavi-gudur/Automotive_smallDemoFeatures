/**
 * @file ecu_cpu_utilization_analyzer.cpp
 * @author Gandla Bhargavi
 * @brief Estimates periodic automotive ECU task CPU utilization.
 * @date 18-12-2026
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class EcuTask {
private:
    string taskName;
    double executionTimeMs;
    double periodMs;

public:
    EcuTask(const string& name, double execution, double period)
        : taskName(name),
          executionTimeMs(execution),
          periodMs(period) {}

    string getName() const {
        return taskName;
    }

    double calculateUtilization() const {
        return (executionTimeMs / periodMs) * 100.0;
    }

    void display() const {
        cout << left << setw(22) << taskName
             << right << setw(12) << executionTimeMs
             << setw(12) << periodMs
             << setw(15) << fixed << setprecision(2)
             << calculateUtilization() << "%\n";
    }
};

class CpuUtilizationAnalyzer {
private:
    vector<EcuTask> tasks;
    double highLoadThreshold;

public:
    explicit CpuUtilizationAnalyzer(double threshold)
        : highLoadThreshold(threshold) {}

    void addTask(const EcuTask& task) {
        tasks.push_back(task);
    }

    double calculateTotalUtilization() const {
        double total = 0.0;

        for (const auto& task : tasks) {
            total += task.calculateUtilization();
        }

        return total;
    }

    void analyze() const {
        cout << "\nECU TASK CPU UTILIZATION REPORT\n";
        cout << "-----------------------------------------------\n";

        cout << left << setw(22) << "Task"
             << right << setw(12) << "Exec(ms)"
             << setw(12) << "Period(ms)"
             << setw(15) << "Utilization\n";

        for (const auto& task : tasks) {
            task.display();
        }

        double total = calculateTotalUtilization();

        cout << "-----------------------------------------------\n";
        cout << "Total Estimated CPU Load: "
             << fixed << setprecision(2) << total << "%\n";

        if (total > 100.0) {
            cout << "Status: OVERLOAD - exceeds single-core capacity\n";
        } else if (total >= highLoadThreshold) {
            cout << "Status: HIGH CPU LOAD\n";
        } else {
            cout << "Status: NORMAL CPU LOAD\n";
        }
    }
};

int main() {
    CpuUtilizationAnalyzer analyzer(70.0);

    analyzer.addTask(EcuTask("EngineControl", 2.0, 10.0));
    analyzer.addTask(EcuTask("SensorProcessing", 3.0, 20.0));
    analyzer.addTask(EcuTask("Communication", 1.0, 10.0));
    analyzer.addTask(EcuTask("Diagnostics", 4.0, 100.0));

    analyzer.analyze();

    return 0;
}