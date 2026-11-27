#pragma once
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include "Bank.h"

// Console ATM: login (with rate limiting), balance, withdraw, transfer.
class ATM {
    using Clock = std::chrono::steady_clock;
    struct LoginState { int fails = 0; Clock::time_point lockUntil{}; };

    static constexpr int    MAX_ATTEMPTS  = 3;
    static constexpr int    LOCK_SECONDS  = 30;
    static constexpr double MAX_WITHDRAW  = 20000;
    static constexpr int    NOTE_MULTIPLE = 100;

public:
    explicit ATM(Bank& bank) : bank_(bank) {}

    void run() {
        std::cout << "===== Welcome to the ATM =====\n";
        while (true) {
            std::cout << "\n1. Login\n2. Exit\nChoice: ";
            std::string c = readLine();
            if (c == "1") {
                if (Account* acc = login()) session(*acc);
            } else if (c == "2") {
                std::cout << "Thank you. Goodbye!\n";
                return;
            } else std::cout << "Invalid choice.\n";
        }
    }

private:
    Bank& bank_;
    std::unordered_map<std::string, LoginState> states_;   // rate-limit state per card number

    static std::string readLine() {
        std::string s;
        if (!std::getline(std::cin, s)) { std::cout << "\n"; std::exit(0); }
        return s;
    }

    static double readAmount(const std::string& prompt) {
        std::cout << prompt;
        try { return std::stod(readLine()); } catch (...) { return -1; }
    }

    static void printMoney(double v) { std::cout << "Rs. " << std::fixed << std::setprecision(2) << v; }

    // Authentication with rate limiting: 3 wrong PINs -> 30-second lock on that card.
    Account* login() {
        std::cout << "Card number: ";
        std::string card = readLine();
        LoginState& st = states_[card];          // tracked even for unknown cards
        auto now = Clock::now();

        if (st.lockUntil > now) {
            auto left = std::chrono::duration_cast<std::chrono::seconds>(st.lockUntil - now).count() + 1;
            std::cout << "Card locked. Try again in " << left << " seconds.\n";
            return nullptr;
        }

        std::cout << "PIN: ";
        std::string pin = readLine();
        Account* acc = bank_.find(card);

        if (acc && acc->checkPin(pin)) { st = LoginState{}; return acc; }

        if (++st.fails >= MAX_ATTEMPTS) {
            st.fails = 0;
            st.lockUntil = now + std::chrono::seconds(LOCK_SECONDS);
            std::cout << "Too many failed attempts. Locked for " << LOCK_SECONDS << " seconds.\n";
        } else {
            std::cout << "Invalid card or PIN. Attempts left: " << (MAX_ATTEMPTS - st.fails) << "\n";
        }
        return nullptr;
    }

    void session(Account& acc) {
        std::cout << "\nWelcome, " << acc.holder() << "!\n";
        while (true) {
            std::cout << "\n1. Balance Inquiry\n2. Cash Withdrawal\n3. Fund Transfer\n4. Logout\nChoice: ";
            std::string c = readLine();
            if (c == "1")      { std::cout << "Balance: "; printMoney(acc.balance()); std::cout << "\n"; }
            else if (c == "2") withdraw(acc);
            else if (c == "3") transfer(acc);
            else if (c == "4") { std::cout << "Logged out.\n"; return; }
            else std::cout << "Invalid choice.\n";
        }
    }

    void withdraw(Account& acc) {
        double amt = readAmount("Withdraw amount: ");
        if (amt <= 0 || std::fmod(amt, NOTE_MULTIPLE) != 0) { std::cout << "Enter a positive amount in multiples of " << NOTE_MULTIPLE << ".\n"; return; }
        if (amt > MAX_WITHDRAW) { std::cout << "Limit per withdrawal is Rs. " << MAX_WITHDRAW << ".\n"; return; }
        if (!acc.debit(amt))   { std::cout << "Insufficient balance.\n"; return; }
        std::cout << "Please collect your cash. Balance: "; printMoney(acc.balance()); std::cout << "\n";
    }

    void transfer(Account& acc) {
        std::cout << "Recipient card number: ";
        std::string to = readLine();
        double amt = readAmount("Transfer amount: ");
        using R = Bank::TransferResult;
        switch (bank_.transfer(acc, to, amt)) {
            case R::Ok:                std::cout << "Transfer successful. Balance: "; printMoney(acc.balance()); std::cout << "\n"; break;
            case R::InvalidAmount:     std::cout << "Invalid amount.\n"; break;
            case R::SameAccount:       std::cout << "Cannot transfer to your own account.\n"; break;
            case R::RecipientNotFound: std::cout << "Recipient account not found.\n"; break;
            case R::InsufficientFunds: std::cout << "Insufficient balance.\n"; break;
        }
    }
};
