/**
 * @file ecu_signal_database.cpp
 * @author Gandla Bhargavi
 * @brief Stores ECU signal definitions and converts raw values.
 * @date 01-12-2026
 */

#include <iostream>
#include <iomanip>
#include <map>
#include <string>

using namespace std;

enum class SignalType {
    INTEGER,
    FLOAT
};

string typeToString(SignalType type) {
    return (type == SignalType::INTEGER) ? "INTEGER" : "FLOAT";
}

// Stores the metadata of one ECU signal.
struct SignalDefinition {
    string name;
    string unit;
    SignalType dataType;
    double scale;
    double offset;
    double minRaw;
    double maxRaw;
};

class ISignalDatabase {
public:
    virtual bool registerSignal(const SignalDefinition& signal) = 0;
    virtual bool convertSignal(const string& name, double rawValue) const = 0;
    virtual void displaySignals() const = 0;

    virtual ~ISignalDatabase() = default;
};

class ECUSignalDatabase : public ISignalDatabase {
private:
    map<string, SignalDefinition> signals;

public:
    bool registerSignal(const SignalDefinition& signal) override {
        if (signal.name.empty() ||
            signal.scale == 0 ||
            signal.minRaw > signal.maxRaw ||
            signals.find(signal.name) != signals.end()) {
            cout << "Registration failed: " << signal.name << '\n';
            return false;
        }

        signals.emplace(signal.name, signal);

        cout << "Signal registered: " << signal.name << '\n';
        return true;
    }

    bool convertSignal(const string& name,
                       double rawValue) const override {
        auto it = signals.find(name);

        if (it == signals.end()) {
            cout << "Error: Unknown signal " << name << '\n';
            return false;
        }

        const SignalDefinition& signal = it->second;

        if (rawValue < signal.minRaw || rawValue > signal.maxRaw) {
            cout << "Error: Raw value out of range for "
                 << name << '\n';
            return false;
        }

        double physicalValue =
            (rawValue * signal.scale) + signal.offset;

        cout << fixed << setprecision(2);
        cout << name << " | Raw: " << rawValue
             << " | Physical: " << physicalValue
             << " " << signal.unit << '\n';

        return true;
    }

    void displaySignals() const override {
        cout << "\n--- ECU Signal Database ---\n";

        for (const auto& entry : signals) {
            const SignalDefinition& signal = entry.second;

            cout << "Name: " << signal.name
                 << " | Type: " << typeToString(signal.dataType)
                 << " | Unit: " << signal.unit
                 << " | Scale: " << signal.scale
                 << " | Offset: " << signal.offset
                 << " | Raw range: " << signal.minRaw
                 << " to " << signal.maxRaw << '\n';
        }
    }
};

int main() {
    ECUSignalDatabase database;

    database.registerSignal({
        "VehicleSpeed", "km/h", SignalType::INTEGER,
        0.1, 0.0, 0.0, 2500.0
    });

    database.registerSignal({
        "EngineTemperature", "C", SignalType::INTEGER,
        1.0, -40.0, 0.0, 215.0
    });

    database.registerSignal({
        "FuelLevel", "%", SignalType::FLOAT,
        0.5, 0.0, 0.0, 200.0
    });

    cout << "\n--- Signal Conversion ---\n";

    database.convertSignal("VehicleSpeed", 850);
    database.convertSignal("EngineTemperature", 105);
    database.convertSignal("FuelLevel", 120);

    // Invalid raw value
    database.convertSignal("VehicleSpeed", 3000);

    // Unknown signal
    database.convertSignal("OilPressure", 50);

    database.displaySignals();

    return 0;
}