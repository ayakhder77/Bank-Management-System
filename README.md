# 🏦 Bank System

A console-based bank management system written in **C++** using Object-Oriented Programming, built with Visual Studio.

## ✨ Features

### 🔑 Login
- Login screen

### 👤 Client Management
- Show all clients
- Add, update, delete and find a client

### 💰 Transactions
- Deposit
- Withdraw
- Transfer between accounts
- View total balances
- View the transfer log

### 🔐 User Management
- List all users
- Add, update, delete and find a user
- Users register log

### 💱 Currency Exchange
- List currencies
- Find a currency
- Update a currency rate
- Currency calculator

## 🗂️ Project Structure

```
Bank_System/
│   
├── main.cpp
├── clsGlobal.cpp
├── InterfaceCommunication.cpp
│   # Core classes
├── clsPerson.cpp
├── clsBankClient.cpp
├── clsUser.cpp
├── clsCurrency.cpp
│   # Screens
├── clsScreen.cpp
├── clsLogin.cpp
├── clsMainScreen.cpp
├── clsShowClients.cpp
├── clsAddClient.cpp
├── clsUpdateClient.cpp
├── clsDeleteClient.cpp
├── clsFindClient.cpp
├── clsTransactionScreen.cpp
├── clsDeposit.cpp
├── clsWithdraw.cpp
├── clsTransfer.cpp
├── clsTotalBalance.cpp
├── clsTranferLog.cpp
├── clsManageUsers.cpp
├── clsListUsers.cpp
├── clsAddUser.cpp
├── clsUpdateUser.cpp
├── clsDeleteUser.cpp
├── clsFindUser.cpp
├── clsUsersregister.cpp
├── clsMainCurrencyScreen.cpp
├── clsListCCurrency.cpp
├── clsFindCurrency.cpp
├── clsUpdateCurrencyRate.cpp
├── clsCurrencyCalculator.cpp
│   # Data files
├── Clients.txt
├── users.txt
├── currency.txt
├── transferlog.txt
└── usersregisterd.txt
```

## 🚀 Getting Started

### Run
1. Clone  this repository
```bash
git clone [https://github.com/ayakhder77/Bank-Management-System.git](https://github.com/ayakhder77/Bank-Management-System.git) 

2. Open `Bank_System.vcxproj` in Visual Studio.
3. Press `Ctrl + F5` to build and run.

