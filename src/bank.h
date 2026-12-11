#pragma once
// Bank logic only (no GUI here)
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>

struct Account { int id; std::string name; double balance; };

const int MAX_ACCOUNTS = 100;

struct Bank {
    Account accounts[MAX_ACCOUNTS];
    int count = 0;

    // returns the position of the account, or -1 if not found
    int findById(int id) const {
        for (int i = 0; i < count; i++)
            if (accounts[i].id == id) return i;
        return -1;
    }
    // returns the new ID, or -1 if the bank is full
    int create(const std::string &name, double balance) {
        if (count >= MAX_ACCOUNTS || name.empty() || balance < 0) return -1;
        int id = (count == 0) ? 1001 : accounts[count - 1].id + 1;
        accounts[count] = {id, name, balance};
        count++;
        return id;
    }
    bool deposit(int id, double amount) {
        int i = findById(id);
        if (i == -1 || amount <= 0) return false;
        accounts[i].balance += amount;
        return true;
    }
    bool withdraw(int id, double amount) {
        int i = findById(id);
        if (i == -1 || amount <= 0 || amount > accounts[i].balance) return false;
        accounts[i].balance -= amount;
        return true;
    }
    bool save(const std::filesystem::path &file) const {
        std::ofstream out(file);
        out << std::fixed << std::setprecision(2);
        for (int i = 0; i < count; i++)
            out << accounts[i].id << ' ' << accounts[i].balance << ' ' << accounts[i].name << '\n';
        out.flush();
        return out.good();
    }
    void load(const std::filesystem::path &file) {
        std::ifstream in(file);
        Account a;
        count = 0;
        while (count < MAX_ACCOUNTS && in >> a.id >> a.balance && std::getline(in >> std::ws, a.name))
            accounts[count++] = a;
    }
};
