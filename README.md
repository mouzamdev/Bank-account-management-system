# Bank Account System

A console-based C++ banking application built with object-oriented programming. Accounts are saved to a text file and protected by a 4-digit PIN.

## Features
- Open accounts with an auto-generated account number
- Deposit, withdraw and transfer money
- Check balance with PIN verification
- List all accounts
- Data persists between runs

## Concepts used
Classes and encapsulation, vectors, file handling, string streams, input validation.

## Build and run
```
g++ main.cpp -o bank
./bank
```
On Windows, run `bank.exe`.

## Data format
Accounts are stored in `accounts.txt` as comma-separated lines:
`number,holder,pin,balance`
