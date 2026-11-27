#pragma once
#include <string>
#include <unordered_map>
#include "Account.h"

// Holds all accounts and handles operations that involve two accounts.
class Bank {
public:
    enum class TransferResult { Ok, InvalidAmount, SameAccount, RecipientNotFound, InsufficientFunds };

    void addAccount(Account acc) {
        std::string key = acc.cardNo();
        accounts_.emplace(std::move(key), std::move(acc));
    }

    Account* find(const std::string& cardNo) {
        auto it = accounts_.find(cardNo);
        return it == accounts_.end() ? nullptr : &it->second;
    }

    TransferResult transfer(Account& from, const std::string& toCard, double amount) {
        if (amount <= 0) return TransferResult::InvalidAmount;
        if (from.cardNo() == toCard) return TransferResult::SameAccount;
        Account* to = find(toCard);
        if (!to) return TransferResult::RecipientNotFound;
        if (!from.debit(amount)) return TransferResult::InsufficientFunds;
        to->credit(amount);
        return TransferResult::Ok;
    }

private:
    std::unordered_map<std::string, Account> accounts_;   // card number -> account
};
