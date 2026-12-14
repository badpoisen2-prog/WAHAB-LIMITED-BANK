 WAHAB LIMITED BANK
  Banking Management System — C++ Console Application

 1. Project Overview

WAHAB LIMITED BANK is a simple, menu-driven banking management system developed using C++ as a Programming Fundamentals group project.

The program allows users to create bank accounts, log in using their account number and PIN, check their balance, deposit and withdraw money, transfer money to other accounts, and view their transaction history.

The project uses basic C++ programming concepts and file handling to store account information so that it remains available when the program is closed and run again.

 2. Features

- Create a new bank account.
- Generate a unique account number.
- Log in using an account number and PIN.
- Check the current account balance.
- Deposit money.
- Withdraw money.
- Transfer money between different accounts.
- View transaction history.
- Save account information in text files.
- Load previously saved accounts when the program starts.
- Logout and return to the main menu.

 3. Technologies and Concepts Used

  Programming Language: C++

  Libraries Used:**
- `iostream` — Input and output operations.
- `fstream` — Reading from and writing to files.
- `string` — Handling customer names and text data.

  Programming Concepts:
- Variables and data types
- Arrays
- Strings
- Functions
- If-else statements
- Switch statements
- For and while loops
- File handling

 4. Project Files

The repository contains the following main files:

| File Name | Purpose |
|---|---|
| `WAHAB_LIMITED_BANK.cpp` | Main C++ source code of the project. |
| `README.md` | Project description and instructions. |
| `account_list.txt` | Stores the account numbers of registered accounts. |
| `account_1004.txt` | Stores the details and transaction history of account 1004. |
| `account_1005.txt` | Stores the details and transaction history of account 1005. |

 Note: The account text files are created automatically by the program when accounts are registered. The account numbers in the examples are sample names; actual files depend on the accounts created.

 5. How to Compile and Run

 Requirements
- A C++ compiler, such as GCC (g++).
- Dev-C++ or Visual Studio Code can be used as the development environment.

 Using Dev-C++

1. Open Dev-C++.
2. Select **File → Open**.
3. Open `WAHAB_LIMITED_BANK.cpp`.
4. Select **Execute → Compile & Run** or press F11.
5. The program will compile and run in the console window.
   ```

 Important: Keep the program's generated text files in the same working directory from which the program runs. This allows the program to save and load account information correctly.

 6. Assumptions

The project is developed with the following assumptions:

1. The system supports a maximum of 50 bank accounts.
2. Each account can store up to 100 transaction history entries.
3. Account numbers begin from 1001 and are generated automatically.
4. Each account has its own account number and PIN.
5. Users are expected to enter valid numeric input where the program requests numbers.
6. The starting balance cannot be negative.
7. Deposit and withdrawal amounts must be greater than zero.
8. A withdrawal or transfer cannot exceed the available account balance.
9. Users cannot transfer money to their own account.
10. Both the sender's and receiver's transaction histories must have available space before a transfer is processed.
11. Account information is stored in text files in the program's working directory.
12. The project is designed as an educational console application, not as a real banking system.

 7. Limitations

- The program uses fixed-size arrays, so account and transaction limits cannot be exceeded.
- PINs are stored as plain text in account files.
- The program does not include advanced banking security features.
- It does not support changing account details or closing accounts.
- Input validation for non-numeric entries is limited.
- The system requires its account text files to remain available for previously saved account information.

 8. Future Improvements

Possible improvements include:

- Adding stronger PIN security.
- Allowing users to change their PIN.
- Adding account deletion and account detail updates.
- Improving input validation.
- Increasing storage flexibility.
- Adding a graphical user interface.

 9. Academic Purpose

This project was developed as part of the Programming Fundamentals course to demonstrate the practical use of basic C++ concepts, functions, arrays, loops, conditional statements, and file handling in a banking management application.
