// ============================================================
//  C++ Mini Projects — All-in-One
//  1) Calculator            2) Password Generator
//  3) Password Manager      4) Bank Account Simulator
//  5) ATM Simulation
//
//  Build:  g++ -std=c++17 -O2 mini_projects.cpp -o mini_projects
//  Run  :  ./mini_projects
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <random>
#include <chrono>
#include <ctime>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <algorithm>
#include <stdexcept>

// ============================================================
//  Utilities
// ============================================================
namespace Utils {

    std::string readLine(const std::string& prompt) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) { std::cout << "\n"; std::exit(0); }
        return s;
    }

    int readInt(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s;
            if (!std::getline(std::cin, s)) { std::cout << "\n"; std::exit(0); }
            try {
                size_t idx = 0;
                int v = std::stoi(s, &idx);
                while (idx < s.size() && std::isspace((unsigned char)s[idx])) ++idx;
                if (idx != s.size()) throw std::invalid_argument("trailing");
                return v;
            } catch (...) {
                std::cout << "  !! Please enter a valid integer.\n";
            }
        }
    }

    double readDouble(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s;
            if (!std::getline(std::cin, s)) { std::cout << "\n"; std::exit(0); }
            try {
                size_t idx = 0;
                double v = std::stod(s, &idx);
                while (idx < s.size() && std::isspace((unsigned char)s[idx])) ++idx;
                if (idx != s.size()) throw std::invalid_argument("trailing");
                return v;
            } catch (...) {
                std::cout << "  !! Please enter a valid number.\n";
            }
        }
    }

    bool readYesNo(const std::string& prompt) {
        while (true) {
            std::string s = readLine(prompt);
            if (!s.empty()) {
                char c = (char)std::tolower((unsigned char)s[0]);
                if (c == 'y') return true;
                if (c == 'n') return false;
            }
            std::cout << "  !! Please answer y or n.\n";
        }
    }

    std::string money(double v) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << v;
        return oss.str();
    }

    std::string nowStr() {
        std::time_t t = std::time(nullptr);
        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
        return std::string(buf);
    }

    void pause() {
        std::cout << "\nPress Enter to continue...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }
} // namespace Utils

// ============================================================
//  1) CALCULATOR  (+ - * / and parentheses)
// ============================================================
namespace Calculator {

    class Parser {
    public:
        explicit Parser(const std::string& s) : src(s), pos(0) {}

        double parse() {
            double v = expression();
            skip();
            if (pos < src.size())
                throw std::runtime_error(std::string("Unexpected character '") + src[pos] + "'");
            return v;
        }

    private:
        std::string src;
        size_t pos;

        void skip() {
            while (pos < src.size() && std::isspace((unsigned char)src[pos])) ++pos;
        }

        double expression() {
            double v = term();
            while (true) {
                skip();
                if (pos < src.size() && (src[pos] == '+' || src[pos] == '-')) {
                    char op = src[pos++];
                    double r = term();
                    v = (op == '+') ? v + r : v - r;
                } else break;
            }
            return v;
        }

        double term() {
            double v = factor();
            while (true) {
                skip();
                if (pos < src.size() && (src[pos] == '*' || src[pos] == '/')) {
                    char op = src[pos++];
                    double r = factor();
                    if (op == '*') v *= r;
                    else {
                        if (r == 0.0) throw std::runtime_error("Division by zero");
                        v /= r;
                    }
                } else break;
            }
            return v;
        }

        double factor() {
            skip();
            if (pos >= src.size()) throw std::runtime_error("Unexpected end of expression");

            if (src[pos] == '(') {
                ++pos;
                double v = expression();
                skip();
                if (pos >= src.size() || src[pos] != ')')
                    throw std::runtime_error("Missing closing ')'");
                ++pos;
                return v;
            }
            if (src[pos] == '-') { ++pos; return -factor(); }
            if (src[pos] == '+') { ++pos; return  factor(); }

            if (!(std::isdigit((unsigned char)src[pos]) || src[pos] == '.'))
                throw std::runtime_error(std::string("Unexpected character '") + src[pos] + "'");

            size_t start = pos;
            while (pos < src.size() &&
                   (std::isdigit((unsigned char)src[pos]) || src[pos] == '.')) ++pos;

            std::string num = src.substr(start, pos - start);
            size_t used = 0;
            double v = std::stod(num, &used);
            if (used != num.size()) throw std::runtime_error("Invalid number '" + num + "'");
            return v;
        }
    };

    void run() {
        std::cout << "\n--- Calculator ---\n";
        std::cout << "Supports + - * / and parentheses.\n"
                     "Examples:  (2+3)*4   10/4-1   2*(3+4)/7\n"
                     "Type 'q' to go back.\n";

        std::string line;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, line)) { std::cout << "\n"; return; }
            if (line == "q" || line == "Q") break;
            if (line.empty()) continue;
            try {
                Parser p(line);
                double r = p.parse();
                std::cout << "= " << std::setprecision(12) << r << "\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
    }
} // namespace Calculator

// ============================================================
//  2) PASSWORD GENERATOR
// ============================================================
namespace PasswordGen {

    std::string generate(int length,
                         bool useLower, bool useUpper,
                         bool useDigits, bool useSymbols) {
        std::string pool;
        if (useLower)   pool += "abcdefghijklmnopqrstuvwxyz";
        if (useUpper)   pool += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        if (useDigits)  pool += "0123456789";
        if (useSymbols) pool += "!@#$%^&*()-_=+[]{};:,.<>?/";

        if (pool.empty() || length <= 0) return "";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);

        std::string pwd;
        pwd.reserve(length);
        for (int i = 0; i < length; ++i) pwd += pool[dist(gen)];
        return pwd;
    }

    void run() {
        std::cout << "\n--- Password Generator ---\n";
        int len = Utils::readInt("Password length (e.g. 16): ");
        if (len <= 0) { std::cout << "Length must be positive.\n"; return; }

        bool lo = Utils::readYesNo("Include lowercase letters? (y/n): ");
        bool up = Utils::readYesNo("Include uppercase letters? (y/n): ");
        bool dg = Utils::readYesNo("Include digits?            (y/n): ");
        bool sy = Utils::readYesNo("Include symbols?           (y/n): ");

        if (!lo && !up && !dg && !sy) {
            std::cout << "You must select at least one character set.\n";
            return;
        }

        int count = Utils::readInt("How many passwords to generate? ");
        if (count <= 0) count = 1;

        std::cout << "\nGenerated passwords:\n";
        for (int i = 0; i < count; ++i)
            std::cout << "  " << (i + 1) << ") " << generate(len, lo, up, dg, sy) << "\n";
    }
} // namespace PasswordGen

// ============================================================
//  3) PASSWORD MANAGER  (master password + XOR-encrypted vault)
// ============================================================
namespace PasswordManager {

    const std::string MASTER_FILE = "pm_master.key";
    const std::string VAULT_FILE  = "pm_vault.txt";

    struct Entry {
        std::string service;
        std::string username;
        std::string passHex;   // XOR-encrypted password, hex-encoded
    };

    unsigned long long fnv1a(const std::string& s) {
        unsigned long long h = 1469598103934665603ULL;
        for (unsigned char c : s) { h ^= c; h *= 1099511628211ULL; }
        return h;
    }

    std::string xorCipher(std::string data, const std::string& key) {
        if (key.empty()) return data;
        for (size_t i = 0; i < data.size(); ++i)
            data[i] = (char)(data[i] ^ key[i % key.size()]);
        return data;
    }

    std::string toHex(const std::string& s) {
        std::ostringstream oss;
        for (unsigned char c : s)
            oss << std::hex << std::setw(2) << std::setfill('0') << (int)c;
        return oss.str();
    }

    std::string fromHex(const std::string& h) {
        std::string out;
        out.reserve(h.size() / 2);
        for (size_t i = 0; i + 1 < h.size(); i += 2)
            out.push_back((char)std::stoi(h.substr(i, 2), nullptr, 16));
        return out;
    }

    std::vector<Entry> loadVault() {
        std::vector<Entry> v;
        std::ifstream in(VAULT_FILE);
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::istringstream iss(line);
            Entry e;
            std::getline(iss, e.service,  '\t');
            std::getline(iss, e.username, '\t');
            std::getline(iss, e.passHex,  '\t');
            v.push_back(e);
        }
        return v;
    }

    void saveVault(const std::vector<Entry>& v) {
        std::ofstream out(VAULT_FILE, std::ios::trunc);
        for (const auto& e : v)
            out << e.service << '\t' << e.username << '\t' << e.passHex << '\n';
    }

    bool authenticate(std::string& masterOut) {
        std::ifstream in(MASTER_FILE);
        if (!in) {
            std::cout << "  First run: create a master password.\n";
            while (true) {
                std::string a = Utils::readLine("New master password (min 4 chars): ");
                if (a.size() < 4) { std::cout << "  Too short.\n"; continue; }
                std::string b = Utils::readLine("Confirm master password: ");
                if (a != b) { std::cout << "  Passwords do not match.\n"; continue; }

                std::ofstream out(MASTER_FILE);
                out << std::hex << fnv1a(a) << "\n";
                masterOut = a;
                return true;
            }
        }

        std::string stored;
        std::getline(in, stored);

        for (int attempt = 3; attempt > 0; --attempt) {
            std::string p = Utils::readLine("Master password: ");
            std::ostringstream oss;
            oss << std::hex << fnv1a(p);
            if (oss.str() == stored) { masterOut = p; return true; }
            std::cout << "  Wrong password. Attempts left: " << (attempt - 1) << "\n";
        }
        std::cout << "  Access denied.\n";
        return false;
    }

    void run() {
        std::cout << "\n--- Password Manager ---\n";

        std::string master;
        if (!authenticate(master)) return;
        std::cout << "  Access granted.\n";

        std::vector<Entry> entries = loadVault();

        while (true) {
            std::cout << "\n1) Add entry\n"
                         "2) List services\n"
                         "3) Reveal password\n"
                         "4) Delete entry\n"
                         "0) Back\n";
            int c = Utils::readInt("Choice: ");

            if (c == 0) break;

            if (c == 1) {
                std::string svc = Utils::readLine("Service  : ");
                std::string usr = Utils::readLine("Username : ");
                std::string pwd = Utils::readLine("Password (blank = auto-generate 16 chars): ");
                if (pwd.empty()) {
                    pwd = PasswordGen::generate(16, true, true, true, true);
                    std::cout << "  Generated: " << pwd << "\n";
                }
                entries.push_back({svc, usr, toHex(xorCipher(pwd, master))});
                saveVault(entries);
                std::cout << "  Entry saved.\n";
            }
            else if (c == 2) {
                if (entries.empty()) { std::cout << "  Vault is empty.\n"; continue; }
                std::cout << "\n  #   Service                Username\n";
                std::cout << "  --------------------------------------------\n";
                for (size_t i = 0; i < entries.size(); ++i) {
                    std::cout << "  " << std::left << std::setw(4) << (i + 1)
                              << std::setw(23) << entries[i].service
                              << entries[i].username << "\n";
                }
            }
            else if (c == 3) {
                if (entries.empty()) { std::cout << "  Vault is empty.\n"; continue; }
                for (size_t i = 0; i < entries.size(); ++i)
                    std::cout << "  " << (i + 1) << ") " << entries[i].service << "\n";
                int idx = Utils::readInt("Entry number: ");
                if (idx < 1 || idx > (int)entries.size()) {
                    std::cout << "  Invalid entry.\n"; continue;
                }
                const Entry& e = entries[idx - 1];
                std::string pwd = xorCipher(fromHex(e.passHex), master);
                std::cout << "\n  Service : " << e.service  << "\n"
                          << "  Username: " << e.username << "\n"
                          << "  Password: " << pwd        << "\n";
            }
            else if (c == 4) {
                if (entries.empty()) { std::cout << "  Vault is empty.\n"; continue; }
                for (size_t i = 0; i < entries.size(); ++i)
                    std::cout << "  " << (i + 1) << ") " << entries[i].service << "\n";
                int idx = Utils::readInt("Entry number to delete: ");
                if (idx < 1 || idx > (int)entries.size()) {
                    std::cout << "  Invalid entry.\n"; continue;
                }
                if (Utils::readYesNo("Are you sure? (y/n): ")) {
                    entries.erase(entries.begin() + (idx - 1));
                    saveVault(entries);
                    std::cout << "  Deleted.\n";
                }
            }
            else {
                std::cout << "  Unknown option.\n";
            }
        }
    }
} // namespace PasswordManager

// ============================================================
//  4) BANK ACCOUNT SIMULATOR
// ============================================================
namespace BankSim {

    class Bank {
    public:
        struct Txn {
            std::string type;
            double amount;
            double balanceAfter;
            std::string when;
        };
        struct Account {
            int id;
            std::string holder;
            double balance;
            std::vector<Txn> history;
        };

        Bank() : nextId(1001) {}

        int createAccount(const std::string& holder, double initial) {
            Account a;
            a.id = nextId++;
            a.holder = holder;
            a.balance = initial;
            a.history.push_back({"OPEN", initial, initial, Utils::nowStr()});
            accounts.push_back(a);
            return a.id;
        }

        Account* find(int id) {
            for (auto& a : accounts) if (a.id == id) return &a;
            return nullptr;
        }

        bool deposit(int id, double amt) {
            if (amt <= 0) { std::cout << "  Amount must be positive.\n"; return false; }
            Account* a = find(id);
            if (!a) { std::cout << "  Account not found.\n"; return false; }
            a->balance += amt;
            a->history.push_back({"DEPOSIT", amt, a->balance, Utils::nowStr()});
            std::cout << "  Deposited " << Utils::money(amt)
                      << ". New balance: " << Utils::money(a->balance) << "\n";
            return true;
        }

        bool withdraw(int id, double amt) {
            if (amt <= 0) { std::cout << "  Amount must be positive.\n"; return false; }
            Account* a = find(id);
            if (!a) { std::cout << "  Account not found.\n"; return false; }
            if (a->balance < amt) { std::cout << "  Insufficient funds.\n"; return false; }
            a->balance -= amt;
            a->history.push_back({"WITHDRAW", amt, a->balance, Utils::nowStr()});
            std::cout << "  Withdrew " << Utils::money(amt)
                      << ". New balance: " << Utils::money(a->balance) << "\n";
            return true;
        }

        bool transfer(int from, int to, double amt) {
            if (from == to) { std::cout << "  Cannot transfer to the same account.\n"; return false; }
            if (amt <= 0)   { std::cout << "  Amount must be positive.\n"; return false; }
            Account* a = find(from);
            Account* b = find(to);
            if (!a) { std::cout << "  Source account not found.\n"; return false; }
            if (!b) { std::cout << "  Destination account not found.\n"; return false; }
            if (a->balance < amt) { std::cout << "  Insufficient funds.\n"; return false; }

            a->balance -= amt;
            b->balance += amt;
            a->history.push_back({"TRANSFER OUT", amt, a->balance, Utils::nowStr()});
            b->history.push_back({"TRANSFER IN",  amt, b->balance, Utils::nowStr()});

            std::cout << "  Transferred " << Utils::money(amt)
                      << " from #" << from << " to #" << to << ".\n";
            return true;
        }

        void printHistory(int id) {
            Account* a = find(id);
            if (!a) { std::cout << "  Account not found.\n"; return; }
            std::cout << "\n  History for account #" << a->id
                      << " (" << a->holder << ")\n";
            std::cout << "  " << std::left << std::setw(16) << "Type"
                      << std::setw(14) << "Amount"
                      << std::setw(14) << "Balance"
                      << "When\n";
            std::cout << "  ---------------------------------------------------------------\n";
            for (const auto& t : a->history) {
                std::cout << "  " << std::left << std::setw(16) << t.type
                          << std::setw(14) << Utils::money(t.amount)
                          << std::setw(14) << Utils::money(t.balanceAfter)
                          << t.when << "\n";
            }
        }

        void listAccounts() {
            if (accounts.empty()) { std::cout << "  No accounts.\n"; return; }
            std::cout << "\n  " << std::left << std::setw(8) << "ID"
                      << std::setw(24) << "Holder"
                      << "Balance\n";
            std::cout << "  ------------------------------------------\n";
            for (const auto& a : accounts) {
                std::cout << "  " << std::left << std::setw(8) << a.id
                          << std::setw(24) << a.holder
                          << Utils::money(a.balance) << "\n";
            }
        }

    private:
        std::vector<Account> accounts;
        int nextId;
    };

    void run() {
        std::cout << "\n--- Bank Account Simulator ---\n";

        Bank bank;
        int demo = bank.createAccount("Demo User", 1000.0);
        std::cout << "  Demo account created: #" << demo << " with balance 1000.00\n";

        while (true) {
            std::cout << "\n1) Create account\n"
                         "2) Deposit\n"
                         "3) Withdraw\n"
                         "4) Transfer\n"
                         "5) Transaction history\n"
                         "6) List accounts\n"
                         "0) Back\n";
            int c = Utils::readInt("Choice: ");

            if (c == 0) break;

            if (c == 1) {
                std::string holder = Utils::readLine("Holder name: ");
                double initial = Utils::readDouble("Initial deposit: ");
                if (initial < 0) { std::cout << "  Initial deposit cannot be negative.\n"; continue; }
                int id = bank.createAccount(holder, initial);
                std::cout << "  Account created: #" << id
                          << " with balance " << Utils::money(initial) << "\n";
            }
            else if (c == 2) {
                int id = Utils::readInt("Account ID: ");
                double amt = Utils::readDouble("Amount: ");
                bank.deposit(id, amt);
            }
            else if (c == 3) {
                int id = Utils::readInt("Account ID: ");
                double amt = Utils::readDouble("Amount: ");
                bank.withdraw(id, amt);
            }
            else if (c == 4) {
                int from = Utils::readInt("From account ID: ");
                int to   = Utils::readInt("To account ID: ");
                double amt = Utils::readDouble("Amount: ");
                bank.transfer(from, to, amt);
            }
            else if (c == 5) {
                int id = Utils::readInt("Account ID: ");
                bank.printHistory(id);
            }
            else if (c == 6) {
                bank.listAccounts();
            }
            else {
                std::cout << "  Unknown option.\n";
            }
        }
    }
} // namespace BankSim

// ============================================================
//  5) ATM SIMULATION
// ============================================================
namespace ATMSim {

    class ATM {
    public:
        ATM() : cardNo(1001), pin("1234"), balance(5000.0) {
            log.push_back("Account opened, balance " + Utils::money(balance));
        }

        void run() {
            std::cout << "\n--- ATM Simulation ---\n";
            std::cout << "  Demo card number: " << cardNo
                      << "  |  Demo PIN: " << pin << "\n";

            if (!login()) return;

            while (true) {
                std::cout << "\n1) Check balance\n"
                             "2) Withdraw\n"
                             "3) Deposit\n"
                             "4) Mini statement\n"
                             "0) Eject card\n";
                int c = Utils::readInt("Choice: ");

                if (c == 0) { std::cout << "  Card ejected. Goodbye.\n"; break; }

                if (c == 1) {
                    std::cout << "  Current balance: " << Utils::money(balance) << "\n";
                }
                else if (c == 2) {
                    double amt = Utils::readDouble("Amount to withdraw: ");
                    if (amt <= 0) { std::cout << "  Invalid amount.\n"; continue; }
                    if (amt > balance) { std::cout << "  Insufficient funds.\n"; continue; }
                    balance -= amt;
                    log.push_back("WITHDRAW " + Utils::money(amt) +
                                  " -> balance " + Utils::money(balance));
                    std::cout << "  Please take your cash: " << Utils::money(amt) << "\n"
                              << "  New balance: " << Utils::money(balance) << "\n";
                }
                else if (c == 3) {
                    double amt = Utils::readDouble("Amount to deposit: ");
                    if (amt <= 0) { std::cout << "  Invalid amount.\n"; continue; }
                    balance += amt;
                    log.push_back("DEPOSIT " + Utils::money(amt) +
                                  " -> balance " + Utils::money(balance));
                    std::cout << "  Deposit accepted. New balance: "
                              << Utils::money(balance) << "\n";
                }
                else if (c == 4) {
                    std::cout << "\n  Mini statement:\n";
                    size_t start = log.size() > 5 ? log.size() - 5 : 0;
                    for (size_t i = start; i < log.size(); ++i)
                        std::cout << "   - " << log[i] << "\n";
                }
                else {
                    std::cout << "  Unknown option.\n";
                }
            }
        }

    private:
        int cardNo;
        std::string pin;
        double balance;
        std::vector<std::string> log;

        bool login() {
            for (int attempt = 3; attempt > 0; --attempt) {
                int no = Utils::readInt("Enter card number: ");
                std::string p = Utils::readLine("Enter PIN: ");
                if (no == cardNo && p == pin) {
                    std::cout << "  Login successful.\n";
                    return true;
                }
                std::cout << "  Invalid credentials. Attempts left: " << (attempt - 1) << "\n";
            }
            std::cout << "  Card blocked. Please contact your bank.\n";
            return false;
        }
    };

    void run() {
        ATM atm;
        atm.run();
    }
} // namespace ATMSim

// ============================================================
//  MAIN MENU
// ============================================================
int main() {
    std::cout << "=============================================\n";
    std::cout << "        C++ MINI PROJECTS COLLECTION\n";
    std::cout << "=============================================\n";

    while (true) {
        std::cout << "\n1) Calculator\n"
                     "2) Password Generator\n"
                     "3) Password Manager\n"
                     "4) Bank Account Simulator\n"
                     "5) ATM Simulation\n"
                     "0) Exit\n";
        int choice = Utils::readInt("Select a project: ");

        switch (choice) {
            case 0: std::cout << "Goodbye!\n"; return 0;
            case 1: Calculator::run();          break;
            case 2: PasswordGen::run();         break;
            case 3: PasswordManager::run();     break;
            case 4: BankSim::run();             break;
            case 5: ATMSim::run();              break;
            default: std::cout << "Unknown option.\n"; break;
        }
    }
}