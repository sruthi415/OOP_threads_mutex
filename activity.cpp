#include <iostream>
#include <chrono>
#include <map>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <cstdlib>
#include <vector>
#include <ctime>
#include <string>

using std::map;
using std::cout;
using std::endl;
//Step 2: implement a withdraw function
void withdrawTwoMx(map<long, int> &customerRecords, int index, int withdraw_amount, std::mutex &mxOdd, std::mutex &mxEven){
    if(index % 2 == 0){
        std::lock_guard<std::mutex> lock(mxEven);
        customerRecords[index] -= withdraw_amount;
    }else{
        std::lock_guard<std::mutex> lock(mxOdd);
        customerRecords[index] -= withdraw_amount;
    }
}

//Step 3: implement a similar deposit function
void depositTwoMx(map<long, int> &customerRecords, int index, int deposit_amount, std::mutex &mxOdd, std::mutex &mxEven){
    if(index % 2 == 0){
        std::lock_guard<std::mutex> lock(mxEven);
        customerRecords[index] += deposit_amount;
    }else{
        std::lock_guard<std::mutex> lock(mxOdd);
        customerRecords[index] += deposit_amount;
    }
}


int main(){
    //Initalize a map (step 1)
    std::map<long, int> customerRecords;
    for(long id = 1; id <= 20; id++){
        customerRecords[id] = 100; 
    }

    std::mutex mxOdd;
    std::mutex mxEven;

    int withdrawAmount = 10;
    int depositAmount = 20;

    //Step 4:
    std::thread tWithdraw([&](){
        for (long index = 1; index <= 20; index++){
            withdrawTwoMx(customerRecords, index, withdrawAmount, mxOdd, mxEven);
        }
    });

     std::thread tDeposit([&](){
        for (long index = 1; index <= 20; index++){
            depositTwoMx(customerRecords, index, depositAmount, mxOdd, mxEven);
        }
    });

    tWithdraw.join();
    tDeposit.join();

    //Verify:
    bool correct = true;
    for(long index = 1; index <= 20; index++){
        int expected = 100 - withdrawAmount + depositAmount;
        if(customerRecords[index] != expected){
            correct = false;

        }
        if(correct){
            std::cout << "all correct!" << std::endl; 
        }else{
            std::cout << "not all correct" << std::endl;
        }
        
    }

    return 0;

}

