/**
 * @file ecu_nvm_manager.cpp
 * @author Gandla Bhargavi
 * @brief Simulates persistent ECU NVM records and integrity validation.
 * @date 28-12-2026
 */

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdint>

using namespace std;

class NvmRecord {
private:
    int recordId;
    vector<uint8_t> data;
    uint8_t checksum;
    int writeCount;
    bool valid;

public:
    NvmRecord(int id, const vector<uint8_t>& value)
        : recordId(id),
          data(value),
          checksum(0),
          writeCount(1),
          valid(true) {

        updateChecksum();
    }

    static uint8_t calculateChecksum(
        const vector<uint8_t>& value) {

        unsigned int sum = 0;

        for (uint8_t byte : value) {
            sum += byte;
        }

        return static_cast<uint8_t>(sum % 256);
    }

    void updateChecksum() {
        checksum = calculateChecksum(data);
    }

    bool verifyChecksum() const {
        return checksum == calculateChecksum(data);
    }

    int getRecordId() const {
        return recordId;
    }

    int getWriteCount() const {
        return writeCount;
    }

    bool isValid() const {
        return valid && verifyChecksum();
    }

    void updateData(const vector<uint8_t>& newData) {
        data = newData;
        updateChecksum();
        ++writeCount;
        valid = true;
    }

    void display() const {
        cout << "Record ID: " << recordId << "\n";

        cout << "Data: ";

        for (uint8_t byte : data) {
            cout << static_cast<int>(byte) << " ";
        }

        cout << "\nChecksum: "
             << static_cast<int>(checksum) << "\n";

        cout << "Write Count: " << writeCount << "\n";

        cout << "Integrity: "
             << (isValid() ? "VALID" : "CORRUPTED")
             << "\n";
    }

    // Used only to simulate accidental data corruption.
    void simulateCorruption() {
        if (!data.empty()) {
            data[0] ^= 0x01;
        }
    }
};

class NvmManager {
private:
    unordered_map<int, NvmRecord> records;

public:
    bool writeRecord(int id, const vector<uint8_t>& data) {
        if (id <= 0 || data.empty()) {
            cout << "Write rejected: invalid record\n";
            return false;
        }

        auto it = records.find(id);

        if (it == records.end()) {
            records.emplace(
                piecewise_construct,
                forward_as_tuple(id),
                forward_as_tuple(id, data)
            );
        } else {
            it->second.updateData(data);
        }

        cout << "NVM write successful: Record "
             << id << "\n";

        return true;
    }

    bool readRecord(int id) const {
        auto it = records.find(id);

        if (it == records.end()) {
            cout << "Read failed: Record not found\n";
            return false;
        }

        if (!it->second.isValid()) {
            cout << "Read failed: Checksum mismatch\n";
            return false;
        }

        cout << "\nNVM RECORD DATA\n";
        it->second.display();

        return true;
    }

    bool simulateInterruptedWrite(
        int id,
        const vector<uint8_t>& newData) {

        auto it = records.find(id);

        if (it == records.end()) {
            cout << "Interrupted write failed: Record not found\n";
            return false;
        }

        // Simulate power loss before committing the new data.
        cout << "Power loss during write of Record "
             << id << "\n";

        cout << "Previous committed data preserved\n";

        return false;
    }

    bool corruptRecord(int id) {
        auto it = records.find(id);

        if (it == records.end()) {
            cout << "Corruption simulation failed: Record not found\n";
            return false;
        }

        it->second.simulateCorruption();

        cout << "Record " << id
             << " data corrupted for testing\n";

        return true;
    }

    void displayAllRecords() const {
        cout << "\nNVM STORAGE SUMMARY\n";
        cout << "------------------------------\n";

        for (const auto& entry : records) {
            cout << "Record ID: " << entry.first
                 << " | Writes: "
                 << entry.second.getWriteCount()
                 << " | Integrity: "
                 << (entry.second.isValid()
                     ? "VALID" : "CORRUPTED")
                 << "\n";
        }

        cout << "------------------------------\n";
    }
};

int main() {
    NvmManager nvm;

    // Store initial ECU configuration records.
    nvm.writeRecord(101, {10, 20, 30});
    nvm.writeRecord(102, {40, 50, 60});
    nvm.writeRecord(103, {70, 80, 90});

    // Read a stored record.
    nvm.readRecord(101);

    // Update an existing record.
    nvm.writeRecord(101, {15, 25, 35});

    // Simulate interrupted update.
    nvm.simulateInterruptedWrite(
        101, {100, 110, 120}
    );

    // Verify previous data remains available.
    nvm.readRecord(101);

    // Simulate data corruption.
    nvm.corruptRecord(102);

    // Detect corrupted data.
    nvm.readRecord(102);

    nvm.displayAllRecords();

    return 0;
}