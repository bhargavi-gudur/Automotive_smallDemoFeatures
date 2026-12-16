/**
 * @file ecu_task_execution_trace_analyzer.cpp
 * @author Gandla Bhargavi
 * @brief Records and analyzes automotive ECU task execution traces.
 * @date 16-12-2026
 */

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class ExecutionTrace {
private:
    string taskName;
    double startTime;
    double endTime;

public:
    ExecutionTrace(
        const string& name,
        double start,
        double end
    ) : taskName(name), startTime(start), endTime(end) {}

    string getTaskName() const {
        return taskName;
    }

    double getStartTime() const {
        return startTime;
    }

    double getEndTime() const {
        return endTime;
    }

    double getDuration() const {
        return endTime - startTime;
    }
};

class ECUExecutionTraceAnalyzer {
private:
    vector<ExecutionTrace> traces;
    map<string, int> executionCounts;

public:
    void recordExecution(
        const string& taskName,
        double startTime,
        double endTime
    ) {
        if (taskName.empty() || startTime < 0 ||
            endTime <= startTime) {
            cout << "Invalid execution trace for "
                 << taskName << endl;
            return;
        }

        traces.emplace_back(
            taskName,
            startTime,
            endTime
        );

        executionCounts[taskName]++;

        cout << "Recorded: " << taskName
             << " | Start: " << startTime
             << " ms | End: " << endTime
             << " ms\n";
    }

    void displayChronologicalTrace() const {
        vector<ExecutionTrace> sortedTraces = traces;

        sort(
            sortedTraces.begin(),
            sortedTraces.end(),
            [](const ExecutionTrace& a,
               const ExecutionTrace& b) {
                if (a.getStartTime() == b.getStartTime()) {
                    return a.getTaskName() < b.getTaskName();
                }

                return a.getStartTime() < b.getStartTime();
            }
        );

        cout << "\n===== CHRONOLOGICAL EXECUTION TRACE =====\n";

        cout << fixed << setprecision(2);

        for (const auto& trace : sortedTraces) {
            cout << trace.getTaskName()
                 << " | Start: " << trace.getStartTime()
                 << " ms | End: " << trace.getEndTime()
                 << " ms | Duration: "
                 << trace.getDuration() << " ms\n";
        }
    }

    void detectOverlaps() const {
        cout << "\n===== OVERLAPPING EXECUTIONS =====\n";

        bool overlapFound = false;

        for (size_t i = 0; i < traces.size(); i++) {
            for (size_t j = i + 1; j < traces.size(); j++) {

                const auto& first = traces[i];
                const auto& second = traces[j];

                bool overlap =
                    first.getStartTime() < second.getEndTime() &&
                    second.getStartTime() < first.getEndTime();

                if (overlap) {
                    overlapFound = true;

                    cout << first.getTaskName()
                         << " overlaps with "
                         << second.getTaskName() << endl;
                }
            }
        }

        if (!overlapFound) {
            cout << "No overlapping executions found.\n";
        }
    }

    void displaySummary() const {
        cout << "\n===== TASK EXECUTION SUMMARY =====\n";

        for (const auto& entry : executionCounts) {
            cout << entry.first
                 << " | Executions: "
                 << entry.second << endl;
        }

        cout << "Total trace records: "
             << traces.size() << endl;
    }
};

int main() {
    ECUExecutionTraceAnalyzer analyzer;

    cout << "===== RECORDING ECU TASK EXECUTIONS =====\n";

    analyzer.recordExecution("EngineControl", 0, 5);
    analyzer.recordExecution("SensorProcessing", 3, 8);
    analyzer.recordExecution("Communication", 9, 13);
    analyzer.recordExecution("Diagnostic", 11, 16);
    analyzer.recordExecution("EngineControl", 17, 22);
    analyzer.recordExecution("SensorProcessing", 23, 27);

    analyzer.displayChronologicalTrace();

    analyzer.detectOverlaps();

    analyzer.displaySummary();

    return 0;
}