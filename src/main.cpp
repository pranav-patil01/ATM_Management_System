#include "ATM.h"

int main() {
    Bank bank;
    // Demo accounts (card, name, PIN, balance)
    bank.addAccount(Account("1001", "Pranav", "1234", 50000));
    bank.addAccount(Account("1002", "Rahul",  "4321", 25000));

    ATM atm(bank);
    atm.run();
    return 0;
}
