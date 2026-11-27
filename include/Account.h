#pragma once
#include <functional>
#include <string>

// Represents one bank account. PIN is stored as a hash, never as plain text.
class Account {
public:
    Account(std::string cardNo, std::string holder, const std::string& pin, double balance)
        : cardNo_(std::move(cardNo)), holder_(std::move(holder)),
          pinHash_(std::hash<std::string>{}(pin)), balance_(balance) {}

    const std::string& cardNo() const { return cardNo_; }
    const std::string& holder() const { return holder_; }
    double balance() const { return balance_; }

    bool checkPin(const std::string& pin) const {
        return std::hash<std::string>{}(pin) == pinHash_;
    }

    bool debit(double amount) {
        if (amount <= 0 || amount > balance_) return false;
        balance_ -= amount;
        return true;
    }

    void credit(double amount) { if (amount > 0) balance_ += amount; }

private:
    std::string cardNo_, holder_;
    size_t pinHash_;   // demo only: use bcrypt/argon2 + salt in real systems
    double balance_;
};
