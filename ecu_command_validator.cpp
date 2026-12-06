/**
 * @file ecu_command_validator.cpp
 * @author Gandla Bhargavi
 * @brief Validates incoming automotive ECU control commands.
 * @date 06-12-2026
 */

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

class Command {
public:
    string type;
    double value;
    unsigned int sequence;

    Command(string t, double v, unsigned int s)
        : type(t), value(v), sequence(s) {}
};

class CommandRule {
public:
    double minValue;
    double maxValue;

    CommandRule(double min, double max)
        : minValue(min), maxValue(max) {}

    virtual bool validate(double value) const = 0;

    virtual ~CommandRule() = default;
};

class RangeRule : public CommandRule {
public:
    RangeRule(double min, double max)
        : CommandRule(min, max) {}

    bool validate(double value) const override {
        return value >= minValue && value <= maxValue;
    }
};

class ECUCommandValidator {
private:
    unordered_map<string, RangeRule*> rules;
    unordered_map<string, unsigned int> lastSequence;

    int acceptedCount = 0;
    int rejectedCount = 0;

public:
    ECUCommandValidator() {
        rules["FAN_SPEED"] = new RangeRule(0, 100);
        rules["IDLE_RPM"] = new RangeRule(600, 1500);
        rules["THROTTLE"] = new RangeRule(0, 100);
    }

    bool validateCommand(const Command& command) {
        auto it = rules.find(command.type);

        if (it == rules.end()) {
            cout << command.type << ": Unknown command\n";
            rejectedCount++;
            return false;
        }

        if (!it->second->validate(command.value)) {
            cout << command.type << ": Invalid parameter\n";
            rejectedCount++;
            return false;
        }

        auto seq = lastSequence.find(command.type);

        if (seq != lastSequence.end() &&
            command.sequence <= seq->second) {
            cout << command.type << ": Invalid sequence number\n";
            rejectedCount++;
            return false;
        }

        lastSequence[command.type] = command.sequence;

        cout << command.type << ": Command accepted\n";
        acceptedCount++;
        return true;
    }

    void displayStatistics() const {
        cout << "\nAccepted commands: " << acceptedCount << endl;
        cout << "Rejected commands: " << rejectedCount << endl;
    }

    ~ECUCommandValidator() {
        for (auto& rule : rules) {
            delete rule.second;
        }
    }
};

int main() {
    ECUCommandValidator ecu;

    Command commands[] = {
        {"FAN_SPEED", 75, 1},
        {"IDLE_RPM", 900, 1},
        {"THROTTLE", 120, 1},
        {"FAN_SPEED", 80, 1},
        {"UNKNOWN", 50, 1},
        {"THROTTLE", 60, 2}
    };

    for (const auto& command : commands) {
        ecu.validateCommand(command);
    }

    ecu.displayStatistics();

    return 0;
}