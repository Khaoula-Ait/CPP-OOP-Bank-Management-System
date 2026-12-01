# 🏦 Object-Oriented Banking & Currency Exchange System (C++)

A modular, menu-driven console banking and currency exchange system built in **C++** using Object-Oriented Programming (OOP), custom file-based persistence, bitwise role permissions, and text encryption/decryption.

## ✨ Key Features

- **Authentication & Access Control:** Login system with failed-attempt lockout, login activity logging (`LoginRegister.txt`), and bitwise permission flags (`clsUser`).
- **Client Management:** Add, find, update, delete, and list bank clients with input validation and object state modes (`clsBankClient`).
- **Transactions & Transfer Audit Log:** Deposits, withdrawals, total balance calculation (including number-to-words conversion), client-to-client transfers, and transfer history logging (`RegisterTransfers.txt`).
- **Currency Exchange & Calculator:** Browse currencies from `Currencies.txt`, search by code or country, update exchange rates, and convert amounts via USD (`clsCurrency`, `clsCurrencyCalculatorScreen`).
- **Reusable Utility Library:** Custom date/calendar/business-day class (`clsDate`), string manipulation (`clsString`), input validation (`clsValidateInput`), and helpers (`clsUtil`).

## 🏗️ Architecture

- **Core Domain & Data Layer:** `clsPerson`, `Interfacecommunication`, `clsBankClient`, `clsUser`, `clsCurrency`, `clsGlobale`
- **Utility & Validation Layer:** `clsDate`, `clsString`, `clsUtil`, `clsValidateInput`
- **UI / Screen Layer:** `clsScreen`, `clsLoginScreen`, `clsMainScreen`, plus dedicated Client, User, and Currency screen classes

## 🛠️ Tech Stack
- **Language:** C++
- **IDE:** Microsoft Visual Studio
- **Persistence:** Delimited text files (`#//#`) with basic cipher encoding for sensitive fields
