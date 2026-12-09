/**
 * @file ecu_resource_conflict_detector.cpp
 * @author Gandla Bhargavi
 * @brief Detects runtime conflicts when ECU tasks access shared resources.
 * @date 09-12-2026
 */

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;

class Resource {
private:
    string resourceName;
    string owner;
    bool occupied;

public:
    explicit Resource(const string& name)
        : resourceName(name), owner(""), occupied(false) {}

    bool acquire(const string& taskName) {
        if (occupied) {
            cout << "CONFLICT: " << resourceName
                 << " is already used by " << owner << endl;
            return false;
        }

        owner = taskName;
        occupied = true;

        cout << taskName << " acquired "
             << resourceName << endl;

        return true;
    }

    bool release(const string& taskName) {
        if (!occupied || owner != taskName) {
            cout << "INVALID RELEASE: "
                 << taskName << " does not own "
                 << resourceName << endl;
            return false;
        }

        cout << taskName << " released "
             << resourceName << endl;

        owner.clear();
        occupied = false;

        return true;
    }
};

class ECUResourceConflictDetector {
private:
    unordered_map<string, Resource> resources;
    unordered_set<string> registeredTasks;

    int successfulAccess = 0;
    int conflictCount = 0;
    int invalidReleaseCount = 0;

public:
    void registerResource(const string& name) {
        if (resources.find(name) != resources.end()) {
            cout << "Resource already registered: "
                 << name << endl;
            return;
        }

        resources.emplace(name, Resource(name));
        cout << "Registered resource: " << name << endl;
    }

    void registerTask(const string& taskName) {
        registeredTasks.insert(taskName);
    }

    void acquireResource(
        const string& taskName,
        const string& resourceName
    ) {
        auto it = resources.find(resourceName);

        if (registeredTasks.find(taskName) ==
            registeredTasks.end()) {
            cout << "UNKNOWN TASK: " << taskName << endl;
            return;
        }

        if (it == resources.end()) {
            cout << "UNKNOWN RESOURCE: "
                 << resourceName << endl;
            return;
        }

        if (it->second.acquire(taskName)) {
            successfulAccess++;
        } else {
            conflictCount++;
        }
    }

    void releaseResource(
        const string& taskName,
        const string& resourceName
    ) {
        auto it = resources.find(resourceName);

        if (registeredTasks.find(taskName) ==
            registeredTasks.end()) {
            cout << "UNKNOWN TASK: " << taskName << endl;
            return;
        }

        if (it == resources.end()) {
            cout << "UNKNOWN RESOURCE: "
                 << resourceName << endl;
            return;
        }

        if (!it->second.release(taskName)) {
            invalidReleaseCount++;
        }
    }

    void displayStatistics() const {
        cout << "\n===== ECU RESOURCE STATISTICS =====\n";
        cout << "Successful accesses: "
             << successfulAccess << endl;
        cout << "Resource conflicts: "
             << conflictCount << endl;
        cout << "Invalid releases: "
             << invalidReleaseCount << endl;
    }
};

int main() {
    ECUResourceConflictDetector ecu;

    ecu.registerResource("CAN_INTERFACE");
    ecu.registerResource("DIAGNOSTIC_BUFFER");

    ecu.registerTask("CommunicationTask");
    ecu.registerTask("DiagnosticTask");
    ecu.registerTask("LoggingTask");

    cout << "\n===== RESOURCE ACCESS SIMULATION =====\n";

    ecu.acquireResource(
        "CommunicationTask", "CAN_INTERFACE");

    ecu.acquireResource(
        "DiagnosticTask", "CAN_INTERFACE");

    ecu.releaseResource(
        "CommunicationTask", "CAN_INTERFACE");

    ecu.acquireResource(
        "DiagnosticTask", "CAN_INTERFACE");

    ecu.releaseResource(
        "LoggingTask", "CAN_INTERFACE");

    ecu.releaseResource(
        "DiagnosticTask", "CAN_INTERFACE");

    ecu.displayStatistics();

    return 0;
}