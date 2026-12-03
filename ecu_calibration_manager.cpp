/**
 * @file ecu_calibration_manager.cpp
 * @author Gandla Bhargavi
 * @brief Manages ECU calibration parameters and validates updates.
 * @date 03-12-2026
 */

#include <iostream>
#include <iomanip>
#include <map>
#include <string>
#include <vector>

using namespace std;

struct CalibrationParameter {
    string name;
    double value;
    double minValue;
    double maxValue;
    string unit;
};

class ICalibrationManager {
public:
    virtual bool registerParameter(
        const CalibrationParameter& parameter) = 0;

    virtual bool updateParameter(
        const string& name, double newValue) = 0;

    virtual void displayParameters() const = 0;
    virtual void displayHistory() const = 0;

    virtual ~ICalibrationManager() = default;
};

class ECUCalibrationManager : public ICalibrationManager {
private:
    map<string, CalibrationParameter> parameters;
    vector<string> calibrationHistory;

    int successfulUpdates = 0;
    int rejectedUpdates = 0;

public:
    bool registerParameter(
        const CalibrationParameter& parameter) override {

        if (parameter.name.empty() ||
            parameter.minValue > parameter.maxValue ||
            parameter.value < parameter.minValue ||
            parameter.value > parameter.maxValue ||
            parameters.find(parameter.name) != parameters.end()) {

            cout << "Registration failed: "
                 << parameter.name << '\n';
            return false;
        }

        parameters.emplace(parameter.name, parameter);

        cout << "Parameter registered: "
             << parameter.name << '\n';

        calibrationHistory.push_back(
            "Registered " + parameter.name
        );

        return true;
    }

    bool updateParameter(
        const string& name, double newValue) override {

        auto it = parameters.find(name);

        if (it == parameters.end()) {
            ++rejectedUpdates;

            cout << "Update rejected: Unknown parameter "
                 << name << '\n';

            calibrationHistory.push_back(
                "Rejected update: Unknown parameter " + name
            );

            return false;
        }

        CalibrationParameter& parameter = it->second;

        if (newValue < parameter.minValue ||
            newValue > parameter.maxValue) {

            ++rejectedUpdates;

            cout << "Update rejected: " << name
                 << " value " << newValue
                 << " is outside allowed range ["
                 << parameter.minValue << ", "
                 << parameter.maxValue << "]\n";

            calibrationHistory.push_back(
                "Rejected update: " + name
            );

            return false;
        }

        double oldValue = parameter.value;
        parameter.value = newValue;

        ++successfulUpdates;

        cout << "Calibration updated: " << name
             << " | " << oldValue
             << " -> " << newValue
             << " " << parameter.unit << '\n';

        calibrationHistory.push_back(
            name + ": " + to_string(oldValue) +
            " -> " + to_string(newValue)
        );

        return true;
    }

    void displayParameters() const override {
        cout << "\n--- ECU Calibration Parameters ---\n";

        cout << fixed << setprecision(2);

        for (const auto& entry : parameters) {
            const CalibrationParameter& parameter =
                entry.second;

            cout << "Name: " << parameter.name
                 << " | Value: " << parameter.value
                 << " " << parameter.unit
                 << " | Allowed range: "
                 << parameter.minValue << " to "
                 << parameter.maxValue << '\n';
        }

        cout << "\nSuccessful updates: "
             << successfulUpdates << '\n';

        cout << "Rejected updates: "
             << rejectedUpdates << '\n';
    }

    void displayHistory() const override {
        cout << "\n--- Calibration History ---\n";

        for (const string& event : calibrationHistory) {
            cout << event << '\n';
        }
    }
};

int main() {
    ECUCalibrationManager manager;

    manager.registerParameter({
        "IdleSpeedTarget", 800, 600, 1200, "RPM"
    });

    manager.registerParameter({
        "CoolantTempLimit", 105, 80, 120, "C"
    });

    manager.registerParameter({
        "ThrottleLimit", 90, 0, 100, "%"
    });

    cout << "\n--- Calibration Updates ---\n";

    manager.updateParameter("IdleSpeedTarget", 850);
    manager.updateParameter("CoolantTempLimit", 110);
    manager.updateParameter("ThrottleLimit", 120);

    // Unknown parameter
    manager.updateParameter("OilPressureLimit", 50);

    manager.displayParameters();
    manager.displayHistory();

    return 0;
}