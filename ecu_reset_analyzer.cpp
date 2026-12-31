/**
 * @file ecu_reset_analyzer.cpp
 * @author Gandla Bhargavi
 * @brief Automotive ECU Boot Reason and Reset Cause Analyzer
 * @date 01-01-2027
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

enum class ResetCause {
    PowerOn,
    Watchdog,
    Software,
    External,
    Brownout
};

string getResetCauseName(ResetCause cause) {
    switch (cause) {
        case ResetCause::PowerOn:
            return "Power-On Reset";

        case ResetCause::Watchdog:
            return "Watchdog Reset";

        case ResetCause::Software:
            return "Software Reset";

        case ResetCause::External:
            return "External Reset";

        case ResetCause::Brownout:
            return "Brownout Reset";
    }

    return "Unknown";
}

struct ResetEvent {
    int eventId;
    ResetCause cause;
    string description;
};

class ResetStorage {
public:
    virtual void save(const ResetEvent& event) = 0;

    virtual vector<ResetEvent> loadAll() const = 0;

    virtual ~ResetStorage() = default;
};

// Simulated persistent storage
class InMemoryResetStorage : public ResetStorage {
private:
    vector<ResetEvent> events;

public:
    void save(const ResetEvent& event) override {
        events.push_back(event);
    }

    vector<ResetEvent> loadAll() const override {
        return events;
    }
};

class EcuResetAnalyzer {
private:
    ResetStorage& storage;

    map<ResetCause, int> resetCounters;

    int nextEventId;

public:
    explicit EcuResetAnalyzer(ResetStorage& backend)
        : storage(backend), nextEventId(1) {

        // Restore previous reset history
        vector<ResetEvent> previousEvents = storage.loadAll();

        for (const auto& event : previousEvents) {
            resetCounters[event.cause]++;

            if (event.eventId >= nextEventId) {
                nextEventId = event.eventId + 1;
            }
        }
    }

    void recordReset(ResetCause cause) {

        ResetEvent event{
            nextEventId++,
            cause,
            getResetCauseName(cause)
        };

        storage.save(event);

        resetCounters[cause]++;

        cout << "Reset detected: "
             << event.description << '\n';
    }

    void displayHistory() const {

        cout << "\n--- ECU Reset History ---\n";

        vector<ResetEvent> events = storage.loadAll();

        if (events.empty()) {
            cout << "No reset history available.\n";
            return;
        }

        for (const auto& event : events) {
            cout << "Event ID: " << event.eventId
                 << " | Cause: " << event.description
                 << '\n';
        }
    }

    void displayStatistics() const {

        cout << "\n--- Reset Statistics ---\n";

        const ResetCause causes[] = {
            ResetCause::PowerOn,
            ResetCause::Watchdog,
            ResetCause::Software,
            ResetCause::External,
            ResetCause::Brownout
        };

        for (ResetCause cause : causes) {

            auto it = resetCounters.find(cause);

            int count = (it != resetCounters.end())
                            ? it->second
                            : 0;

            cout << getResetCauseName(cause)
                 << ": " << count << '\n';
        }
    }

    void analyzeWatchdogResets() const {

        auto it = resetCounters.find(ResetCause::Watchdog);

        int count = (it != resetCounters.end())
                        ? it->second
                        : 0;

        cout << "\n--- Watchdog Reset Analysis ---\n";

        if (count >= 3) {
            cout << "WARNING: Repeated watchdog resets detected!\n";
        } else if (count > 0) {
            cout << "Watchdog resets recorded: " << count << '\n';
        } else {
            cout << "No watchdog resets detected.\n";
        }
    }
};

int main() {

    InMemoryResetStorage persistentStorage;

    cout << "===== ECU FIRST BOOT =====\n";

    {
        EcuResetAnalyzer ecu(persistentStorage);

        ecu.recordReset(ResetCause::PowerOn);
        ecu.recordReset(ResetCause::Watchdog);
        ecu.recordReset(ResetCause::Software);
        ecu.recordReset(ResetCause::Watchdog);

        ecu.displayHistory();
        ecu.displayStatistics();
        ecu.analyzeWatchdogResets();
    }

    cout << "\n===== ECU RESTART =====\n";

    {
        // New analyzer restores previous reset information.
        EcuResetAnalyzer ecu(persistentStorage);

        ecu.recordReset(ResetCause::Brownout);
        ecu.recordReset(ResetCause::Watchdog);

        ecu.displayHistory();
        ecu.displayStatistics();
        ecu.analyzeWatchdogResets();
    }

    return 0;
}