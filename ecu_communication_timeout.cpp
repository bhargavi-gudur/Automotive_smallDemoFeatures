/**
 * @file ecu_communication_timeout.cpp
 * @author Gandla Bhargavi
 * @brief Monitors ECU message arrival intervals and communication timeouts.
 * @date 05-12-2026
 */

#include <iostream>
#include <map>
#include <string>

using namespace std;

struct MessageMonitor {
    string messageName;
    long long timeoutMs;
    long long lastArrivalMs = 0;
    int timeoutCount = 0;
    int recoveryCount = 0;
    bool received = false;
    bool timedOut = false;
};

class ICommunicationMonitor {
public:
    virtual bool registerMessage(
        const string& name, long long timeoutMs) = 0;

    virtual bool receiveMessage(
        const string& name, long long currentTimeMs) = 0;

    virtual void checkTimeouts(long long currentTimeMs) = 0;
    virtual void displayStatus() const = 0;

    virtual ~ICommunicationMonitor() = default;
};

class ECUCommunicationMonitor : public ICommunicationMonitor {
private:
    map<string, MessageMonitor> messages;

public:
    bool registerMessage(
        const string& name, long long timeoutMs) override {

        if (name.empty() || timeoutMs <= 0 ||
            messages.find(name) != messages.end()) {

            cout << "Registration rejected: " << name << '\n';
            return false;
        }

        messages.emplace(
            name,
            MessageMonitor{name, timeoutMs}
        );

        cout << "Message registered: " << name
             << " | Timeout: " << timeoutMs << " ms\n";

        return true;
    }

    bool receiveMessage(
        const string& name, long long currentTimeMs) override {

        auto it = messages.find(name);

        if (it == messages.end() || currentTimeMs < 0) {
            cout << "Message rejected: Invalid message or time\n";
            return false;
        }

        MessageMonitor& monitor = it->second;

        // Ignore timestamps that move backwards.
        if (monitor.received &&
            currentTimeMs < monitor.lastArrivalMs) {

            cout << "Message rejected: Timestamp moved backwards for "
                 << name << '\n';
            return false;
        }

        if (monitor.timedOut) {
            monitor.timedOut = false;
            ++monitor.recoveryCount;

            cout << "Communication recovered: "
                 << name << '\n';
        }

        monitor.lastArrivalMs = currentTimeMs;
        monitor.received = true;

        cout << "Message received: " << name
             << " at " << currentTimeMs << " ms\n";

        return true;
    }

    void checkTimeouts(long long currentTimeMs) override {
        cout << "\n--- Timeout Check at "
             << currentTimeMs << " ms ---\n";

        if (currentTimeMs < 0) {
            cout << "Invalid monitoring time.\n";
            return;
        }

        for (auto& entry : messages) {
            MessageMonitor& monitor = entry.second;

            if (!monitor.received || monitor.timedOut) {
                continue;
            }

            long long elapsed =
                currentTimeMs - monitor.lastArrivalMs;

            if (elapsed >= monitor.timeoutMs) {
                monitor.timedOut = true;
                ++monitor.timeoutCount;

                cout << "TIMEOUT: " << monitor.messageName
                     << " | Elapsed: " << elapsed
                     << " ms\n";
            }
        }
    }

    void displayStatus() const override {
        cout << "\n--- ECU Communication Status ---\n";

        for (const auto& entry : messages) {
            const MessageMonitor& monitor = entry.second;

            string status;

            if (!monitor.received) {
                status = "WAITING";
            } else if (monitor.timedOut) {
                status = "TIMEOUT";
            } else {
                status = "ACTIVE";
            }

            cout << "Message: " << monitor.messageName
                 << " | Status: " << status
                 << " | Timeout count: " << monitor.timeoutCount
                 << " | Recovery count: " << monitor.recoveryCount
                 << '\n';
        }
    }
};

int main() {
    ECUCommunicationMonitor monitor;

    monitor.registerMessage("EngineStatus", 100);
    monitor.registerMessage("VehicleSpeed", 200);
    monitor.registerMessage("BrakeStatus", 150);

    cout << "\n--- Initial Message Reception ---\n";

    monitor.receiveMessage("EngineStatus", 0);
    monitor.receiveMessage("VehicleSpeed", 0);
    monitor.receiveMessage("BrakeStatus", 0);

    monitor.checkTimeouts(120);

    // BrakeStatus reaches its timeout at 150 ms.
    monitor.checkTimeouts(160);

    // EngineStatus has already timed out; this checks
    // that repeated timeout notifications are suppressed.
    monitor.checkTimeouts(180);

    // EngineStatus arrives again and recovers.
    monitor.receiveMessage("EngineStatus", 190);

    // VehicleSpeed reaches its timeout at 200 ms.
    monitor.checkTimeouts(200);

    monitor.displayStatus();

    return 0;
}
    