# ATM Management System (C++)

A console-based ATM simulator built with **C++17**, **Object-Oriented Programming** and the **STL**.

## Features
- Card number + PIN authentication (PIN stored as a hash)
- Balance inquiry
- Cash withdrawal (multiples of 100, max Rs. 20,000 per transaction)
- Fund transfer between accounts
- **Rate limiting:** 3 wrong PIN attempts lock the card for **30 seconds**

## Project Structure
```
atm-management-system/
├── include/
│   ├── Account.h   # account data, PIN check, debit/credit
│   ├── Bank.h      # account storage (unordered_map) + transfers
│   └── ATM.h       # menus, login, rate limiting
├── src/main.cpp    # demo accounts + program entry
├── Makefile
└── README.md
```

## Concepts Used
| Concept | Where |
|---|---|
| Classes, encapsulation | `Account`, `Bank`, `ATM` |
| `std::unordered_map` | accounts by card number, login state per card |
| `std::chrono` | 30-second lockout timer |
| `enum class` | transfer result handling |
| `std::hash` | PIN hashing (demo only) |

## Build & Run
```bash
make run
```
or manually:
```bash
g++ -std=c++17 -Iinclude src/main.cpp -o atm
./atm
```

## Demo Accounts
| Card | PIN | Name | Balance |
|---|---|---|---|
| 1001 | 1234 | Pranav | 50000 |
| 1002 | 4321 | Rahul | 25000 |

## How Rate Limiting Works
Each card number has a failed-attempt counter. After 3 wrong PINs the card is locked for 30 seconds (`steady_clock` timestamp). Login attempts during the lock show the remaining time. A successful login resets the counter.

## Possible Improvements
Save accounts to a file, transaction history, stronger PIN hashing with salt, unit tests.

## License
MIT
