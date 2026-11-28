/**
 * @file ecu_resource_manager.cpp
 * @author Gandla Bhargavi
 * @brief Manages shared resource ownership inside an automotive ECU.
 * @date 28-11-2026
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Interface for resource management
class IResourceManager {
public:
    virtual void registerResource(const string& resourceName) = 0;
    virtual bool acquire(const string& taskName,
                         const string& resourceName) = 0;
    virtual bool release(const string& taskName,
                         const string& resourceName) = 0;
    virtual void displayStatus() const = 0;

    virtual ~IResourceManager() = default;
};

// Concrete resource manager
class ECUResourceManager : public IResourceManager {
private:
    struct Resource {
        string owner;
        int successfulAcquisitions = 0;
        int rejectedRequests = 0;
    };

    map<string, Resource> resources;
    vector<string> eventLog;

public:
    void registerResource(const string& resourceName) override {
        if (resources.find(resourceName) != resources.end()) {
            cout << "Resource already registered: "
                 << resourceName << '\n';
            return;
        }

        resources.emplace(resourceName, Resource{});
        cout << "Registered: " << resourceName << '\n';
    }

    bool acquire(const string& taskName,
                 const string& resourceName) override {
        auto it = resources.find(resourceName);

        if (it == resources.end()) {
            cout << "Acquire failed: Unknown resource "
                 << resourceName << '\n';
            eventLog.push_back("Unknown resource request: " + resourceName);
            return false;
        }

        Resource& resource = it->second;

        if (!resource.owner.empty()) {
            ++resource.rejectedRequests;

            cout << "Access denied: " << taskName
                 << " cannot acquire " << resourceName
                 << " (owned by " << resource.owner << ")\n";

            eventLog.push_back(taskName + " denied " + resourceName);
            return false;
        }

        resource.owner = taskName;
        ++resource.successfulAcquisitions;

        cout << "Access granted: " << taskName
             << " acquired " << resourceName << '\n';

        eventLog.push_back(taskName + " acquired " + resourceName);
        return true;
    }

    bool release(const string& taskName,
                 const string& resourceName) override {
        auto it = resources.find(resourceName);

        if (it == resources.end()) {
            cout << "Release failed: Unknown resource "
                 << resourceName << '\n';
            return false;
        }

        Resource& resource = it->second;

        if (resource.owner != taskName) {
            cout << "Release denied: " << taskName
                 << " is not the owner of " << resourceName << '\n';

            eventLog.push_back(taskName + " invalid release " +
                               resourceName);
            return false;
        }

        resource.owner.clear();

        cout << "Released: " << taskName
             << " released " << resourceName << '\n';

        eventLog.push_back(taskName + " released " + resourceName);
        return true;
    }

    void displayStatus() const override {
        cout << "\n--- ECU Resource Status ---\n";

        for (const auto& entry : resources) {
            const Resource& resource = entry.second;

            cout << "Resource: " << entry.first
                 << " | Owner: "
                 << (resource.owner.empty() ? "Available" : resource.owner)
                 << " | Successful acquisitions: "
                 << resource.successfulAcquisitions
                 << " | Rejected requests: "
                 << resource.rejectedRequests << '\n';
        }
    }

    void displayEventLog() const {
        cout << "\n--- Resource Event Log ---\n";

        for (const string& event : eventLog) {
            cout << event << '\n';
        }
    }
};

int main() {
    ECUResourceManager manager;

    manager.registerResource("DiagnosticChannel");
    manager.registerResource("SharedMemoryBuffer");
    manager.registerResource("CANInterface");

    cout << "\n--- Resource Access Simulation ---\n";

    manager.acquire("TaskA", "DiagnosticChannel");
    manager.acquire("TaskB", "DiagnosticChannel");

    manager.release("TaskA", "DiagnosticChannel");

    manager.acquire("TaskB", "DiagnosticChannel");

    manager.release("TaskA", "DiagnosticChannel");

    manager.acquire("TaskC", "CANInterface");

    manager.displayStatus();
    manager.displayEventLog();

    return 0;
}