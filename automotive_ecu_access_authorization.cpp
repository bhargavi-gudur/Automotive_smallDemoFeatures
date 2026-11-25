/**
 * @file automotive_ecu_access_authorization.cpp
 * @author Gandla Bhargavi
 * @brief Simulates ECU user authorization and temporary account lockout.
 * @date 25-11-2026
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

enum class AccessLevel {
    GUEST,
    TECHNICIAN,
    ENGINEER
};

enum class DiagnosticOperation {
    READ_VEHICLE_STATUS,
    READ_DTC,
    RUN_DIAGNOSTIC,
    UPDATE_ECU_CONFIG,
    START_FIRMWARE_UPDATE
};

struct User {
    std::string username;
    std::string password; // Demo only: never store plaintext passwords in production.
    AccessLevel level;
    int failedAttempts = 0;
    int lockedUntilMs = 0;
};

class AuthorizationInterface {
public:
    virtual bool authenticate(
        const std::string& username,
        const std::string& password,
        int timestampMs
    ) = 0;

    virtual void executeOperation(
        DiagnosticOperation operation,
        int timestampMs
    ) = 0;

    virtual void printAuditLog() const = 0;

    virtual ~AuthorizationInterface() = default;
};

class ECUAccessManager : public AuthorizationInterface {
private:
    std::map<std::string, User> users;
    std::vector<std::string> auditLog;

    std::string activeUser;
    int currentTimeMs = 0;

    const int maximumAttempts = 3;
    const int lockoutDurationMs = 30000;

    bool validateTimestamp(int timestampMs) {
        if (timestampMs < currentTimeMs) {
            std::cout << "Rejected: invalid or out-of-order timestamp.\n";
            return false;
        }

        currentTimeMs = timestampMs;
        return true;
    }

    std::string levelToString(AccessLevel level) const {
        switch (level) {
            case AccessLevel::GUEST:
                return "GUEST";
            case AccessLevel::TECHNICIAN:
                return "TECHNICIAN";
            case AccessLevel::ENGINEER:
                return "ENGINEER";
        }

        return "UNKNOWN";
    }

    std::string operationToString(
        DiagnosticOperation operation
    ) const {
        switch (operation) {
            case DiagnosticOperation::READ_VEHICLE_STATUS:
                return "READ_VEHICLE_STATUS";
            case DiagnosticOperation::READ_DTC:
                return "READ_DTC";
            case DiagnosticOperation::RUN_DIAGNOSTIC:
                return "RUN_DIAGNOSTIC";
            case DiagnosticOperation::UPDATE_ECU_CONFIG:
                return "UPDATE_ECU_CONFIG";
            case DiagnosticOperation::START_FIRMWARE_UPDATE:
                return "START_FIRMWARE_UPDATE";
        }

        return "UNKNOWN";
    }

    bool isAuthorized(
        AccessLevel level,
        DiagnosticOperation operation
    ) const {
        if (operation == DiagnosticOperation::READ_VEHICLE_STATUS) {
            return true;
        }

        if (level == AccessLevel::GUEST) {
            return false;
        }

        if (operation == DiagnosticOperation::READ_DTC ||
            operation == DiagnosticOperation::RUN_DIAGNOSTIC) {
            return true;
        }

        return level == AccessLevel::ENGINEER &&
            (operation == DiagnosticOperation::UPDATE_ECU_CONFIG ||
             operation == DiagnosticOperation::START_FIRMWARE_UPDATE);
    }

public:
    void addUser(
        const std::string& username,
        const std::string& password,
        AccessLevel level
    ) {
        if (username.empty() || password.empty() ||
            users.find(username) != users.end()) {
            std::cout << "User registration rejected: "
                      << username << '\n';
            return;
        }

        users.emplace(
            username,
            User{username, password, level}
        );

        std::cout << "User registered: " << username
                  << " | Access: " << levelToString(level) << '\n';
    }

    bool authenticate(
        const std::string& username,
        const std::string& password,
        int timestampMs
    ) override {
        if (!validateTimestamp(timestampMs)) {
            return false;
        }

        // A new login attempt ends any previous simulated login.
        activeUser.clear();

        auto it = users.find(username);

        if (it == users.end()) {
            std::cout << "Login rejected: unknown user.\n";
            auditLog.push_back("Rejected login: unknown user");
            return false;
        }

        User& user = it->second;

        if (timestampMs < user.lockedUntilMs) {
            std::cout << "Account locked: " << username
                      << " | Retry after "
                      << user.lockedUntilMs << " ms\n";

            auditLog.push_back("Locked login attempt: " + username);
            return false;
        }

        // Expired lockout: reset the failure counter.
        if (user.lockedUntilMs > 0) {
            user.lockedUntilMs = 0;
            user.failedAttempts = 0;
        }

        if (password == user.password) {
            user.failedAttempts = 0;
            activeUser = username;

            std::cout << "Login successful: " << username
                      << " | Access: "
                      << levelToString(user.level) << '\n';

            auditLog.push_back("Login successful: " + username);
            return true;
        }

        ++user.failedAttempts;

        std::cout << "Invalid password for " << username
                  << " | Failed attempts: "
                  << user.failedAttempts << '\n';

        auditLog.push_back("Failed login: " + username);

        if (user.failedAttempts >= maximumAttempts) {
            user.lockedUntilMs = timestampMs + lockoutDurationMs;

            std::cout << "Account locked for "
                      << lockoutDurationMs / 1000
                      << " seconds.\n";

            auditLog.push_back("Account locked: " + username);
        }

        return false;
    }

    void executeOperation(
        DiagnosticOperation operation,
        int timestampMs
    ) override {
        if (!validateTimestamp(timestampMs)) {
            return;
        }

        std::cout << "\nOperation: "
                  << operationToString(operation) << '\n';

        if (activeUser.empty()) {
            std::cout << "Access denied: no authenticated user.\n";
            auditLog.push_back("Denied operation: no active user");
            return;
        }

        const User& user = users.at(activeUser);

        if (isAuthorized(user.level, operation)) {
            std::cout << "Access granted to " << activeUser << ".\n";
            auditLog.push_back(
                "Granted: " + activeUser + " - " +
                operationToString(operation)
            );
        } else {
            std::cout << "Access denied to " << activeUser << ".\n";
            auditLog.push_back(
                "Denied: " + activeUser + " - " +
                operationToString(operation)
            );
        }
    }

    void logout(int timestampMs) {
        if (!validateTimestamp(timestampMs)) {
            return;
        }

        if (activeUser.empty()) {
            std::cout << "No active user to log out.\n";
            return;
        }

        std::cout << "User logged out: " << activeUser << '\n';
        auditLog.push_back("Logout: " + activeUser);
        activeUser.clear();
    }

    void printAuditLog() const override {
        std::cout << "\n===== ECU ACCESS AUDIT LOG =====\n";

        for (const std::string& entry : auditLog) {
            std::cout << "- " << entry << '\n';
        }

        std::cout << "================================\n";
    }
};

int main() {
    ECUAccessManager concreteManager;
    AuthorizationInterface& manager = concreteManager;

    std::cout << "Automotive ECU Access Authorization Manager\n\n";

    concreteManager.addUser(
        "guest01", "guest123", AccessLevel::GUEST
    );

    concreteManager.addUser(
        "tech01", "tech123", AccessLevel::TECHNICIAN
    );

    concreteManager.addUser(
        "engineer01", "eng123", AccessLevel::ENGINEER
    );

    std::cout << "\n--- Technician login attempts ---\n";

    manager.authenticate("tech01", "wrong1", 0);
    manager.authenticate("tech01", "wrong2", 1000);
    manager.authenticate("tech01", "wrong3", 2000);

    std::cout << "\n--- Engineer login ---\n";

    manager.authenticate("engineer01", "eng123", 3000);

    manager.executeOperation(
        DiagnosticOperation::UPDATE_ECU_CONFIG, 3100
    );

    manager.executeOperation(
        DiagnosticOperation::START_FIRMWARE_UPDATE, 3200
    );

    std::cout << "\n--- Technician login after lockout expires ---\n";

    manager.authenticate("tech01", "tech123", 32000);

    manager.executeOperation(
        DiagnosticOperation::RUN_DIAGNOSTIC, 32100
    );

    manager.executeOperation(
        DiagnosticOperation::UPDATE_ECU_CONFIG, 32200
    );

    manager.logout(32300);

    manager.printAuditLog();

    return 0;
}