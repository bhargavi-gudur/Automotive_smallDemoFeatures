/**
 * @file ecu_mode_manager.cpp
 * @author Gandla Bhargavi
 * @brief Manages ECU operating modes and validates mode transitions.
 * @date 30-11-2026
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

enum class ECUMode {
    INIT,
    NORMAL,
    DIAGNOSTIC,
    SLEEP,
    SHUTDOWN
};

string modeToString(ECUMode mode) {
    switch (mode) {
        case ECUMode::INIT:       return "INIT";
        case ECUMode::NORMAL:     return "NORMAL";
        case ECUMode::DIAGNOSTIC: return "DIAGNOSTIC";
        case ECUMode::SLEEP:      return "SLEEP";
        case ECUMode::SHUTDOWN:   return "SHUTDOWN";
    }

    return "UNKNOWN";
}

class IModeManager {
public:
    virtual bool changeMode(ECUMode newMode) = 0;
    virtual void displayStatus() const = 0;
    virtual void displayHistory() const = 0;

    virtual ~IModeManager() = default;
};

class ECUModeManager : public IModeManager {
private:
    ECUMode currentMode;

    map<ECUMode, vector<ECUMode>> allowedTransitions;
    vector<string> transitionHistory;
    int successfulTransitions = 0;
    int rejectedTransitions = 0;

    void configureTransitions() {
        allowedTransitions[ECUMode::INIT] = {
            ECUMode::NORMAL,
            ECUMode::SHUTDOWN
        };

        allowedTransitions[ECUMode::NORMAL] = {
            ECUMode::DIAGNOSTIC,
            ECUMode::SLEEP,
            ECUMode::SHUTDOWN
        };

        allowedTransitions[ECUMode::DIAGNOSTIC] = {
            ECUMode::NORMAL,
            ECUMode::SHUTDOWN
        };

        allowedTransitions[ECUMode::SLEEP] = {
            ECUMode::INIT,
            ECUMode::SHUTDOWN
        };

        allowedTransitions[ECUMode::SHUTDOWN] = {
            ECUMode::INIT
        };
    }

    bool isTransitionAllowed(ECUMode newMode) const {
        auto it = allowedTransitions.find(currentMode);

        if (it == allowedTransitions.end()) {
            return false;
        }

        for (ECUMode allowedMode : it->second) {
            if (allowedMode == newMode) {
                return true;
            }
        }

        return false;
    }

public:
    explicit ECUModeManager(ECUMode initialMode)
        : currentMode(initialMode) {
        configureTransitions();

        transitionHistory.push_back(
            "Initial mode: " + modeToString(initialMode)
        );
    }

    bool changeMode(ECUMode newMode) override {
        if (!isTransitionAllowed(newMode)) {
            ++rejectedTransitions;

            cout << "Transition rejected: "
                 << modeToString(currentMode)
                 << " -> " << modeToString(newMode) << '\n';

            transitionHistory.push_back(
                "Rejected: " + modeToString(currentMode) +
                " -> " + modeToString(newMode)
            );

            return false;
        }

        cout << "Mode changed: "
             << modeToString(currentMode)
             << " -> " << modeToString(newMode) << '\n';

        transitionHistory.push_back(
            modeToString(currentMode) + " -> " +
            modeToString(newMode)
        );

        currentMode = newMode;
        ++successfulTransitions;

        return true;
    }

    void displayStatus() const override {
        cout << "\n--- ECU Mode Status ---\n";
        cout << "Current mode: "
             << modeToString(currentMode) << '\n';
        cout << "Successful transitions: "
             << successfulTransitions << '\n';
        cout << "Rejected transitions: "
             << rejectedTransitions << '\n';
    }

    void displayHistory() const override {
        cout << "\n--- Mode Transition History ---\n";

        for (const string& event : transitionHistory) {
            cout << event << '\n';
        }
    }
};

int main() {
    ECUModeManager manager(ECUMode::INIT);

    cout << "--- ECU Mode Simulation ---\n";

    manager.changeMode(ECUMode::NORMAL);
    manager.changeMode(ECUMode::DIAGNOSTIC);
    manager.changeMode(ECUMode::NORMAL);
    manager.changeMode(ECUMode::SLEEP);
    manager.changeMode(ECUMode::INIT);

    // This transition is not allowed.
    manager.changeMode(ECUMode::SLEEP);

    manager.displayStatus();
    manager.displayHistory();

    return 0;
}