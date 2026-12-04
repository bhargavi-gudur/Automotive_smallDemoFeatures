/**
 * @file ecu_diagnostic_snapshot.cpp
 * @author Gandla Bhargavi
 * @brief Captures and manages ECU diagnostic data snapshots.
 * @date 04-12-2026
 */

#include <iostream>
#include <iomanip>
#include <map>
#include <string>
#include <ctime>
#include <sstream>

using namespace std;

struct DiagnosticSnapshot {
    int snapshotId;
    string faultCode;
    string timestamp;
    map<string, double> operatingData;
};

class ISnapshotManager {
public:
    virtual bool captureSnapshot(
        int id,
        const string& faultCode,
        const map<string, double>& data) = 0;

    virtual bool retrieveSnapshot(int id) const = 0;
    virtual void displayAllSnapshots() const = 0;

    virtual ~ISnapshotManager() = default;
};

class ECUSnapshotManager : public ISnapshotManager {
private:
    map<int, DiagnosticSnapshot> snapshots;

    string getCurrentTimestamp() const {
        time_t currentTime = time(nullptr);

        tm* localTime = localtime(&currentTime);

        if (localTime == nullptr) {
            return "Timestamp unavailable";
        }

        ostringstream output;
        output << put_time(localTime, "%Y-%m-%d %H:%M:%S");

        return output.str();
    }

    void displaySnapshot(const DiagnosticSnapshot& snapshot) const {
        cout << "\nSnapshot ID: " << snapshot.snapshotId << '\n';
        cout << "Fault Code: " << snapshot.faultCode << '\n';
        cout << "Timestamp: " << snapshot.timestamp << '\n';

        cout << "Operating Data:\n";

        for (const auto& item : snapshot.operatingData) {
            cout << "  " << item.first
                 << ": " << item.second << '\n';
        }
    }

public:
    bool captureSnapshot(
        int id,
        const string& faultCode,
        const map<string, double>& data) override {

        if (id <= 0 || faultCode.empty() ||
            data.empty() || snapshots.find(id) != snapshots.end()) {

            cout << "Snapshot capture rejected: Invalid or duplicate ID/data\n";
            return false;
        }

        DiagnosticSnapshot snapshot{
            id,
            faultCode,
            getCurrentTimestamp(),
            data
        };

        snapshots.emplace(id, snapshot);

        cout << "Diagnostic snapshot captured: "
             << id << '\n';

        return true;
    }

    bool retrieveSnapshot(int id) const override {
        auto it = snapshots.find(id);

        if (it == snapshots.end()) {
            cout << "Snapshot not found: " << id << '\n';
            return false;
        }

        cout << "\n--- Retrieved Diagnostic Snapshot ---\n";
        displaySnapshot(it->second);

        return true;
    }

    void displayAllSnapshots() const override {
        cout << "\n--- All ECU Diagnostic Snapshots ---\n";

        if (snapshots.empty()) {
            cout << "No snapshots available.\n";
            return;
        }

        for (const auto& entry : snapshots) {
            displaySnapshot(entry.second);
        }

        cout << "\nTotal snapshots: "
             << snapshots.size() << '\n';
    }
};

int main() {
    ECUSnapshotManager manager;

    map<string, double> faultData1{
        {"VehicleSpeed_kmh", 65},
        {"EngineTemperature_C", 115},
        {"EngineRPM", 2500},
        {"ThrottlePosition_percent", 35}
    };

    map<string, double> faultData2{
        {"VehicleSpeed_kmh", 40},
        {"EngineTemperature_C", 98},
        {"EngineRPM", 1800},
        {"ThrottlePosition_percent", 20}
    };

    cout << "--- ECU Diagnostic Snapshot Simulation ---\n";

    manager.captureSnapshot(1001, "P0217", faultData1);
    manager.captureSnapshot(1002, "P0300", faultData2);

    // Duplicate ID test
    manager.captureSnapshot(1001, "P0100", faultData1);

    // Retrieve an existing snapshot
    manager.retrieveSnapshot(1001);

    // Retrieve an unknown snapshot
    manager.retrieveSnapshot(9999);

    manager.displayAllSnapshots();

    return 0;
}