# cpp-finance-and-security-suite
## C++ Finance & Security Suite 🛠️

A single, lightweight C++17 console application that bundles five distinct utility modules. This project demonstrates core C++ concepts including Object-Oriented Programming (OOP), file I/O, recursive-descent parsing, string manipulation, and terminal UI design.

### 📦 Included Modules

1. **Calculator**: A recursive-descent parser that evaluates mathematical expressions supporting `+`, `-`, `*`, `/`, and parentheses.
2. **Password Generator**: Generates secure, random passwords using `<random>` and `<chrono>` with customizable length and character sets.
3. **Password Manager**: A local vault that stores credentials in a text file, secured by a master password. Passwords are obfuscated using XOR encryption and hex-encoding.
4. **Bank Account Simulator**: An object-oriented banking system supporting account creation, deposits, withdrawals, transfers, and transaction history.
5. **ATM Simulation**: A session-based terminal interface with PIN validation, balance checks, withdrawals, deposits, and a mini-statement feature.

---

## 🚀 How to Build & Run

### Prerequisites
You need a C++ compiler that supports **C++17** (e.g., GCC, Clang, or MSVC).

### Build Command
Open your terminal, navigate to the project folder, and compile the `main.cpp` file:

```bash
g++ -std=c++17 -O2 main.cpp -o suite