#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct TaskResult {
    string taskName;
    double releaseTime;
    double completionTime;
    double deadline;
    double responseTime;
    bool deadlineMissed;
};

class ECUTaskDeadlineAnalyzer {
private:
    unordered_map<string, double> taskDeadlines;
    vector<TaskResult> results;

    int successfulCount = 0;
    int missedCount = 0;

public:
    void registerTask(
        const string& taskName,
        double deadline
    ) {
        if (deadline <= 0) {
            cout << "Invalid deadline for "
                 << taskName << endl;
            return;
        }

        if (taskDeadlines.find(taskName) !=
            taskDeadlines.end()) {
            cout << "Task already registered: "
                 << taskName << endl;
            return;
        }

        taskDeadlines[taskName] = deadline;

        cout << "Registered: " << taskName
             << " | Deadline: " << deadline
             << " ms" << endl;
    }

    void analyzeTask(
        const string& taskName,
        double releaseTime,
        double completionTime
    ) {
        auto it = taskDeadlines.find(taskName);

        if (it == taskDeadlines.end()) {
            cout << "Unknown task: "
                 << taskName << endl;
            return;
        }

        if (completionTime < releaseTime) {
            cout << "Invalid timestamps for "
                 << taskName << endl;
            return;
        }

        double responseTime =
            completionTime - releaseTime;

        double deadline = it->second;

        bool missed = responseTime > deadline;

        TaskResult result{
            taskName,
            releaseTime,
            completionTime,
            deadline,
            responseTime,
            missed
        };

        results.push_back(result);

        if (missed) {
            missedCount++;

            cout << taskName
                 << ": DEADLINE MISSED"
                 << " | Response time: "
                 << responseTime << " ms"
                 << " | Deadline: "
                 << deadline << " ms\n";
        } else {
            successfulCount++;

            cout << taskName
                 << ": DEADLINE MET"
                 << " | Response time: "
                 << responseTime << " ms"
                 << " | Deadline: "
                 << deadline << " ms\n";
        }
    }

    void displayReport() const {
        int total = successfulCount + missedCount;

        double missPercentage = 0.0;

        if (total > 0) {
            missPercentage =
                (static_cast<double>(missedCount) /
                 total) * 100.0;
        }

        cout << "\n===== DEADLINE ANALYSIS REPORT =====\n";

        cout << "Tasks analyzed: " << total << endl;
        cout << "Deadlines met: " << successfulCount << endl;
        cout << "Deadlines missed: " << missedCount << endl;

        cout << fixed << setprecision(2);

        cout << "Miss percentage: "
             << missPercentage << "%\n";
    }
};

int main() {
    ECUTaskDeadlineAnalyzer analyzer;

    cout << "===== TASK REGISTRATION =====\n";

    analyzer.registerTask("EngineControl", 10.0);
    analyzer.registerTask("SensorProcessing", 20.0);
    analyzer.registerTask("Communication", 30.0);
    analyzer.registerTask("Diagnostic", 50.0);

    cout << "\n===== DEADLINE ANALYSIS =====\n";

    // Task name, release time, completion time (ms)
    analyzer.analyzeTask("EngineControl", 100, 108);
    analyzer.analyzeTask("SensorProcessing", 200, 225);
    analyzer.analyzeTask("Communication", 300, 325);
    analyzer.analyzeTask("Diagnostic", 400, 455);

    analyzer.displayReport();

    return 0;
}