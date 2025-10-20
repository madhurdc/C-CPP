#include <iostream>
#include <fstream>
#include <filesystem>
#include <random>
#include <conio.h> // getche()
#include <map> //map container
#include <unistd.h> 
#include <windows.h> //Sleep()
#include <iomanip> //formatting
#include <ctime> //transaction date and time
using namespace std;    
namespace fs = std::filesystem;

class AccountDetails 
{
        string accountNumber;
        string name;
        string password;
        double balance;
        int count = 0;
        friend class Bank;
    public:
        static map<string, AccountDetails> account;
        AccountDetails()
        {
            name = password = accountNumber = "";
            balance = count = 0;
        }
        AccountDetails(string an, string n, string pass, double balance, int count)
        {
            accountNumber = an;
            account[accountNumber] = *this;
            name = n;
            password = pass;
            this->balance = balance;
            this->count = count;
        }
        void display()
        {
            cout << "Name : " << name << endl;
            cout << "Account Number : " << accountNumber << endl;
            cout << "Balance : " << balance << endl;
            cout << endl;
        }
};

string currentTime()
{
        char days[7][10] = {"Sunday","Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
        char month[][10] = {"January", "February", "March", "April", "May", "June", "July", "August", 
                                "September", "October", "November", "December"};
        time_t t = time(NULL);
        tm* ti = localtime(&t);
        string times = "Time - ";
        string hour = to_string(ti->tm_hour);
        string min = ":" + to_string(ti->tm_min);
        string sec = ":" + to_string(ti->tm_sec) + "\n";
        string date = "Date - ";
        string day = to_string(ti->tm_mday);
        string month1 = month[ti->tm_mon];
        string year = " " + to_string(ti->tm_year + 1900) + ", ";
        string wday = days[ti -> tm_wday];
        return times + hour + min + sec + date + day + " " + month1 + year + wday + "\n";
}

class Bank
{
    string folderName = "Bank";
    string filename;
    public:
        Bank()
        {
            if(!fs::exists(folderName))
                fs::create_directory(folderName);
            else
                loadAccounts();
        }
        void loadAccounts()
        {
            cout << "Loading Accounts..." << endl;
            for(auto& entry : fs::directory_iterator(folderName))
            {
                string filename = entry.path().string();
                ifstream file(filename);
                if(!file.is_open()) continue;
                
                string line, name, accountNumber, password;
                double balance = 0.0;
                int count = 0;

                getline(file, line); //Skip ACCOUNT DETAILS
                if (getline(file, line) && line.find("Name : ") == 0)
                    name = line.substr(7); // Extract Name

                if (getline(file, line) && line.find("Account Number : ") == 0)
                    accountNumber = line.substr(17); // Extract Account Number

                if (getline(file, line) && line.find("Balance : ") == 0)
                    balance = stol(line.substr(10)); // Extract Balance

                if (getline(file, line) && line.find("Password : ") == 0)
                    password = line.substr(11); // Extract Password

                if (getline(file, line) && line.find("Number of Transactions : ") == 0)
                    count = stoi(line.substr(25)); // Extract Password

                AccountDetails::account[accountNumber] = AccountDetails(accountNumber, name, password, balance, count);
                file.close();
            }
            cout << "Accounts Loaded Successfully!" << endl;
        }
        string login()
        {
            string accountNumber, password;
            try_again:
                cout << "Enter your Account Number : ";
                cin >> accountNumber;
                filename = folderName + "/" + accountNumber + ".txt";
                ifstream file(filename);
            if(!file)
            {
                int choice;
                choice_menu:
                    cout << "\nAccount does not exist. Check the account number or Create an Account!" << endl;
                    cout << "1. Try Again" << endl;
                    cout << "2. Exit to main menu" << endl;
                    cout << "Enter a choice: ";
                    cin >> choice;
                    if(sizeof(choice) != sizeof(int))
                    {
                        cout << "Invalid choice! Try Again." << endl;
                        goto choice_menu;
                    }
                switch(choice)
                {
                    case 1:
                        cin.ignore();
                        goto try_again;
                        break;
                    case 2:
                        return "";
                }
            }
            else
            {
                file.close();
                getPassword(password, accountNumber);
                if(password == "")
                    return "";
            }
            return accountNumber;
        }
        int getRandomNumber()
        {
            random_device r;
            mt19937 g(r());

            int lower = 100000;
            int upper = 999999;

            uniform_int_distribution<> d(lower, upper);
            long int acc = d(g);
            if(AccountDetails::account.find(to_string(acc)) == AccountDetails::account.end());
                return acc;
            return -1;
        }
        void createAccount()
        {
            string name, accountNumber, password;
            cout << "Enter your Full Name : ";
            getline(cin, name);
            again:
                accountNumber = to_string(getRandomNumber());
                if(stoi(accountNumber) == -1)
                    goto again;
            cout << "Your Account Number is : " << accountNumber << endl;
            cout << "Please remember your account number as it is required to login" << endl;
            getPassword(password, accountNumber);
            if(password == "")
            {
                cout << "Account Creation failed! Try again." << endl;
                return;
            }
            AccountDetails::account[accountNumber] = AccountDetails(accountNumber, name, password, 0, 0);
            filename = folderName + "/" + accountNumber + ".txt";
            ofstream out(filename);
            out.close();
            addDetails(1);
        }
        void addDetails(int mode, string msg="", double amount = 0)
        {
            string accountNumber;
            int i = folderName.size() + 1;
            while(filename[i] != '.')
                accountNumber.push_back(filename[i++]);
            if(mode)
            {
                ofstream out(filename);
                out << "ACCOUNT DETAILS (Note: The system stores an encrypted version of your password for security reasons)" << endl;
                out << "Name : " << AccountDetails::account[accountNumber].name << endl;            
                out << "Account Number : " << AccountDetails::account[accountNumber].accountNumber << endl;
                out << "Balance : " << AccountDetails::account[accountNumber].balance << endl;
                out << "Password : " << AccountDetails::account[accountNumber].password << endl;
                out << "Number of Transactions : " << AccountDetails::account[accountNumber].count << endl; 
                out << endl << "Transaction History" << endl ;
                out.close();
            }
            else
            {
                fstream out(filename);
                out.seekp(0);
                out << "ACCOUNT DETAILS (Note: The system stores an encrypted version of your password for security reasons)" << endl;
                out << "Name : " << AccountDetails::account[accountNumber].name << endl;            
                out << "Account Number : " << AccountDetails::account[accountNumber].accountNumber << endl;
                out << "Balance : " << AccountDetails::account[accountNumber].balance << endl;
                out << "Password : " << AccountDetails::account[accountNumber].password << endl;
                out << "Number of Transactions : " << ++AccountDetails::account[accountNumber].count << endl; 
                out << endl << "Transaction History" << endl ;
                out.close();
                
                ofstream out1(filename, ios::app);
                out1 << endl;
                out1 << AccountDetails::account[accountNumber].count << ". ";
                out1 << amount << " " << msg << endl;
                out1 << currentTime();
                out1 << "Balance : " << AccountDetails::account[accountNumber].balance << endl;
                out1.close();
            }
        }
        void seeTransactions()
        {
            //cout << "Your Account Details" << endl;
            //AccountDetails::account[accountNumber].display();
            ifstream file(filename);
            string line;
            for(int i = 1; i <= 7; ++i)
                getline(file,line);
            while(getline(file, line))
                cout << line << endl;
            cout << endl;
        }
        string encryptDecrypt(string password, bool yes)
        {
            string pass = password;
            int k = 0; 
            char upper[26][26]; // Uppercase letters
            char lower[26][26]; // Lowercase letters
            char num[10][10]; // Numbers
            int i, j;
            int passLen = pass.length(); // length of temp password
            char upperPass[20] = "MADHUR"; // Key for Uppercase letters encryption
            char lowerPass[20] = "madhur"; // Key for Lowercase letters encryption
            char numPass[20] = "301415"; // Key for numbers encrpytion
            int ulen = strlen(upperPass); // Length of uppercase Key
            int llen = strlen(lowerPass); // Length of lowercase Key
            int nlen = strlen(numPass); // Length of numbers Key

            for(int i = 0; i < 26; ++i) // Uppercase Letters Matrix
                for(int j = 0; j < 26; ++j)
                    upper[i][j] = 'A' + (i + j)%26;
            for(int i = 0; i < 26; ++i) // Lowercase letters Matrix
                for(int j = 0; j < 26; ++j)
                    lower[i][j] = 'a' + (i + j)%26;
            for(int i = 0; i < 10; ++i) // Numbers Matrix
                for(int j = 0; j < 10; ++j)
                    num[i][j] = '0' + (i + j)%10;

            for(int i = strlen(upperPass), j = 0; i < passLen; i++, j++) // Match uppercase key length with pass length
            {
                    if(j == ulen)
                        j = 0;
                    upperPass[i] = upperPass[j];
            }
            upperPass[passLen] = 0;

            for(int i = strlen(lowerPass), j = 0; i < passLen; i++, j++) // Match lowercase key length with pass length
            {
                    if(j == llen)
                        j = 0;
                    lowerPass[i] = lowerPass[j];
            }
            lowerPass[passLen] = 0;

            for(int i = strlen(numPass), j = 0; i < passLen; i++, j++) // Match numbers key length with pass length
            {
                    if(j == nlen)
                        j = 0;
                    numPass[i] = numPass[j];
            }
            numPass[passLen] = 0;

            if(yes)
            {
                for(i = 0; i < passLen; ++i) //Encrypt Password
                        if(pass[i] >= 65 && pass[i] <= 90)
                                password[i] = upper[pass[i]-'A'][upperPass[i]-'A'];
                        else if(pass[i] >= 97 && pass[i] <= 122)
                                password[i] = lower[pass[i]-'a'][lowerPass[i]-'a'];
                        else if(pass[i] >= 48 && pass[i] <= 57)
                                password[i] = num[pass[i]-'0'][numPass[i]-'0'];
                
                password[i] = 0;
                for(int i = 0 ; i < passLen; i++)
                        pass[i] = 0; // Clear Original Password
                return password;
            }
            else
            {
                for(int i = 0 ; i < passLen; i++)
                        pass[i] = 0; // Clear Original Password
                for(i = 0; i < password.length(); ++i) //Decrypt Password
                    if(password[i] >= 65 && password[i] <= 90)
                    {
                            int j = 0, flag = 0;
                            while(j < strlen(upper[upperPass[i]-65]))// Go to Key th row and find the password's character in that row
                            {
                                    if(password[i] == upper[upperPass[i]-65][j])
                                    {
                                            flag = 1;
                                            break;
                                    }
                                    j++;
                            }
                            if(flag)
                                    pass[i] = 65 + j;
                    }
                    else if(password[i] >= 97 && password[i] <= 122)
                    {

                            int j = 0, flag = 0;
                            while(j < strlen(lower[lowerPass[i]-97]))// Go to Key th row and find the password's character in that row
                            {
                                    if(password[i] == lower[lowerPass[i]-97][j])
                                    {
                                            flag = 1;
                                            break;
                                    }
                                    j++;
                            }
                            if(flag)
                                    pass[i] = 97 + j;
                    }
                    else if(password[i] >= 48 && password[i] <= 57)
                    {

                            int j = 0, flag = 0;
                            while(j < strlen(num[numPass[i]-48]))// Go to Key th row and find the password's character in that row
                            {
                                    if(password[i] == num[numPass[i]-48][j])
                                    {
                                            flag = 1;
                                            break;
                                    }
                                    j++;
                            }
                            if(flag)
                                    pass[i] = 48 + j;
                    }
                return pass;
            }
        }
        void getPassword(string& password, string& accountNumber)
        {   
            int choice;
            if(AccountDetails::account[accountNumber].password.empty())
            {
                retry:
                    cout << "Enter a password for your account : ";             
                    char ch;
                    while(1)
                    {
                        ch = getch();
                        if(ch == '\r')
                            break;
                        if (ch == ' ' || ch == '\t')
                            continue;
                        if(ch == '\b' && password.length() > 0)
                        {
                            password.pop_back();
                            cout << "\b \b";
                            continue;
                        }
                        else if(ch == '\b' && password.length() == 0)
                            continue;
                        password.push_back(ch);
                        cout << "*";
                    }
                    cout << endl;
                if(password.length() >= 8 && password.length() <= 20)
                {
                    password = encryptDecrypt(password, true);
                    cout << "Account Created Successfully!" << endl;
                }
                else
                {
                    cout << "Password length must be between 8-20 characters! Try again." << endl;
                    password.clear();
                    cout << "1. Try Again\n2. Cancel\n";
                    cout << "Enter your choice : ";
                    cin >> choice;
                    if(choice == 1)
                        goto retry;
                    else if(choice == 2)
                        return;
                    else
                    {
                        cout << "Invalid choice!" << endl;
                        return;
                    }
                }
            }
            else
            {
                pass:
                    cout << "Enter your password : ";
                    while(1)
                    {
                        char ch = getch();
                        if(ch == '\r')
                            break;
                        if (ch == ' ' || ch == '\t')
                            continue;
                        if(ch == '\b' && password.length() > 0)
                        {
                            password.pop_back();
                            cout << "\b \b";
                            continue;
                        }
                        else if(ch == '\b' && password.length() == 0)
                            continue;
                        password.push_back(ch);
                        cout << "*";
                    }
                if(password == encryptDecrypt(AccountDetails::account[accountNumber].password, false))
                    return;
                else
                {
                    cout << "\nPassword is Incorrect! Try Again." << endl;
                    password.clear();
                    cout << "1. Try Again\n2. Cancel\n";
                    cout << "Enter your choice : ";
                    cin >> choice;
                    if(choice == 1)
                        goto pass;
                    else if(choice == 2)
                        return;
                    else
                    {
                        cout << "Invalid choice!" << endl;
                        return;
                    }
                }
            }
        }
        void viewPass(string accountNumber)
        {
            if(AccountDetails::account.find(accountNumber) != AccountDetails::account.end())
            {
                cout << "Decrypted Password : ";
                cout << encryptDecrypt(AccountDetails::account[accountNumber].password, false) << endl;
            }
            else
                cout << "Account does not exist" << endl;
        }
        void deposit(string accountNumber)
        {
            double amount;
            cout << "Enter the amount to deposit : ";
            cin >> amount;
            if(amount > 0)
            {
                cout << amount << " deposited successfully!" << endl;
                AccountDetails::account[accountNumber].balance += amount;
                addDetails(0, " Deposited", amount);
            }
            else
                cout << "Amount must be greater than zero!" << endl;
        }
        double withdraw(string accountNumber)
        {
            double amount;
            cout << "Enter the amount to withdraw : ";
            cin >> amount;
            if(amount > 0 && amount <= AccountDetails::account[accountNumber].balance)
            {
                AccountDetails::account[accountNumber].balance -= amount;
                addDetails(0, " Withdrawn", amount);
                return amount;
            }
            else
                cout << "Insufficient Balance!" << endl;
            return 0.0;
        }
        void viewBalance(string accountNumber)
        {
            cout << "Balance : " << AccountDetails::account[accountNumber].balance << endl;
        }
        void onlinePayment(string accountNumber)
        {
            int amount, choice;
            string accNum;
            transfer_again:
            cout << "Enter account number of the receiver : ";
            cin >> accNum;
            if(AccountDetails::account.find(accNum) != AccountDetails::account.end())
            {
                cout << "1. Enter amount to transfer" << endl;
                cout << "2. Cancel" << endl;
                cout << "Enter your choice : ";
                cin >> choice;
                switch(choice)
                {
                    case 1:
                        cout << "Enter amount : ";
                        cin >> amount;
                        if(amount <= AccountDetails::account[accountNumber].balance)
                        {
                            AccountDetails::account[accNum].balance += amount;
                            AccountDetails::account[accountNumber].balance -= amount;
                        }
                        else
                        {
                            cout << "Insufficient Balance" << endl;
                            goto transfer_again;
                        }
                        addDetails(0, " Transfered to " + accNum, amount);
                        filename = folderName + "/" + accNum + ".txt";
                        addDetails(0, " Received from " + accountNumber, amount);
                        filename = folderName + "/" + accountNumber + ".txt";
                        cout << "Payment Successful!" << endl;
                        break;
                    case 2:
                        return;
                    case 3:
                        cout << "Invalid Choice!" << endl;
                        goto transfer_again;
                }
            }
            else
            {
                cout << "Account Number does not exist" << endl;
                goto transfer_again;
            }
        }
        void closeAccount(string accountNumber)
        {
            string password;
            getPassword(password, accountNumber);
            int choice, amount;
            close:
            if(AccountDetails::account[accountNumber].balance)
            {
                cout << "\nYou must withdraw any remaining amount present before deleting the account" << endl;
                cout << "1. Withdraw the remaining amount" << endl;
                cout << "2. Cancel" << endl;
                cout << "Enter your choice: ";
                cin >> choice;
                switch(choice)
                {
                    case 1: 
                        amount = AccountDetails::account[accountNumber].balance;
                        AccountDetails::account[accountNumber].balance = 0;
                        if (std::remove(filename.c_str()) == 0) 
                        {
                            std::cout << "File successfully deleted.\n";
                            return;
                        }
                        else 
                        {
                            std::perror("Error deleting file\n");
                        }
                        break;
                    case 2:
                        return;
                    default:
                        cout << "Invalid Choice!" << endl;
                        goto close;
                }
            }   
        }
};
map<string, AccountDetails> AccountDetails::account;

int main()
{
    Bank b;
    int choice;
    double amount;
    string accountNumber;
    bool flag = true;
    while(flag)
    {
        menu:
            for(int i = 0; i < 30; cout << "~", i++);
            cout << "\n1. Exit" << endl;
            cout << "2. Create an Account" << endl;
            cout << "3. Login" << endl;
            for(int i = 0; i < 30; cout << "~", i++);
            cout << endl;
            cout << "Enter your choice : ";
            cin >> choice;
            if(sizeof(choice) != sizeof(int))
            {
                cout << "Invalid choice! Try Again." << endl;
                goto menu;
            }
            switch(choice)
            {
                case 1:
                    flag = false;
                    break;
                case 2:
                    cin.ignore();
                    b.createAccount();
                    break;
                case 3:
                    accountNumber = b.login();
                    if(accountNumber != "")
                    {
                        system("CLS");
                        cout << "Login Successful! How may we help you?" << endl << endl;
                        logged:
                        for(int i = 0; i < 30; cout << "~", i++);
                        cout << "\n1. Withdraw" << endl;
                        cout << "2. Deposit" << endl;
                        cout << "3. View Transaction History" << endl;
                        cout << "4. View Decrypted version of your password" << endl;
                        cout << "5. View Balance" << endl;
                        cout << "6. Online Transfer" << endl;
                        cout << "7. Close Account" << endl;
                        cout << "8. Logout" << endl;
                        for(int i = 0; i < 30; cout << "~", i++);
                        cout << "\nEnter your choice : ";
                        cin >> choice;
                        if(sizeof(choice) != sizeof(int))
                        {
                            cout << "Invalid choice! Try Again." << endl;
                            cin.ignore();
                            goto logged;
                        }
                        system("CLS");
                        switch(choice)
                        {
                            case 1:
                                amount = b.withdraw(accountNumber);
                                if(amount)
                                    cout << amount << " withdrawn successfully" << endl;
                                break;
                            case 2:
                                b.deposit(accountNumber);
                                break;
                            case 3:
                                b.seeTransactions();
                                break;
                            case 4:
                                b.viewPass(accountNumber);
                                break;
                            case 5:
                                b.viewBalance(accountNumber);
                                break;
                            case 6:
                                b.onlinePayment(accountNumber);
                                break;
                            case 7:
                                b.closeAccount(accountNumber);
                                break;
                            case 8:
                                break;
                        }
                        if(choice != 8 && choice != 7) goto logged;
                    }
                    else
                    {
                        cout << "Login Failed! Try again!" << endl;
                        break;
                    }
            }
    }
}