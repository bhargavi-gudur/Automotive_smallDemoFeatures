/**
 * @file dtc_persistence_manager.cpp
 * @author Gandla Bhargavi
 * @brief Automotive ECU Diagnostic Trouble Code Persistence Manager
 * @date 29-12-2026
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

enum class DtcStatus {
    Pending,
    Confirmed,
    Cleared
};

string statusToString(DtcStatus status) {
    switch (status) {
        case DtcStatus::Pending:   return "Pending";
        case DtcStatus::Confirmed: return "Confirmed";
        case DtcStatus::Cleared:  return "Cleared";
    }
    return "Unknown";
}

struct DtcRecord {
    string code;
    string description;
    int occurrenceCount;
    DtcStatus status;
    bool active;
};

// Abstract storage interface
class StorageBackend {
public:
    virtual void save(const DtcRecord& record) = 0;
    virtual vector<DtcRecord> loadAll() const = 0;

    virtual ~StorageBackend() = default;
};

// Simulated non-volatile memory
class InMemoryNvm : public StorageBackend {
private:
    map<string, DtcRecord> records;

public:
    void save(const DtcRecord& record) override {
        records[record.code] = record;
    }

    vector<DtcRecord> loadAll() const override {
        vector<DtcRecord> result;

        for (const auto& item : records) {
            result.push_back(item.second);
        }

        return result;
    }
};

// Runtime DTC manager
class DtcManager {
private:
    map<string, DtcRecord> runtimeRecords;
    StorageBackend& storage;

public:
    explicit DtcManager(StorageBackend& backend)
        : storage(backend) {

        // Restore records from persistent storage
        for (const auto& record : storage.loadAll()) {
            runtimeRecords[record.code] = record;
        }
    }

    void reportFault(const string& code,
                     const string& description) {

        auto it = runtimeRecords.find(code);

        if (it == runtimeRecords.end()) {
            DtcRecord record{
                code,
                description,
                1,
                DtcStatus::Pending,
                true
            };

            runtimeRecords[code] = record;
        } else {
            DtcRecord& record = it->second;

            record.occurrenceCount++;
            record.active = true;
            record.status =
                (record.occurrenceCount >= 2)
                ? DtcStatus::Confirmed
                : DtcStatus::Pending;
        }

        storage.save(runtimeRecords.at(code));

        cout << "Fault recorded: " << code << '\n';
    }

    void clearFault(const string& code) {
        auto it = runtimeRecords.find(code);

        if (it == runtimeRecords.end()) {
            cout << "DTC not found: " << code << '\n';
            return;
        }

        it->second.active = false;
        it->second.status = DtcStatus::Cleared;

        storage.save(it->second);

        cout << "DTC cleared: " << code << '\n';
    }

    void displayAll() const {
        cout << "\n--- DTC Records ---\n";

        if (runtimeRecords.empty()) {
            cout << "No DTC records available.\n";
            return;
        }

        for (const auto& item : runtimeRecords) {
            const DtcRecord& record = item.second;

            cout << "Code: " << record.code << '\n';
            cout << "Description: " << record.description << '\n';
            cout << "Occurrences: " << record.occurrenceCount << '\n';
            cout << "Status: " << statusToString(record.status) << '\n';
            cout << "Active: "
                 << (record.active ? "Yes" : "No") << "\n\n";
        }
    }
};

int main() {
    // This storage object survives the simulated ECU restart.
    InMemoryNvm nvm;

    cout << "=== ECU Runtime 1 ===\n";

    {
        DtcManager manager(nvm);

        manager.reportFault(
            "P0101", "Mass Air Flow Sensor Range Fault"
        );

        manager.reportFault(
            "P0101", "Mass Air Flow Sensor Range Fault"
        );

        manager.displayAll();
    }

    // The first runtime manager is destroyed.
    cout << "\n=== Simulated ECU Restart ===\n";

    {
        // New manager restores records from the same NVM.
        DtcManager manager(nvm);

        cout << "Restored records after restart:\n";
        manager.displayAll();

        manager.clearFault("P0101");

        cout << "After clearing the fault:\n";
        manager.displayAll();
    }

    cout << "\n=== Second Simulated Restart ===\n";

    {
        DtcManager manager(nvm);

        cout << "Restored cleared status:\n";
        manager.displayAll();
    }

    return 0;
}