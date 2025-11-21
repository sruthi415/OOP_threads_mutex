#include <iostream>
#include <thread>
#include <mutex>
#include <cstdlib>

using std::cout;
using std::endl;
using std::stoi;

void GenerateRandomDelay() {
    int delay = std::rand() % 100000;
    for (int i = 0; i < delay; i++);
}

void withdraw(int &balance, int withdraw_amount) {
    int curr_balance = balance;
    curr_balance = curr_balance - withdraw_amount;
    GenerateRandomDelay();
    balance = curr_balance;
}

void deposit(int &balance, int deposit_amount) {
    int curr_balance = balance;
    curr_balance = curr_balance + deposit_amount;
    GenerateRandomDelay();
    balance = curr_balance;
}

void withdrawLock(int &balance, int withdraw_amount, std::mutex &mx) {
    mx.lock();
    int curr_balance = balance;
    curr_balance = curr_balance - withdraw_amount;
    GenerateRandomDelay();
    balance = curr_balance;
    mx.unlock();
}

void depositLock(int &balance, int deposit_amount, std::mutex &mx) {
    mx.lock();
    int curr_balance = balance;
    curr_balance = curr_balance + deposit_amount;
    GenerateRandomDelay();
    balance = curr_balance;
    mx.unlock();
}

int main(int argc, char **argv) {
    /* ----- GET COMMAND LINE ARGUMENTS ----- */
    if (argc != 5)
    {
        printf("Correct usage: ./bank <start_balance> <withdrawal_amount> <deposit_amount> <0/1 for unlock/locked>\n");
        return EXIT_FAILURE;
    }

    /* ----- ASSIGN VALUES ----- */
    int balance = stoi(argv[1]);
    int withdraw_amount = stoi(argv[2]);
    int deposit_amount = stoi(argv[3]);

    std::srand(std::time(nullptr));
    std::thread t1, t2;
    std::mutex mx;

    if (!(stoi(argv[4])))
    {
        // No lock, no mutex!
        t1 = std::thread(withdraw, std::ref(balance), withdraw_amount);
        t2 = std::thread(deposit, std::ref(balance), deposit_amount);
    }
    else
    {
        t1 = std::thread(withdrawLock, std::ref(balance), withdraw_amount, std::ref(mx));
        t2 = std::thread(depositLock, std::ref(balance), deposit_amount, std::ref(mx));
    }
    t1.join();
    t2.join();

    std::cout << "Balance = " << balance << endl;
}