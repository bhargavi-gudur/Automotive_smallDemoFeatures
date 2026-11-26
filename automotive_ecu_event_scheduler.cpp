/**
 * @file automotive_ecu_event_scheduler.cpp
 * @author Gandla Bhargavi
 * @brief Simulates priority-based periodic ECU task scheduling.
 * @date 26-11-2026
 */

#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

struct ECUTask {
    std::string name;
    int priority;
    int periodMs;
    int executionTimeMs;
    int nextReleaseMs;
    int deadlineMs;
    int executionCount = 0;
    int missedDeadlines = 0;
};

struct ScheduledTask {
    std::string name;
    int priority;
    int releaseTimeMs;
    int deadlineMs;
    int executionTimeMs;
};

struct TaskComparator {
    bool operator()(
        const ScheduledTask& a,
        const ScheduledTask& b
    ) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }

        if (a.deadlineMs != b.deadlineMs) {
            return a.deadlineMs > b.deadlineMs;
        }

        return a.name > b.name;
    }
};

class SchedulerInterface {
public:
    virtual void registerTask(const ECUTask& task) = 0;
    virtual void runUntil(int endTimeMs) = 0;
    virtual void printStatistics() const = 0;

    virtual ~SchedulerInterface() = default;
};

class ECUEventScheduler : public SchedulerInterface {
private:
    std::map<std::string, ECUTask> tasks;

    std::priority_queue<
        ScheduledTask,
        std::vector<ScheduledTask>,
        TaskComparator
    > readyQueue;

    std::vector<std::string> executionLog;
    int currentTimeMs = 0;

    void releaseDueTasks() {
        for (auto& entry : tasks) {
            ECUTask& task = entry.second;

            while (task.nextReleaseMs <= currentTimeMs) {
                readyQueue.push({
                    task.name,
                    task.priority,
                    task.nextReleaseMs,
                    task.deadlineMs,
                    task.executionTimeMs
                });

                task.nextReleaseMs += task.periodMs;
                task.deadlineMs += task.periodMs;
            }
        }
    }

public:
    void registerTask(const ECUTask& task) override {
        if (task.name.empty() ||
            task.priority < 0 ||
            task.periodMs <= 0 ||
            task.executionTimeMs <= 0 ||
            task.deadlineMs < task.nextReleaseMs ||
            task.executionTimeMs > task.deadlineMs - task.nextReleaseMs ||
            tasks.find(task.name) != tasks.end()) {

            std::cout << "Task registration rejected: "
                      << task.name << '\n';
            return;
        }

        tasks.emplace(task.name, task);

        std::cout << "Task registered: " << task.name
                  << " | Priority: " << task.priority
                  << " | Period: " << task.periodMs << " ms\n";
    }

    void runUntil(int endTimeMs) override {
        if (endTimeMs < currentTimeMs) {
            std::cout << "Invalid scheduler end time.\n";
            return;
        }

        std::cout << "\nStarting ECU scheduler...\n";

        while (true) {
            releaseDueTasks();

            if (readyQueue.empty()) {
                int nextRelease = endTimeMs + 1;

                for (const auto& entry : tasks) {
                    nextRelease = std::min(
                        nextRelease,
                        entry.second.nextReleaseMs
                    );
                }

                if (nextRelease > endTimeMs) {
                    break;
                }

                currentTimeMs = nextRelease;
                continue;
            }

            ScheduledTask scheduled = readyQueue.top();
            readyQueue.pop();

            ECUTask& task = tasks.at(scheduled.name);

            const int finishTime =
                currentTimeMs + scheduled.executionTimeMs;

            if (finishTime > endTimeMs) {
                // Preserve the pending task for a later scheduler run.
                readyQueue.push(scheduled);
                break;
            }

            if (finishTime > scheduled.deadlineMs) {
                ++task.missedDeadlines;

                std::cout << "Deadline missed: "
                          << scheduled.name
                          << " | Deadline: " << scheduled.deadlineMs
                          << " ms | Finish: " << finishTime
                          << " ms\n";

                executionLog.push_back(
                    scheduled.name + " - DEADLINE MISSED"
                );
            } else {
                std::cout << "Executed: " << scheduled.name
                          << " | Priority: " << scheduled.priority
                          << " | Time: " << currentTimeMs
                          << " to " << finishTime << " ms\n";

                executionLog.push_back(
                    scheduled.name + " - EXECUTED"
                );
            }

            ++task.executionCount;
            currentTimeMs = finishTime;
        }

        std::cout << "\nScheduler stopped at "
                  << currentTimeMs << " ms\n";
    }

    void printStatistics() const override {
        std::cout << "\n===== ECU TASK STATISTICS =====\n";

        for (const auto& entry : tasks) {
            const ECUTask& task = entry.second;

            std::cout << task.name
                      << " | Executions: " << task.executionCount
                      << " | Missed deadlines: "
                      << task.missedDeadlines << '\n';
        }

        std::cout << "\nExecution history:\n";

        for (const std::string& item : executionLog) {
            std::cout << "- " << item << '\n';
        }

        std::cout << "================================\n";
    }
};

int main() {
    ECUEventScheduler concreteScheduler;
    SchedulerInterface& scheduler = concreteScheduler;

    std::cout << "Automotive ECU Event Scheduler\n\n";

    scheduler.registerTask({
        "BrakeMonitor", 5, 20, 5, 0, 20
    });

    scheduler.registerTask({
        "SensorAcquisition", 4, 30, 8, 0, 30
    });

    scheduler.registerTask({
        "DashboardUpdate", 2, 50, 10, 0, 50
    });

    scheduler.registerTask({
        "BackgroundLogger", 1, 100, 15, 0, 100
    });

    scheduler.runUntil(100);

    scheduler.printStatistics();

    return 0;
}