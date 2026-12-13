/**
 * @file ecu_task_priority_scheduler.cpp
 * @author Gandla Bhargavi
 * @brief Schedules automotive ECU tasks according to priority.
 * @date 13-12-2026
 */

#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>

using namespace std;

class ECUTask {
private:
    string taskName;
    int priority;
    unsigned long sequence;

public:
    ECUTask(string name, int p, unsigned long seq)
        : taskName(name), priority(p), sequence(seq) {}

    string getName() const {
        return taskName;
    }

    int getPriority() const {
        return priority;
    }

    unsigned long getSequence() const {
        return sequence;
    }
};

struct TaskComparator {
    bool operator()(
        const ECUTask& a,
        const ECUTask& b
    ) const {
        if (a.getPriority() == b.getPriority()) {
            return a.getSequence() > b.getSequence();
        }

        return a.getPriority() > b.getPriority();
    }
};

class ECUTaskPriorityScheduler {
private:
    priority_queue<
        ECUTask,
        vector<ECUTask>,
        TaskComparator
    > taskQueue;

    unordered_set<string> registeredTasks;
    unordered_set<string> pendingTasks;

    unsigned long nextSequence = 0;
    int executedCount = 0;

public:
    void registerTask(const string& taskName) {
        if (registeredTasks.find(taskName) !=
            registeredTasks.end()) {
            cout << "Task already registered: "
                 << taskName << endl;
            return;
        }

        registeredTasks.insert(taskName);

        cout << "Registered task: "
             << taskName << endl;
    }

    void addTask(
        const string& taskName,
        int priority
    ) {
        if (registeredTasks.find(taskName) ==
            registeredTasks.end()) {
            cout << "Unknown task: "
                 << taskName << endl;
            return;
        }

        if (priority < 1 || priority > 5) {
            cout << "Invalid priority for "
                 << taskName << endl;
            return;
        }

        if (pendingTasks.find(taskName) !=
            pendingTasks.end()) {
            cout << "Task already pending: "
                 << taskName << endl;
            return;
        }

        taskQueue.emplace(
            taskName,
            priority,
            nextSequence++
        );

        pendingTasks.insert(taskName);

        cout << "Queued: " << taskName
             << " | Priority: " << priority << endl;
    }

    void executeNextTask() {
        if (taskQueue.empty()) {
            cout << "No pending tasks.\n";
            return;
        }

        ECUTask task = taskQueue.top();
        taskQueue.pop();

        pendingTasks.erase(task.getName());

        cout << "Executing: " << task.getName()
             << " | Priority: "
             << task.getPriority() << endl;

        executedCount++;
    }

    void executeAllTasks() {
        cout << "\n===== TASK EXECUTION =====\n";

        while (!taskQueue.empty()) {
            executeNextTask();
        }

        cout << "\nAll pending tasks processed.\n";
    }

    void displayStatistics() const {
        cout << "\n===== SCHEDULER STATISTICS =====\n";
        cout << "Registered tasks: "
             << registeredTasks.size() << endl;

        cout << "Pending tasks: "
             << taskQueue.size() << endl;

        cout << "Executed tasks: "
             << executedCount << endl;
    }
};

int main() {
    ECUTaskPriorityScheduler scheduler;

    scheduler.registerTask("EngineControl");
    scheduler.registerTask("SensorProcessing");
    scheduler.registerTask("Communication");
    scheduler.registerTask("Diagnostics");
    scheduler.registerTask("DataLogging");

    cout << "\n===== ADDING TASKS =====\n";

    scheduler.addTask("DataLogging", 5);
    scheduler.addTask("Communication", 3);
    scheduler.addTask("EngineControl", 1);
    scheduler.addTask("Diagnostics", 4);
    scheduler.addTask("SensorProcessing", 2);

    scheduler.addTask("EngineControl", 1);

    scheduler.executeAllTasks();

    scheduler.displayStatistics();

    return 0;
}