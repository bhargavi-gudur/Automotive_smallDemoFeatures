/**
 * @file ecu_startup_dependency_manager.cpp
 * @author Gandla Bhargavi
 * @brief Manages automotive ECU software startup dependencies.
 * @date 07-12-2026
 */

#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

using namespace std;

// Abstract base class
class ECUComponent {
protected:
    string name;

public:
    explicit ECUComponent(const string& componentName)
        : name(componentName) {}

    string getName() const {
        return name;
    }

    virtual void initialize() const = 0;

    virtual ~ECUComponent() = default;
};

// Concrete component
class SoftwareComponent : public ECUComponent {
public:
    explicit SoftwareComponent(const string& componentName)
        : ECUComponent(componentName) {}

    void initialize() const override {
        cout << name << " initialized successfully\n";
    }
};

class ECUStartupManager {
private:
    map<string, unique_ptr<ECUComponent>> components;
    map<string, vector<string>> dependencies;

public:
    bool registerComponent(
        const string& name,
        unique_ptr<ECUComponent> component,
        const vector<string>& requiredComponents
    ) {
        if (components.find(name) != components.end()) {
            cout << "Duplicate component: " << name << endl;
            return false;
        }

        components[name] = move(component);
        dependencies[name] = requiredComponents;

        return true;
    }

    bool generateStartupOrder(vector<string>& startupOrder) const {
        map<string, int> inDegree;
        map<string, vector<string>> dependents;

        // Initialize dependency counters.
        for (const auto& component : components) {
            inDegree[component.first] = 0;
        }

        // Build the dependency graph.
        for (const auto& entry : dependencies) {
            const string& component = entry.first;

            for (const string& dependency : entry.second) {
                if (components.find(dependency) == components.end()) {
                    cout << "Missing dependency: "
                         << dependency
                         << " required by "
                         << component << endl;

                    return false;
                }

                inDegree[component]++;
                dependents[dependency].push_back(component);
            }
        }

        // Components with no dependencies can start first.
        set<string> ready;

        for (const auto& entry : inDegree) {
            if (entry.second == 0) {
                ready.insert(entry.first);
            }
        }

        startupOrder.clear();

        // Topological sorting.
        while (!ready.empty()) {
            string current = *ready.begin();
            ready.erase(ready.begin());

            startupOrder.push_back(current);

            for (const string& dependent : dependents[current]) {
                inDegree[dependent]--;

                if (inDegree[dependent] == 0) {
                    ready.insert(dependent);
                }
            }
        }

        if (startupOrder.size() != components.size()) {
            cout << "Circular dependency detected!\n";
            startupOrder.clear();
            return false;
        }

        return true;
    }

    void startECU() const {
        vector<string> startupOrder;

        cout << "\nChecking ECU startup dependencies...\n";

        if (!generateStartupOrder(startupOrder)) {
            cout << "ECU startup aborted.\n";
            return;
        }

        cout << "\nGenerated startup order:\n";

        for (const string& name : startupOrder) {
            cout << name << endl;
        }

        cout << "\nInitializing ECU components:\n";

        for (const string& name : startupOrder) {
            components.at(name)->initialize();
        }

        cout << "\nECU startup completed successfully.\n";
    }
};

int main() {
    ECUStartupManager manager;

    manager.registerComponent(
        "PowerManager",
        make_unique<SoftwareComponent>("PowerManager"),
        {}
    );

    manager.registerComponent(
        "Communication",
        make_unique<SoftwareComponent>("Communication"),
        {}
    );

    manager.registerComponent(
        "SensorInterface",
        make_unique<SoftwareComponent>("SensorInterface"),
        {"PowerManager"}
    );

    manager.registerComponent(
        "DiagnosticService",
        make_unique<SoftwareComponent>("DiagnosticService"),
        {"Communication", "PowerManager"}
    );

    manager.registerComponent(
        "ApplicationController",
        make_unique<SoftwareComponent>("ApplicationController"),
        {"SensorInterface", "DiagnosticService"}
    );

    manager.startECU();

    return 0;
}