/**
 * @file ecu_interrupt_load_analyzer.cpp
 * @author Gandla Bhargavi
 * @brief Analyzes interrupt frequency and CPU load in an automotive ECU.
 * @date 20-12-2026
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class InterruptSource {
private:
    string sourceName;
    int interruptCount;
    double isrExecutionTimeMs;

public:
    InterruptSource(const string& name,
                    int count,
                    double executionTime)
        : sourceName(name),
          interruptCount(count),
          isrExecutionTimeMs(executionTime) {}

    string getName() const {
        return sourceName;
    }

    double calculateFrequency(double observationTimeMs) const {
        return interruptCount / (observationTimeMs / 1000.0);
    }

    double calculateCpuLoad(double observationTimeMs) const {
        return (interruptCount * isrExecutionTimeMs /
                observationTimeMs) * 100.0;
    }

    void display(double observationTimeMs) const {
        cout << left << setw(20) << sourceName
             << right << setw(12) << interruptCount
             << setw(15) << fixed << setprecision(2)
             << calculateFrequency(observationTimeMs)
             << setw(15) << calculateCpuLoad(observationTimeMs)
             << "%\n";
    }
};

class InterruptLoadAnalyzer {
private:
    vector<InterruptSource> sources;
    double observationTimeMs;
    double highLoadThreshold;

public:
    InterruptLoadAnalyzer(double observationTime,
                          double threshold)
        : observationTimeMs(observationTime),
          highLoadThreshold(threshold) {}

    void addInterruptSource(const InterruptSource& source) {
        sources.push_back(source);
    }

    double calculateTotalLoad() const {
        double total = 0.0;

        for (const auto& source : sources) {
            total += source.calculateCpuLoad(observationTimeMs);
        }

        return total;
    }

    void analyze() const {
        cout << "\nAUTOMOTIVE ECU INTERRUPT LOAD REPORT\n";
        cout << "------------------------------------------------------\n";

        cout << left << setw(20) << "Interrupt Source"
             << right << setw(12) << "Count"
             << setw(15) << "Freq(Hz)"
             << setw(15) << "CPU Load"
             << "\n";

        for (const auto& source : sources) {
            source.display(observationTimeMs);
        }

        double totalLoad = calculateTotalLoad();

        cout << "------------------------------------------------------\n";

        cout << "Total Interrupt CPU Load: "
             << fixed << setprecision(2)
             << totalLoad << "%\n";

        if (totalLoad > 100.0) {
            cout << "Status: INTERRUPT LOAD EXCEEDS CPU CAPACITY\n";
        }
        else if (totalLoad >= highLoadThreshold) {
            cout << "Status: HIGH INTERRUPT LOAD\n";
        }
        else {
            cout << "Status: NORMAL INTERRUPT LOAD\n";
        }
    }
};

int main() {
    const double observationTime = 1000.0;

    InterruptLoadAnalyzer analyzer(observationTime, 30.0);

    analyzer.addInterruptSource(
        InterruptSource("Timer Interrupt", 100, 0.02));

    analyzer.addInterruptSource(
        InterruptSource("CAN Interrupt", 50, 0.05));

    analyzer.addInterruptSource(
        InterruptSource("ADC Interrupt", 80, 0.03));

    analyzer.addInterruptSource(
        InterruptSource("UART Interrupt", 40, 0.04));

    analyzer.analyze();

    return 0;
}