# 🏦 Object-Oriented Banking & Currency Exchange System (C++)

A modular, menu-driven console banking and currency exchange system built in **C++** using Object-Oriented Programming (OOP), custom file-based persistence, bitwise role permissions, and text encryption/decryption.

## ✨ Key Features

- **Authentication & Access Control:** Login system with failed-attempt lockout, login activity logging (`LoginRegister.txt`), and bitwise permission flags (`clsUser`)[cite: 35, 48, 54].
- **Client Management:** Add, find, update, delete, and list bank clients with input validation and object state modes (`clsBankClient`)[cite: 8, 10, 11, 26, 29, 45].
- **Transactions & Transfer Audit Log:** Deposits, withdrawals, total balance calculation (including number-to-words conversion), client-to-client transfers, and transfer history logging (`RegisterTransfers.txt`)[cite: 10, 28, 41, 43, 44, 51, 55].
- **Currency Exchange & Calculator:** Browse currencies from `Currencies.txt`, search by code or country, update exchange rates, and convert amounts via USD (`clsCurrency`, `clsCurrencyCalculatorScreen`)[cite: 12, 13, 14, 30, 46, 52].
- **Reusable Utility Library:** Custom date/calendar/business-day class (`clsDate`), string manipulation (`clsString`), input validation (`clsValidateInput`), and helpers (`clsUtil`)[cite: 25, 40, 49, 50].

## 🏗️ Architecture

- **Core Domain & Data Layer:** `clsPerson`, `Interfacecommunication`, `clsBankClient`, `clsUser`, `clsCurrency`, `clsGlobale`[cite: 10, 13, 32, 38, 48, 53]
- **Utility & Validation Layer:** `clsDate`, `clsString`, `clsUtil`, `clsValidateInput`[cite: 25, 40, 49, 50]
- **UI / Screen Layer:** `clsScreen`, `clsLoginScreen`, `clsMainScreen`, plus dedicated Client, User, and Currency screen classes[cite: 15, 35, 36, 39, 59]

## 🛠️ Tech Stack
- **Language:** C++
- **IDE:** Microsoft Visual Studio
- **Persistence:** Delimited text files (`#//#`) with basic cipher encoding for sensitive fields[cite: 10, 48, 49]
