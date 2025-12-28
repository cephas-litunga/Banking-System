#include <iostream>
#include <fstream>
using namespace std;

class Account
{
protected:
    int accountNumber;
    string holderName;
    float balance;
public:
    virtual void deposit(float amount) = 0;
    virtual void withdraw(float amount) = 0;
    virtual void displayInfo() = 0;
    Account(int a = 0, string h = "nil", float b = 0.0)
    {
        accountNumber = a;
        holderName = h;
        balance = b;
    }
    int getNumber()
    {
        return accountNumber;
    }
    string getName()
    {
        return holderName;
    }
    float getBalance()
    {
        return balance;
    }
};

class savingsAccount: public Account
{
public:
    savingsAccount(int a = 0, string h = "nil", float b = 0.0)
    {
        accountNumber = a;
        holderName = h;
        balance = b;
    }
    void deposit(float amount)
    {
        float interest;
        balance += amount;
        interest = 0.05 * amount;
        balance += interest;
        cout<<"Deposit Successful! \n";
    }
    void withdraw(float amount)
    {
        if (balance > amount)
        {
            balance -= amount;
            cout<<"Withdraw Successful \n";
        }else{
            cout<<"Withdraw Failed. Insufficient Balance!\n";
        }
    }
    void displayInfo()
    {
        cout<<"Account Name: "<<holderName<<endl;
        cout<<"Account Number: "<<accountNumber<<endl;
        cout<<"Account Balance: "<<balance<<endl;
    }
};

class currentAccount: public Account
{
public:
    currentAccount(int a = 0, string h = "nil", float b = 0.0)
    {
        accountNumber = a;
        holderName = h;
        balance = b;
    }
    void deposit(float amount)
    {
        balance += amount;
        cout<<"Deposit Successfull! \n";
    }
    void withdraw(float amount)
    {
        if (balance >= -5000)
        {
            balance -= amount;
            cout<<"Withdraw Successfull \n";
        }else{
            cout<<"Withdraw Faieled! \n";
        }
    }
    void displayInfo()
    {
        cout << "Account Name: " << holderName << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Balance: " << balance << endl;
    }
};

int main()
{
    savingsAccount S1(1127, "Niza", 0.0);
    Account* ptr1 = &S1;
    ptr1->deposit(500);
    ptr1->withdraw(270);


    currentAccount C1(1128, "Niza", -10000);
    Account* ptr2 = &C1;
    ptr2->deposit(1000);
    ptr2->withdraw(1000);
    ptr2->displayInfo();
    


    ofstream Accountfile;
    Accountfile.open("AccountDetails.txt");
    if (Accountfile.is_open())
    {
        Accountfile << "Account Name: "<<S1.getName()<<endl;
        Accountfile << "Account Number: "<<S1.getNumber()<<endl;
        Accountfile << "Account Balance: "<<S1.getBalance()<<endl;
        cout<<"Saved to File...\n";
        Accountfile.close();
    }
   
    system("pause");
    return 0;
}