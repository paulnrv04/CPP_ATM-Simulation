// PROJECT 1 : ATM SIMULATION PROJECT
// BSIT - 2A Group 10

// Leader: Paul Nathan R. Valeña
// Prinze Kyle Santiago
// Timothy A. Talagtag
// Charles Justin Vizcarra

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <conio.h>
#include <limits>
#include <cstdlib>
#include <thread>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
using namespace std;

struct userInfo
{
    string accNum;
    string pinCode;
    string firstName;
    string lastName;
    string birthMonth;
    string birthDay;
    string birthYear;
    string contactNum;
    int balance;
};

struct Node
{
    userInfo info;
    Node* next;
    Node(userInfo atm) : info(atm), next(NULL) {}
};

class ATM
{
    private:
        Node* head;
        Node* receiver;
        bool fundTransferFlag = false;

        // Sets the cursor coordinates
        void gotoxy(int x, int y) {
            COORD setCoords;
            setCoords.X = x;
            setCoords.Y = y;
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), setCoords);
        }

        // Prints the text on the assigned coordinates
        void printto(int x, int y, const wstring& text) {
            gotoxy(x, y);
            wcout << text;
        }

        // switches wide string to string
        string wstring_to_string(const wstring& wstr) {
            string str(wstr.begin(), wstr.end());
            return str;
        }

        // switches string to wide string
        wstring string_to_wstring(const string& str) {
            return wstring(str.begin(), str.end());
        }

        // Waits for the user to press Enter
        void pressEnter(){
            wchar_t ch;
            do {
                ch = _getwch();
            } while (ch != 13);
        }

        // Display the empty Main Screen
        void nullMainMenu() {
            printto(10, 1,  L"┌─────────────────────────────────────────────────────────┐");
            printto(10, 2,  L"│  Scam ATM  │                                            │");
            printto(10, 3,  L"├─────────────────────────────────────────────────────────┤");
            printto(10, 4,  L"│                                                         │");
            printto(10, 5,  L"│                                                         │");
            printto(10, 6,  L"│                                                         │");
            printto(10, 7,  L"│                                                         │");
            printto(10, 8,  L"│                                                         │");
            printto(10, 9,  L"│                                                         │");
            printto(10, 10, L"│                                                         │");
            printto(10, 11, L"│                                                         │");
            printto(10, 12, L"│                                                         │");
            printto(10, 13, L"│                                                         │");
            printto(10, 14, L"├─────────────────────────────────────────────────────────┤");
            printto(10, 15, L"│                                                         │");
        }

        // Display the Status Screen
        void statusMenu(){
            printto(10, 15, L"│                               [Press Enter to Proceed]  │");
            printto(10, 16, L"├─────────────────────────────────────────────────────────┤");
            printto(10, 17, L"│  Status:                                                │");
            printto(10, 18, L"│                                                         │");
            printto(10, 19, L"│   [                                                 ]   │");
            printto(10, 20, L"│   [                                                 ]   │");
            printto(10, 21, L"└─────────────────────────────────────────────────────────┘");
        }

        // Display the ATM Status
        void atmStatusMenuNotInserted(){
            printto(75, 1, L"┌─────────────────────────────────┐");
            printto(75, 2, L"│        ATM - Not Inserted       │");
            printto(75, 3, L"└─────────────────────────────────┘");
        }

        // Overwrites the ATM Status
        void atmStatusMenuInserted(){
            atmStatusMenuNotInserted();
            printto(84, 2, L"ATM - Inserted    ");
        }

        // Display the Receipt and Money printer
        void receiptMenu(){
            printto(75, 4,  L"                                   ");
            printto(75, 5,  L"┌─────────────────────────────────┐");
            printto(75, 6,  L"│        Take Receipt Here        │");
            printto(75, 7,  L"└─────────────────────────────────┘");

            printto(75, 17, L"┌─────────────────────────────────┐");
            printto(75, 18, L"│         Take Money Here         │");
            printto(75, 19, L"└─────────────────────────────────┘");
        }

        // Display the Registration Module Screen
        void registerMenu(){
            nullMainMenu();
            printto(26, 2,  L"Account Registration ");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"    Account Number    : [       ]                      ");
            printto(13, 7,  L"[ 1 ] First Name      : [                           ]  ");
            printto(13, 8,  L"[ 2 ] Last Name       : [                           ]  ");
            printto(13, 9,  L"[ 3 ] Birthday        : [ MM ] - [ DD ] - [ YYYY ]     ");
            printto(13, 10, L"[ 4 ] Contact Number  : [ +63            ]             ");
            printto(13, 11, L"[ 5 ] PIN [4 digits]  : [      ]                       ");
            printto(13, 12, L"      Confirm PIN     : [      ]                       ");
        }

        // Display the Account Log In Screen
        void loginMainMenu(){
            nullMainMenu();
            printto(26, 2,  L"Account Log In       ");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"    Account Number    : [       ]                      ");
            printto(13, 8,  L"    PIN [4 digits]    : [      ]                       ");
            printto(13, 9,  L"    Confirm PIN       : [      ]                       ");
        }

        // Display the Transaction Module Screen
        void transactionMainMenu(){
            printto(26, 2,  L"Transaction Module   ");
            printto(13, 7,  L"[ 1 ] Check Balance                           │        ");
            printto(13, 8,  L"[ 2 ] Withdraw Fund                           │        ");
            printto(13, 9,  L"[ 3 ] Deposit Fund                            │        ");
            printto(13, 10, L"[ 4 ] Fund Transfer                           │        ");
            printto(13, 11, L"[ 5 ] Change PIN Code                         │        ");
            printto(13, 12, L"[ 6 ] Exit Program                            │        ");

        }

        // Display the Check Balance Feature Screen
        void checkBalanceMenu(){
            nullMainMenu();
            printto(26, 2,  L"Check Account Balance");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"Account Number        : [       ]");
            printto(13, 7,  L"[ 1 ] Check Balance                                    ");
            printto(13, 9,  L"  Account's Balance   : [ ₱       ]                    ");
        }

        // Display the Fund Withdraw Feature Screen
        void withdrawMenu(){
            nullMainMenu();
            printto(26, 2,  L"Fund Withdraw        ");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"Account Number        : [       ]                      ");
            printto(13, 7,  L"[ 2 ] Fund Withdraw                                    ");
            printto(13, 9,  L"  Amount to Withdraw  : [ ₱       ]                    ");
        }

        // Display the Fund Deposit Feature Screen
        void depositMenu(){
            nullMainMenu();
            printto(26, 2,  L"Fund Deposit         ");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"Account Number        : [       ]                      ");
            printto(13, 7,  L"[ 3 ] Fund Deposit                                     ");
            printto(13, 9,  L"  Amount to Deposit   : [ ₱       ]                    ");
        }

        // Display the Fund Transfer Feature Screen
        void fundTransferMenu(){
            nullMainMenu();
            printto(26, 2,  L"Fund Transfer        ");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"Account Number        : [       ]                      ");
            printto(13, 7,  L"[ 4 ] Fund Transfer                                    ");
            printto(13, 9,  L"  Transfer to         : [       ]                      ");
            printto(13, 10, L"  Amount to Transfer  : [ ₱       ]                    ");
        }

        // Display the Change Pin Feature Screen
        void changePinCodeMenu(){
            nullMainMenu();
            printto(26, 2,  L"Change Settings [PIN]");
            printto(13, 5,  L"WELCOME APPLICANT,");
            printto(13, 6,  L"Account Number        : [       ]                      ");
            printto(13, 7,  L"[ 5 ] Change PIN Code                                  ");
            printto(13, 9,  L"  Enter Old PIN       : [      ]                       ");
            printto(13, 10, L"  [ New PIN can't be the same as Old PIN ]             ");
            printto(13, 11, L"  Enter New PIN       : [      ]                       ");
            printto(13, 12, L"  Confirm New PIN     : [      ]                       ");
        }

        // Prints out the Transaction Receipt
        void printReceipt(int opt, int transactID, wstring accNum, wstring balance, wstring amount, wstring receiver){
            printto(75, 8,  L"│");           printto(109, 8,  L"│");
            printto(75, 9,  L"│");           printto(109, 9,  L"│");
            printto(75, 10, L"│  Transact ID   : [          ]   │");
            printto(75, 11, L"│  Account Num   : [       ]      │");
            printto(75, 12, L"│  Amount        : [ ₱       ]    │");
            printto(75, 13, L"│");          printto(109, 13,  L"│");
            printto(75, 14, L"│");          printto(109, 14,  L"│");
            printto(75, 15, L"└─────────────────────────────────┘");

            switch (opt){
                case 1 : // withdraw
                    printto(84, 9,  L"[ Fund Withdraw ]");
                    gotoxy(96, 10); wcout << transactID;
                    gotoxy(96, 11); wcout << accNum;
                    gotoxy(98, 12); wcout << amount;
                    printto(78, 13, L"Balance       : [ ₱         ]"); gotoxy(98, 13); wcout << balance;
                    break;
                case 2 : // deposit
                    printto(84, 9,  L"[ Fund Deposit  ]");
                    gotoxy(96, 10); wcout << transactID;
                    gotoxy(96, 11); wcout << accNum;
                    gotoxy(98, 12); wcout << amount;
                    printto(78, 13, L"Balance       : [ ₱         ]"); gotoxy(98, 13); wcout << balance;
                    break;
                case 3 : // transfer
                    printto(84, 9,  L"[ Fund Transfer ]");
                    gotoxy(96, 10); wcout << transactID;
                    gotoxy(96, 11); wcout << accNum;
                    gotoxy(98, 12); wcout << amount;
                    printto(78, 13, L"Transfer to   : [       ]    "); gotoxy(96, 13); wcout << receiver;
                    break;
                default :
                    break;
            }
        }

        // Prints out the Money
        void printMoney(wstring amount){
            printto(75, 20, L"│");          printto(109, 20,  L"│");
            printto(86, 20, L"[ ₱         ]"); gotoxy(90, 20); wcout << amount;
            printto(75, 21, L"└─────────────────────────────────┘");
        }

        // Removes the Receipt after transaction
        void removeReceipt(){
            printto(75, 8,  L"                                   ");
            printto(75, 9,  L"                                   ");
            printto(75, 10, L"                                   ");
            printto(75, 11, L"                                   ");
            printto(75, 12, L"                                   ");
            printto(75, 13, L"                                   ");
            printto(75, 14, L"                                   ");
            printto(75, 15, L"                                   ");
            printto(75, 20, L"                                   ");
            printto(75, 21, L"                                   ");
        }

        // Generate the first 4 digits of Account Number
        int genDigitsForATM(const string& atmNumber){
            int genFirst4Digits = atmNumber.length();
            int sum = 0;
            bool isSecond = true;
            for (int i = genFirst4Digits - 1; i >= 0; i--){
                int digit = atmNumber[i] - '0';
                if (isSecond){
                    digit *= 2;
                    if (digit > 9){
                        digit -= 9;
                    }
                }
                sum += digit;
                isSecond = !isSecond;
            }
            int checkDigit = (10 - (sum % 10)) % 10;
            return checkDigit;
        }

        // Generate the last digit of Account Number
        string genATMNum(){
            string atmNumber = "";
            for (int i = 0; i < 4; i++){
                atmNumber += to_string(rand() % 10);
            }
            int checkDigit = genDigitsForATM(atmNumber);
            atmNumber += to_string(checkDigit);
            return atmNumber;
        }

        // Locates the user using Account Number
        Node* findUser(const string& accNum){
            Node* findAccount = head;
            while (findAccount != NULL){
                if (findAccount->info.accNum == accNum){
                    return findAccount;
                }
                findAccount = findAccount->next;
            }
            return NULL;
        }

        // Checks if the user already exist using name
        bool userExist(userInfo user) {
            Node *temp = head;
            while (temp != NULL) {
                if (temp->info.firstName == user.firstName && temp->info.lastName == user.lastName) {
                    return true;
                }
                temp = temp->next;
            }
            return false;
        }

        // Locates the USB Drive by looping through drive letters from 'D' to 'Z'
        bool findUSBDrive(string& usbPath) {
            for (char drive = 'D'; drive <= 'Z'; ++drive) {
                string path = string(1, drive) + ":/";

                // Check if the drive exists and is ready (indicates it is a USB)
                UINT driveType = GetDriveTypeA(path.c_str());
                if (driveType == DRIVE_REMOVABLE) {
                    usbPath = path; // Set the usbPath to the found USB drive
                    return true; // USB drive found
                }
            }
            return false; // USB drive not found
        }

        // Updates the Fund Transfer's receiver's USB File
        bool usbFileUpdater(Node* receiver) {
            string usbPath;
            if (!findUSBDrive(usbPath)) {
                cout << "\nFailed to find a USB drive to save the account information!" << endl;
                return false;
            }

            userInfo user;
            ofstream usbFile(usbPath + "/ATMCardInfo.txt");
            if (usbFile.is_open()) {
                usbFile << receiver->info.firstName << " " << receiver->info.lastName << "\n" << receiver->info.accNum << " " << receiver->info.birthMonth << " " << receiver->info.birthDay << " " << receiver->info.birthYear << " " << receiver->info.contactNum << " " << receiver->info.pinCode << " " << receiver->info.balance << endl;
                usbFile.close();
                cout << "New balance: " << receiver->info.balance << endl;
                system("pause");
                return true;
            } else {
                //cout << "\nFailed to save account information to USB!" << endl;
                return false;
            }
        }

        // Saves the information of the user in the USB
        void saveUserInUSB(const userInfo& user) {
            string usbPath;
            if (!findUSBDrive(usbPath)) {
                cout << "\nFailed to find a USB drive to save the account information!" << endl;
                return;
            }
            ofstream usbFile(usbPath + "/ATMCardInfo.txt"); // Open the file on the detected USB drive
            if (usbFile.is_open()) {
                usbFile << user.firstName << " " << user.lastName << " \n"
                        << user.accNum << " " << user.birthMonth << " " << user.birthDay << " "
                        << user.birthYear << " " << user.contactNum << " " << user.pinCode
                        << " " << user.balance << endl;
                usbFile.close();
                //cout << "\nAccount information saved to USB!" << endl;
            } else {
                //cout << "\nFailed to save account information to USB!" << endl;
            }
        }

        // Loads the information of the user from the USB
        bool loadUserFromUSB(userInfo& user) {
            string usbPath;
            if (!findUSBDrive(usbPath)) {
                cout << "USB drive with ATMCardInfo.txt not found!" << endl;
                return false;
            }

            ifstream usbFile(usbPath + "/ATMCardInfo.txt");
            if (!usbFile.is_open()) {
                cout << "Error reading the ATM card info!" << endl;
                return false;
            }

            string fullName;
            getline(usbFile, fullName);
            // Separate the full name into first and last name
            size_t lastSpace = fullName.find_last_of(" ");
            if (lastSpace != string::npos) {
                user.firstName = fullName.substr(0, lastSpace); // Everything before the last space
                user.lastName = fullName.substr(lastSpace + 1); // The last word as last name
            } else {
                user.firstName = fullName; // If no space is found, treat it as a single-word first name
                user.lastName = "";
            }

            usbFile >> user.accNum >> user.pinCode >> user.birthMonth >> user.birthDay >> user.birthYear >> user.contactNum >> user.balance;

            usbFile.close();
            return true;
        }

        // Saves the information of the user in the Desktop
        void saveFile(){
            ofstream file("ATMData.txt");
            if (!file) {
                cout << "Error opening file for saving.\n";
                return;
            }
            Node* newRecord = head;
            while (newRecord != NULL) {
                file << newRecord->info.firstName << " " << newRecord->info.lastName << "\n";
                file << newRecord->info.accNum << " " << newRecord->info.pinCode << " " << newRecord->info.birthMonth << " " << newRecord->info.birthDay << " " << newRecord->info.birthYear << " " << newRecord->info.contactNum << " " << newRecord->info.balance << endl;
                newRecord = newRecord->next;
            }
            file.close();
        }

        // Loads the information of the user from the USB
        void loadFile(){
            ifstream file("ATMData.txt");
            if (!file){
                cout << "File not found! New Machine Detected!\n";
                return;
            }
            head = NULL;
            userInfo tempUser;
            string fullName;
            while (getline(file, fullName)){ // Read the full name line
                size_t lastSpace = fullName.find_last_of(" ");
                if (lastSpace != string::npos) {
                    tempUser.firstName = fullName.substr(0, lastSpace); // Everything before the last space
                    tempUser.lastName = fullName.substr(lastSpace + 1); // The last word as last name
                } else {
                    tempUser.firstName = fullName; // If no space is found, treat it as a single-word first name
                    tempUser.lastName = "";
                }
                file >> tempUser.accNum >> tempUser.pinCode >> tempUser.birthMonth >> tempUser.birthDay >> tempUser.birthYear >> tempUser.contactNum >> tempUser.balance;
                file.ignore();

                Node* newNode = new Node(tempUser);
                newNode->next = head;
                head = newNode;
            }
            file.close();
            cout << "Data loaded successfully.\n";
            system("cls");
        }

        // Saves every transaction in the Desktop
        void saveTransaction(Node* user, string amount, const string& action, int transactID) {
            ofstream outFile("TransacHistory.txt", ios::app);
            outFile << setTime() << " - Transaction No. : " << transactID << "\n" << user->info.firstName<< " " << user->info.lastName << " " << action << " "  << amount << "\n" << "Acc Num. :  " <<  user->info.accNum << " " << "New Balance - " << user->info.balance << endl;
            outFile.close();
        }

        // Saves the incremented transaction number in the Desktop
        void saveTransactionNumber(int& transactionNumber) {
           ofstream outFile("transaction_number.txt");
           if (outFile.is_open()) {
                outFile << transactionNumber;
                outFile.close();
            }
        }

        // Loads the incremented transaction number from the Desktop
        void loadTransactionNumber(int& transactionNumber) {
            ifstream inFile("transaction_number.txt");
            if (inFile.is_open()) {
                inFile >> transactionNumber;
                inFile.close();
            } else {
                transactionNumber = 0; // Initialize to 0 if the file doesn't exist
            }
        }

        // Sets the date and time of when the transaction was done
        string setTime() {
            time_t hist = time(0);
            char* dt = ctime(&hist); // ctime returns a string in format: "Day Mon DD HH:MM:SS YYYY\n"
            string dateTime(dt); // Convert to string
            dateTime.pop_back(); // Remove the newline character at the end
            return dateTime;
        }

        // Check Balance Feature
        void checkBalance(Node* user) {
            int tries = 4;
            if (user != NULL){
                checkBalanceMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
                wstring accNum = string_to_wstring(user->info.accNum); printto(39, 6, accNum);
                gotoxy(40, 9); wcout << user->info.balance << endl;

                printto(18, 19, L"Current Balance can be seen on the screen.   ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                userMenu(user);
            } else {
                printto(18, 19, L"Unable to do task. User not found.           ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                userMenu(user);
            }
        }

        // Sets the Transaction ID Number
        int setID(){
            static int transactNum = 0;
            loadTransactionNumber(transactNum);
            int year = 2024;

            int transactID = year * 10000 + transactNum;
            //2024000 + num

            transactNum++;
            saveTransactionNumber(transactNum);

            return transactID;
        }

        // Validates the Amount Input
        string validAmount(int y){
            string amountStr;
            int ctr = 0;
            printto(41, y, L"     ");
            gotoxy(41, y);
            while (true) {
                wchar_t ch = _getwch(); // Read a wide character
                if (ch == L'\b') { // Backspace
                    if (ctr > 0) {
                        ctr--;
                        amountStr.pop_back(); // Remove the last input
                        wcout << L"\b \b"; // Move back, print space to overwrite, and move back again
                    }
                } else if (iswdigit(ch)) { // Only allow digit inputs
                    if (ctr < 5) {
                        amountStr += ch; // Add recent input
                        wcout << ch; // Display the character
                        ctr++;
                    }
                } else if (ctr > 2 || ctr < 5 && ch == 13) { // Enter key
                    int amount = stoi(amountStr);
                    if (amount > 25000){
                        printto(18, 19, L"Invalid Amount. Must be ₱25000 or lower.     ");
                        printto(18, 20, L"If want to proceed, go to physical bank      ");
                        gotoxy(58, 20); pressEnter();
                        printto(41, y, L"     "); gotoxy(41, y);
                        amountStr.clear();
                        ctr = 0;
                        continue;
                    } else {
                        break;
                    }
                }
            }
            printto(18, 20, L"                                             ");
            return amountStr;
        }

        // Fund Withdraw Feature
        void withdraw(Node* user) {
            double maintainingBal = 200; string action = "Withrawed";
            withdrawMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = string_to_wstring(user->info.accNum); printto(39, 6, accNum);
            string input = validAmount(9);

            int amount = 0;
            for (char c : input){
                amount = amount * 10 + (c - '0'); // converts string
            }

            if (user != NULL){
                if (amount % 100 == 0 && amount < user->info.balance && (user->info.balance - amount) >= maintainingBal){
                    user->info.balance -= amount;
                    int transactID = setID();
                    printto(18, 19, L"Would you like a printed receipt [Y/N]?      ");
                    wstring balanceWStr = string_to_wstring(to_string(user->info.balance));
                    wstring amm = string_to_wstring(to_string(amount));

                    if(confirmToProceed()){
                        printReceipt(1, transactID, accNum, balanceWStr, amm, L"");
                        printMoney(amm);
                    } else {
                        printto(15, 11, L"Transaction ID      : [          ]"); gotoxy(39, 11); wcout << transactID;
                        printto(15, 12, L"Balance             : [ ₱         ]"); gotoxy(41, 12); wcout << balanceWStr;
                    }

                    printto(18, 19, L"Fund Withdrawal Successful.                  ");
                    printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                    gotoxy(46, 20); pressEnter();
                    removeReceipt();

                    this->receiver = receiver;
                    fundTransferFlag = true;
                    saveFile();
                    saveUserInUSB(user->info);
                    saveTransaction(user, input, action, transactID);
                    userMenu(user);
                } else {
                    if (amount > user->info.balance){
                        printto(18, 19, L"Insufficient Funds to Withdraw.              ");
                        gotoxy(18, 20); wcout << L"Current Balance: ₱ " << user->info.balance;
                        gotoxy(53, 20); pressEnter();
                        withdraw(user);
                    } else if (amount % 100 != 0) {
                        printto(18, 19, L"Invalid Amount. Must be divisible by 100.    ");
                        printto(18, 20, L"We cannot release coins in the machine.      ");
                        gotoxy(58, 20); pressEnter();
                        withdraw(user);
                    } else {
                        printto(18, 19, L"Exceeded the Maintaining Balance.            ");
                        gotoxy(18, 19); wcout << L"Allowed amount to Withdraw: ₱ " << (user->info.balance - maintainingBal);
                        gotoxy(54, 20); pressEnter();
                        withdraw(user);
                    }
                }
            } else {
                printto(18, 19, L"Unable to do task. User not found.           ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                userMenu(user);
            }
        }

        // Fund Deposit Feature
        void deposit(Node* user) {
            double minimumDeposit = 100; string action = "Deposited";
            depositMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = string_to_wstring(user->info.accNum); printto(39, 6, accNum);
            string input = validAmount(9);

            int amount = 0;
            for (char c : input){
                amount = amount * 10 + (c - '0'); // converts string
            }

            if (user != NULL){
                if (amount >= minimumDeposit && amount % 100 == 0) {
                    user->info.balance += amount;
                    int transactID = setID();
                    printto(18, 19, L"Would you like a printed receipt [Y/N]?      ");
                    wstring balanceWStr = string_to_wstring(to_string(user->info.balance));
                    wstring amm = string_to_wstring(to_string(amount));

                    if(confirmToProceed()){
                        printReceipt(1, transactID, accNum, balanceWStr, amm, L"");
                    } else {
                        printto(15, 11, L"Transaction ID      : [          ]"); gotoxy(39, 11); wcout << transactID;
                        printto(15, 12, L"Balance             : [ ₱         ]"); gotoxy(41, 12); wcout << balanceWStr;
                    }

                    printto(18, 19, L"Fund Deposit Successful.                     ");
                    printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                    gotoxy(46, 20); pressEnter();
                    removeReceipt();

                    this->receiver = receiver;
                    fundTransferFlag = true;
                    saveFile();
                    saveUserInUSB(user->info);
                    saveTransaction(user, input, action, transactID);
                    userMenu(user);
                } else {
                    if(amount < minimumDeposit){
                        printto(18, 19, L"Money to be deposited must be greater than 100");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(46, 20); pressEnter();
                        deposit(user);
                    } else {
                        printto(18, 19, L"Invalid Amount. Must be divisible by 100.    ");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(45, 20); pressEnter();
                        deposit(user);
                    }
                }
            } else {
                printto(18, 19, L"Unable to do task. User not found.           ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                userMenu(user);
            }
        }

        // Fund Transfer Feature
        void fundTransfer(Node* sender){
            string action = "Transferred";
            fundTransferMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring senderNum = string_to_wstring(sender->info.accNum); printto(39, 6, senderNum);
            int ctr = 0; double minimumTransfer = 100;
            wstring receiverAccNum;
            gotoxy(39, 9);

            while (true) {
                wchar_t ch = _getwch(); // Read a wide character

                if (ch == L'\b') { // Backspace
                    if (ctr > 0) {
                        ctr--;
                        receiverAccNum.pop_back(); // Remove the last input
                        wcout << L"\b \b"; // Move back, print space to overwrite, and move back again
                    }
                } else if (iswdigit(ch)) { // Only allow digit inputs
                    if (ctr < 5) {
                        receiverAccNum += ch; // Add recent input
                        wcout << ch; // Display the character
                        ctr++;
                    }
                } else if (ctr == 5 && ch == 13) { // Enter key
                    break;
                }
            }

            Node* receiver = findUser(wstring_to_string(receiverAccNum));
            if (receiver == NULL) {
                printto(18, 19, L"Account Number is not enrolled.              ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                userMenu(sender);
            } else {
                printto(18, 19, L"Receiver's Account Number has been found.    ");
                string input = validAmount(10);
                int amount = stoi(input);

                if (sender != NULL && receiver != NULL){
                    if (amount >= minimumTransfer && amount % 100 == 0 && amount < sender->info.balance){
                        sender->info.balance -= amount;
                        receiver->info.balance += amount;
                        int transactID = setID();
                        printto(18, 19, L"Would you like a printed receipt [Y/N]?      ");
                        wstring balanceWStr = string_to_wstring(to_string(sender->info.balance));
                        wstring amm = string_to_wstring(to_string(amount));
                        wstring receiverNum = string_to_wstring(receiver->info.accNum);

                        if(confirmToProceed()){
                            printReceipt(3, transactID, senderNum, balanceWStr, amm, receiverNum);
                        } else {
                            printto(15, 11, L"Transaction ID      : [          ]"); gotoxy(39, 11); wcout << transactID;
                            printto(15, 12, L"Balance             : [ ₱         ]"); gotoxy(41, 12); wcout << balanceWStr;
                        }

                        printto(18, 19, L"Fund Transfer Successful.                    ");
                        printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                        gotoxy(46, 20); pressEnter();
                        removeReceipt();

                        this->receiver = receiver;
                        fundTransferFlag = true;
                        saveFile();
                        saveUserInUSB(sender->info);
                        saveTransaction(sender, input, action, transactID);
                        userMenu(sender);
                    } else {
                        if (amount < minimumTransfer){
                            printto(18, 19, L"Money to be transferred must be greater than 100");
                            printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                            gotoxy(46, 20); pressEnter();
                            fundTransfer(sender);
                        } else if (amount % 100 != 0) {
                            printto(18, 19, L"Invalid Amount, Must be divisble by 100.    ");
                            printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                            gotoxy(46, 20); pressEnter();
                            fundTransfer(sender);
                        } else {
                            printto(18, 19, L"Exceeded the Maintaining Balance.            ");
                            printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                            gotoxy(46, 20); pressEnter();
                            fundTransfer(sender);
                        }
                    }
                } else {
                    printto(18, 19, L"Unable to do task. User not found.        ");
                    printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                    gotoxy(46, 20); pressEnter();
                    userMenu(sender);
                }
            }
        }

        // Use to Encrypt and Decrypt the Pin Code
        string encryptPin(const string& pinCode) {
            string encryptedPin = pinCode;
            for (char& ch : encryptedPin) {
                ch = ch + 500; // caesar cipher buut adds 500 to encrypt/decrypt
            }
            return encryptedPin;
        }

        // Validates the Pin Input
        string validPin(){
            string pin;
            int ctr = 0;

            while (true){
                wchar_t ch = _getwch();

                if (ch == '\b'){ // backspace
                    if (ctr > 0){
                        ctr--;
                        pin.pop_back(); // Remove the last input
                        wcout << "\b \b"; // Overwrite the character with backspace
                    }
                } else if (isdigit(ch)){ // is input a digit
                    if (ctr < 4) { // limit to 4
                        pin += ch; // add recent input
                        wcout << '*'; // display ''
                        ctr++;
                    }
                } else if (ctr == 4 && ch == 13){
                    // if 4 digits is reached and press enter, then break from while loop
                    break;
                }
            }

            return pin;
        }

        // Limits the Pin Input to 3
        bool limitPinTries(int tries){
            if (tries > 0){
                gotoxy (18, 19); wcout <<"Invalid Pin Code! Only " << tries << " tries left.         " << endl;
                printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                gotoxy(46, 20); pressEnter();
                printto(18, 19, L"                                             ");
                printto(18, 20, L"                                             ");
                return true;
            } else {
                printto(18, 19, L"Access DENIED! No tries left.                ");
                printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                gotoxy(46, 20); pressEnter();
                return false;
            }
        }

        // Change Pin Code Feature
        void changePinCode(Node *temp){
            int opt; int tries = 4;
            changePinCodeMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = string_to_wstring(temp->info.accNum); printto(39, 6, accNum);
            string enteredPin;
            while(tries > 0){
                gotoxy(39, 9);
                enteredPin = validPin();
                string encryptedPin = encryptPin(enteredPin);

                if (login(temp->info.accNum, encryptedPin, temp)){
                    editPass(temp, enteredPin);
                } else {
                    tries--;
                    if (limitPinTries(tries)){
                        printto(39, 9, L"    ");
                        continue;
                    } else {
                        userMenu(temp);
                    }
                }
            }
        }

        // Input and Save the New Pin
        void editPass(Node *temp, string oldPin) {
            string usbPath = "F:/";

            gotoxy(39, 11);
            string newPin = validPin();

            if (newPin != oldPin){
                while(true){
                    gotoxy(39, 12);
                    string confirmPin = validPin();

                    // check if the old pin and new pin is not the same too
                    if (confirmPin == newPin) {
                        temp->info.pinCode = encryptPin(newPin);
                        saveFile();
                        saveUserInUSB(temp->info);
                        printto(18, 19, L"Pin has been updated successfully.           ");
                        printto(18, 20, L"[ Enter ] to Go to Menu ...                  ");
                        gotoxy(46, 20); pressEnter();
                        userMenu(temp);
                    } else {
                        printto(39, 12, L"    ");
                        printto(18, 19, L"Invalid Input. New Pin doesn't match.        ");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(45, 20); pressEnter();
                        continue;
                    }
                }
            } else {
                printto(39, 11, L"    ");
                printto(18, 19, L"Invalid Input. New Pin is the same as Old.   ");
                printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                gotoxy(45, 20); pressEnter();
                editPass(temp, oldPin);
            }
        }

    public:
        ATM() : head(NULL){
            loadFile();
            srand(time(0));
        }

        ~ATM(){
            while (head != NULL){
                Node* temp = head;
                head = head->next;      delete temp;
            }
        }

        // Checks if the ATM is inserted or not yet
        void insertATMCard() {
            string usbPath;
            bool usbDetected = false;
            userInfo user;

            while (!usbDetected) {
                statusMenu(); nullMainMenu(); atmStatusMenuNotInserted();

                while (!findUSBDrive(usbPath)) {
                    printto(80, 4, L"                         ");
                    printto(80, 5, L"┌───────────────────────┐");
                    printto(80, 6, L"│"); printto(104, 6, L"│");
                    printto(80, 7, L"│"); printto(104, 7, L"│");
                    printto(80, 8, L"│"); printto(104, 8, L"│");
                    printto(80, 9, L"│"); printto(104, 9, L"│");
                    printto(80, 10, L"│"); printto(104, 10, L"│");
                    printto(80, 11, L"│"); printto(104, 11, L"│");
                    printto(80, 12, L"│"); printto(104, 12, L"│");
                    printto(80, 13, L"│"); printto(104, 13, L"│");
                    printto(80, 14, L"│                       │");
                    printto(80, 15, L"│"); printto(104, 15, L"│");
                    printto(80, 16, L"│"); printto(104, 16, L"│");
                    printto(80, 17, L"└───────────────────────┘");
                    this_thread::sleep_for(chrono::milliseconds(1500));

                    printto(80, 4, L"│"); printto(104, 4, L"│");
                    printto(80, 5, L"│                       │");
                    printto(80, 6, L"│"); printto(104, 6, L"│");
                    printto(80, 7, L"│"); printto(104, 7, L"│");
                    printto(80, 8, L"│"); printto(104, 8, L"│");
                    printto(80, 9, L"│"); printto(104, 9, L"│");
                    printto(80, 10, L"│"); printto(104, 10, L"│");
                    printto(80, 11, L"│"); printto(104, 11, L"│");
                    printto(80, 12, L"│"); printto(104, 12, L"│");
                    printto(80, 13, L"│"); printto(104, 13, L"│");
                    printto(80, 14, L"└───────────────────────┘");
                    printto(80, 15, L"                         ");
                    printto(80, 16, L"                         ");
                    printto(80, 17, L"                         ");
                    this_thread::sleep_for(chrono::milliseconds(1500));
                }

                if (!loadUserFromUSB(user)) {
                    atmStatusMenuInserted();
                    printto(18, 19, L"USB / ATM Card is not yet registered.        ");
                    printto(18, 20, L"Proceed to Registration ...                  ");
                    gotoxy(46, 20); pressEnter();
                    atmInMachine();
                    registerUser(user);
                } else {
                    atmStatusMenuInserted();
                    cout << "ATM Card has been Detected." << endl;

                    if (findUser(user.accNum)) {
                        // User exists in the system, proceed with login or fund transfer check
                        usbDetected = true;
                        if (receiver != nullptr && user.accNum == receiver->info.accNum) {
                            // Fund transfer logic, if applicable
                            cout << "Receiver balance before update: " << receiver->info.balance << endl;
                            if (fundTransferFlag) {
                                if (usbFileUpdater(receiver)) {
                                    cout << "Account information updated successfully on the USB." << endl;
                                    cout << "Receiver balance after update: " << receiver->info.balance << endl;
                                } else {
                                    cout << "Failed to update account information on the USB." << endl;
                                }
                                fundTransferFlag = false;
                                receiver = NULL;
                            }
                            system("pause");
                            system("cls");
                        } else {
                            // No match with receiver's account
                            cout << "The inserted ATM card does not belong to the receiver." << endl;
                        }
                        atmInMachine();
                        loginUser(user); // Proceed to login
                    } else {
                        // User not found in the system
                        printto(18, 19, L"USB / ATM Card is not enrolled.              ");
                        printto(18, 20, L"Cannot proceed to Log In ...                 ");
                        gotoxy(47, 20); pressEnter();
                        this_thread::sleep_for(chrono::seconds(2));
                        removeATMCard(); // User not found, prompt to remove the card
                    }
                }
            }
        }

        // Removes the ATM Animation on the screen
        void atmInMachine(){
            printto(80, 4, L" "); printto(104, 4, L" ");
            printto(80, 5, L" "); printto(104, 5, L" ");
            printto(80, 6, L" "); printto(104, 6, L" ");
            printto(80, 7, L" "); printto(104, 7, L" ");
            printto(80, 8, L" "); printto(104, 8, L" ");
            printto(80, 9, L" "); printto(104, 9, L" ");
            printto(80, 10, L" "); printto(104, 10, L" ");
            printto(80, 11, L" "); printto(104, 11, L" ");
            printto(80, 12, L" "); printto(104, 12, L" ");
            printto(80, 13, L" "); printto(104, 13, L" ");
            printto(80, 14, L"                         ");
        }

        // Asks the user to remove the ATM
        void removeATMCard() {
            string usbPath;
            bool usbDetected = true;
            while (usbDetected) {
                if (findUSBDrive(usbPath)) {
                    printto(18, 19, L"Please Remove Your USB / ATM Card.           ");
                    printto(18, 20, L"                                             ");
                    this_thread::sleep_for(chrono::seconds(2));
                } else {
                    printto(18, 20, L"USB / ATM has been removed.                  ");
                    this_thread::sleep_for(chrono::seconds(2));
                    system("cls");
                    usbDetected = false;
                    insertATMCard();
                }
            }
        }

        // Checks if the user choose Y or N
        bool confirmToProceed(){
            gotoxy(58, 19);
            string confirm = "";
            int ctr = 0;
            while (true) {
                wchar_t ch = _getwch();
                if (ch == '\b') {  // Handle backspace
                    if (ctr > 0) {
                        confirm.pop_back();
                        wcout << "\b \b";  // Move back, erase character
                        ctr--;
                    }
                } else if (iswdigit(ch)){
                    continue;
                } else if (iswalpha(ch) && ctr < 1){
                    if (ch == 'Y' || ch == 'y') {
                        confirm = ch;
                        wcout << ch; // Display the choice
                        ctr++;
                    } else if (ch == 'N' || ch == 'n') {
                        confirm = ch;
                        wcout << ch; // Display the choice
                        ctr++;
                    }
                } else if (ctr == 1 && ch == 13){
                    if (confirm == "Y" || confirm == "y") {
                        return true;  // User confirmed with 'Y'
                    } else if (confirm == "N" || confirm == "n") {
                        return false;  // User canceled with 'N'
                    }
                }
            }
        }

        // Asks the user which input they want to change
        string changeInput() {
            printto(18, 19, L"Enter your choice [1-5] :                    ");
            gotoxy(44, 19);
            string choice = "";
            int ctr = 0;
            while (true) {
                wchar_t ch = _getwch(); // Read input character
                if (ch == '\b') {  // Handle backspace
                    if (ctr > 0) {
                        choice.pop_back();
                        wcout << "\b \b";  // Move back, erase character
                        ctr--;
                        gotoxy(44, 19);
                    }
                } else if (iswdigit(ch)) {
                    if (ch >= '1' && ch <= '5') {
                        choice += ch;
                        wcout << ch; // Display the choice
                        ctr++;
                    }
                } else if (ctr == 1 && ch == 13) {
                    break;
                } else {
                    printto(20, 20, L"Invalid choice. Please enter between [1-6] ");
                    gotoxy(44, 20);
                }
            }
            return choice;
        }

        // Validates the Name Input
        wstring validName(){
            wstring name;
            int ctr = 0;
            while (true) {
                wchar_t ch = _getwch();
                if (ch == L'\b') { // Backspace
                    if (ctr > 0) {
                        ctr--;
                        name.pop_back(); // Remove the last input
                        wcout << L"\b \b"; // Move back, print a space to overwrite, and move back again
                    }
                } else if (iswalpha(ch) || (ch == L' ' && !name.empty() && name.back() != L' ')) {
                    // Allow letters and spaces, but prevent consecutive spaces
                    if (ctr < 25){
                        name += ch; // Add recent input
                        wcout << ch;
                        ctr++;
                    }

                } else if (!name.empty() && ch == 13 && name.length() >= 2) {
                    break; // Name must be at least 2 characters long before breaking
                } else if (iswdigit(ch)) {
                    continue; // Ignore digit inputs
                }
            }
            return name;
        }

        // Validates the Birth Month Input
        string validMonth() {
            string MM = "";
            int ctr = 0;
            printto(39, 9, L"  ");
            gotoxy(39, 9); // Position for MM input

            while (true) {
                wchar_t ch = _getwch();  // Capture input

                if (ch == '\b') {  // Handle backspace
                    if (ctr > 0) {
                        MM.pop_back();
                        wcout << "\b \b";  // Move back, erase character
                        ctr--;
                    }
                } else if (isdigit(ch)) {
                    if (ctr < 2) {
                        if (ctr == 0 && (ch == '0' || ch == '1')) {
                            MM += ch;
                            wcout << ch;
                            ctr++;
                        } else if (ctr == 1) {
                            if ((MM[0] == '0' && (ch >= '1' && ch <= '9')) || (MM[0] == '1' && (ch >= '0' && ch <= '2'))) {
                                MM += ch;
                                wcout << ch;
                                ctr++;
                            }
                        }
                    }
                } else if (ctr == 2 && ch == 13) {
                    break;
                }
            }
            return MM;
        }

        // Validates the Birth Day Input
        string validDay(const string &MM) {
            string DD = "";
            int ctr = 0;
            printto(48, 9, L"  ");
            gotoxy(48, 9); // Position for DD input

            while (true) {
                wchar_t ch = _getwch();  // Capture input

                if (ch == '\b') {  // Handle backspace
                    if (ctr > 0) {
                        DD.pop_back();
                        wcout << "\b \b";  // Move back, erase character
                        ctr--;
                    }
                } else if (isdigit(ch)) {
                    int month = stoi(MM);
                    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
                        if (ctr == 0 && (ch >= '0' && ch <= '3')) {
                            DD += ch;
                            wcout << ch;
                            ctr++;
                        } else if (ctr == 1) {
                            if ((DD[0] == '0' && (ch >= '1' && ch <= '9')) || (DD[0] == '1' && (ch >= '0' && ch <= '9')) || (DD[0] == '2' && (ch >= '0' && ch <= '9')) || (DD[0] == '3' && (ch >= '0' && ch <= '1'))) {
                                DD += ch;
                                wcout << ch;
                                ctr++;
                            }
                        }
                    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
                        if (ctr == 0 && (ch >= '0' && ch <= '3')) {
                            DD += ch;
                            wcout << ch;
                            ctr++;
                        } else if (ctr == 1) {
                            if ((DD[0] == '0' && (ch >= '1' && ch <= '9')) || (DD[0] == '1' && (ch >= '0' && ch <= '9')) || (DD[0] == '2' && (ch >= '0' && ch <= '9')) || (DD[0] == '3' && ch == '0')) {
                                DD += ch;
                                wcout << ch;
                                ctr++;
                            }
                        }
                    } else if (month == 2) {
                        if (ctr == 0 && (ch >= '0' && ch <= '2')) {
                            DD += ch;
                            wcout << ch;
                            ctr++;
                        } else if (ctr == 1) {
                            if ((DD[0] == '0' && (ch >= '1' && ch <= '9')) || (DD[0] == '1' && (ch >= '0' && ch <= '9')) || (DD[0] == '2' && (ch >= '0' && ch <= '9'))) {
                                DD += ch;
                                wcout << ch;
                                ctr++;
                            }
                        }
                    }
                } else if (ctr == 2 && ch == 13) {
                    break;
                }
            }
            return DD;
        }

        // Checks if the Year Input is a Leap Year
        bool isLeapYear(int year) {
            return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        }

        // Validates the Birth Year Input
        string validYear() {
            string YYYY = "";
            int ctr = 0;
            printto(57, 9, L"    ");
            gotoxy(57, 9); // Position for YYYY input

            while (true) {
                wchar_t ch = _getwch();  // Capture input

                if (ch == '\b') {  // Handle backspace
                    if (ctr > 0) {
                        YYYY.pop_back();
                        wcout << "\b \b";  // Move back, erase character
                        ctr--;
                    }
                } else if (isdigit(ch)) {
                    if (ctr == 0) {
                        if (ch == '1' || ch == '2') {
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        }
                    } else if (ctr == 1) {
                        if (YYYY[0] == '1' && ch == '9') {
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        } else if (YYYY[0] == '2' && ch == '0') {
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        }
                    } else if (ctr == 2) {  // Third digit based on previous digits
                        if (YYYY[0] == '1') {
                            // For 1900s, any third digit is allowed
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        } else if (YYYY[0] == '2' && YYYY[1] == '0' && (ch == '0' || ch == '1' || ch == '2')) {
                            // For 2000s, the third digit must be 0, 1, or 2 (202x)
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        }
                    } else if (ctr == 3) {  // Fourth digit based on the first three digits
                        if (YYYY[0] == '2' && YYYY[1] == '0' && YYYY[2] == '2' && (ch >= '0' && ch <= '4')) {
                            // If year starts with 202, fourth digit must be 0 to 4
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        } else if (YYYY[0] != '2' || YYYY[1] != '0' || YYYY[2] != '2') {
                            // If not starting with 202, allow any digit
                            YYYY += ch;
                            wcout << ch;
                            ctr++;
                        }
                    }

                } else if (ctr == 4 && ch == 13) {
                    break;
                }
            }
            return YYYY;
        }

        // Checks if there are changes needed in the Birthdate Input
        void enterBirthday(userInfo &newUser) {
            string MM, DD, YYYY;
            bool inputYear = true; // Flag to track if the year has been validated

            while (true) {
                MM = validMonth();

                while (true) {
                    DD = validDay(MM);

                    if (inputYear) {
                        while (true) {
                            YYYY = validYear();

                            int year = stoi(YYYY);
                            if (year > 2006) {
                                printto(18, 19, L"Applicant must be 18 years old and above.    ");
                                printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                                gotoxy(45, 20); pressEnter();
                                statusMenu();

                                gotoxy(57, 9);
                                wcout << L"    ";
                                gotoxy(57, 9);
                                continue;
                            }
                            inputYear = false;
                            break;
                        }
                    }

                    int day = stoi(DD);
                    int year = stoi(YYYY);
                    if (MM == "02" && day == 29 && !isLeapYear(year)) {
                        printto(18, 19, L"February 29 is only valid in leap years.     ");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(45, 20); pressEnter();
                        statusMenu();

                        gotoxy(48, 9);
                        wcout << L"  ";
                        gotoxy(48, 9);
                        continue;
                    }
                    break;
                }
                newUser .birthMonth = MM;
                newUser .birthDay = DD;
                newUser .birthYear = YYYY;

                break; // Exit the outer loop after successful entry
            }
            return;
        }

        // Validates the Contact Number Input
        void enterContactNumber(userInfo& newUser){
            printto(43, 10, L"          ");
            gotoxy(43, 10);
            string number;
            int ctr = 0;

            while (true){
                wchar_t ch = _getch();

                if (ch == '\b'){ // backspace
                    if (ctr > 0){
                        ctr--;
                        number.pop_back(); // remove the last input
                        wcout << "\b \b"; // Move back, print a space to overwrite, and move back again
                    }
                } else if (isdigit(ch)){ // is input a digit
                    if (ctr == 0 && ch != '9'){ // first input must be '9'
                        continue; // Skip this iteration
                    }
                    if (ctr < 10){ // limited to 10
                        number += ch; // add recent input
                        wcout << ch;
                        ctr++;
                    }
                } else if (ctr == 10 && ch == 13){
                    // if 10 digits is reached and press enter, then break from while loop
                    break;
                }
            }
            newUser.contactNum = number;
            if (newUser.contactNum.length() == 10){
                return;
            } else {
                printto(20, 19, L"Invalid Input. Must be 10 digits only.     ");
                printto(20, 20, L"[ Enter ] to Try Again ...                 ");
                gotoxy(47, 20); pressEnter();
                enterContactNumber(newUser);
            }
        }

        // Check if Pin and Confirm Pin match
        void enterPinCode(userInfo& newUser) {
            printto(39, 11, L"    ");
            printto(39, 12, L"    ");
            gotoxy(39, 11);
            string pin = validPin();

            if (pin.length() == 4){
                while (true) {
                    gotoxy(39, 12);
                    string confirmPin = validPin();

                    if (pin == confirmPin) {
                        newUser.balance = 5000;
                        newUser.pinCode = encryptPin(pin);
                        break;
                    } else {
                        printto(18, 19, L"PINs do not match. Please confirm again.     ");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(45, 20); pressEnter();
                        printto(39, 12, L"    ");
                        continue;
                    }
                }
            } else {
                printto(18, 19, L"Invalid Input. PIN must be 4 digits.         ");
                printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                gotoxy(45, 20); pressEnter();
                enterPinCode(newUser);
            }
        }

        // Registration Feature
        void registerUser(userInfo &newUser){
            newUser.accNum = genATMNum();
            registerMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = wstring(newUser .accNum.begin(), newUser .accNum.end());
            printto(39, 6, accNum);
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            gotoxy(39, 7); // Set the initial cursor position for input
            wstring firstName = validName();
            newUser.firstName = wstring_to_string(firstName);

            gotoxy(39, 8);
            wstring lastName = validName();
            newUser.lastName = wstring_to_string(lastName);

            if (!userExist(newUser)){
                wstring FName = string_to_wstring(newUser.firstName); printto(39, 7, FName);
                wstring LName = string_to_wstring(newUser.lastName);printto(39, 8, LName);

                enterBirthday(newUser);
                wstring BirDay = string_to_wstring(newUser.birthMonth); printto(39, 9, BirDay);
                wstring BirMon = string_to_wstring(newUser.birthDay); printto(48, 9, BirMon); ;
                wstring BirYr  = string_to_wstring(newUser.birthYear); printto(57, 9, BirYr);

                enterContactNumber(newUser);
                wstring ConNum = string_to_wstring(newUser.contactNum); printto(43, 10, ConNum);

                enterPinCode(newUser);
                printto(39, 11, L"****"); printto(39, 12, L"****");

                while (true){
                    printto(18, 19, L"Check Infos. Confirm to Proceed [Y/N] :     ");
                    if (confirmToProceed()){
                        Node* newNode = new Node(newUser);
                        newNode->next = head;
                        head = newNode;
                        printto(18, 19, L"Registered Successfully!                     ");
                        printto(18, 20, L"Proceed to Log In ...                        ");
                        gotoxy(40, 20); pressEnter();
                        saveUserInUSB(newUser);
                        saveFile();
                        system("cls");
                        loginUser (newUser );
                        break;
                    } else {
                        int opt = stoi(changeInput());
                        switch(opt){
                            case 1:
                                printto(39, 7, L"                          ");
                                gotoxy(39, 7);
                                firstName = validName();
                                newUser.firstName = wstring_to_string(firstName);
                                FName = string_to_wstring(newUser.firstName); printto(39, 7, FName);
                                break;
                            case 2:
                                printto(39, 8, L"                          ");
                                gotoxy(39, 8);
                                lastName = validName();
                                newUser.lastName = wstring_to_string(lastName);
                                LName = string_to_wstring(newUser.lastName); printto(39, 8, LName);
                                break;
                            case 3:
                                printto(39, 9, L"  "); printto(48, 9, L"  "); printto(57, 9, L"    ");
                                enterBirthday(newUser);
                                BirDay = string_to_wstring(newUser.birthMonth); printto(39, 9, BirDay);
                                BirMon = string_to_wstring(newUser.birthDay); printto(48, 9, BirMon);
                                BirYr  = string_to_wstring(newUser.birthYear); printto(57, 9, BirYr);
                                break;
                            case 4:
                                enterContactNumber(newUser);
                                ConNum = string_to_wstring(newUser.contactNum); printto(43, 10, ConNum);
                                break;
                            case 5:
                                gotoxy(39, 11);
                                enterPinCode(newUser);
                                printto(39, 11, L"****"); printto(39, 12, L"****");
                                break;
                            default:
                                printto(19, 19, L"Invalid Input. Please enter between [1-5]    ");
                                printto(19, 20, L"[ Enter ] to Try Again ...                   ");
                                gotoxy(45, 20); pressEnter();
                                break;
                        }

                    }
                }
            } else {
                printto(18, 19, L"Applicant name already Registered.           ");
                printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                gotoxy(45, 20); pressEnter();
                registerUser(newUser);
            }
        }

        // Checks if the Pin Input match
        bool login(const string& accNum, const string& pinCode, Node*& loggedInUser){
            Node* user = findUser(accNum);
            if (user != NULL && user->info.pinCode == pinCode){
                loggedInUser = user;
                return true;
            }
            return false;
        }

        // Account Log In Feature
        void loginUser(userInfo& user) {
            int tries = 4;
            string enteredPin = "";
            loginMainMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = string_to_wstring(user.accNum); printto(39, 6, accNum);
            while (tries > 0){
                Node* loggedInUser = NULL;
                gotoxy(39, 8);
                string pin = validPin();

                enteredPin = encryptPin(pin);
                if (login(user.accNum, enteredPin, loggedInUser)){
                    tries = 4;
                    while (true){
                        gotoxy(39, 9);
                        string confirmPin = validPin();

                        if (pin == confirmPin) {
                            printto(18, 19, L"Logged In Successfully.                      ");
                            printto(18, 20, L"Proceed to Transaction Menu ...              ");
                            gotoxy(50, 20); pressEnter();
                            userMenu(loggedInUser);
                        } else {
                            tries--;
                            if (limitPinTries(tries)){
                                printto(39, 9, L"    ");
                                continue;
                            } else {
                                exit(0);
                            }
                        }
                    }
                } else {
                    tries--;
                    if (limitPinTries(tries)){
                        printto(39, 8, L"    ");
                        continue;
                    } else{
                        exit(0);
                    }
                }
            }
        }

        // Checks which transaction does the user want to do
        void userMenu(Node* loggedInUser){
            transactionMainMenu(); statusMenu(); atmStatusMenuInserted(); receiptMenu();
            wstring accNum = wstring(loggedInUser->info.accNum.begin(), loggedInUser->info.accNum.end());
            printto(39, 6, accNum);
            string accountChoice = "";
            int ctr = 0;

            printto(18, 19, L"Enter [#] of Transaction :                   ");
            gotoxy(45, 19);

            while (true) {
                wchar_t ch = _getch();

                if (ch == '\b') {
                    if (ctr > 0) {
                        accountChoice.pop_back();
                        wcout << "\b \b";
                        ctr--;
                        printto(62, 7, L"    "); printto(62, 8, L"    "); printto(62, 9, L"    "); printto(62, 10, L"    "); printto(62, 11, L"    "); printto(62, 12, L"    ");
                        gotoxy(45, 19);
                    }
                }
                else if (iswdigit(ch) && ctr < 1) {  // Allow only one digit (1-6)
                    if (ch >= '1' && ch <= '6') {
                        accountChoice += ch;  // Append the valid digit to the string
                        wcout << ch;          // Display the choice
                        ctr++;

                        int opt = stoi(accountChoice);  // Convert string to int for switch
                        printto(62, 7, L"    "); printto(62, 8, L"    "); printto(62, 9, L"    "); printto(62, 10, L"    "); printto(62, 11, L"    "); printto(62, 12, L"    ");

                        switch (opt) {
                            case 1:
                                printto(62, 7, L"<==="); break;
                            case 2:
                                printto(62, 8, L"<==="); break;
                            case 3:
                                printto(62, 9, L"<==="); break;
                            case 4:
                                printto(62, 10, L"<==="); break;
                            case 5:
                                printto(62, 11, L"<==="); break;
                            case 6:
                                printto(62, 12, L"<==="); break;
                            default:
                                printto(20, 20, L"Invalid Input. Please enter between [1-6]  "); break;
                        }
                        gotoxy(46, 19);
                    }
                }
                else if (ctr == 1 && ch == 13) {
                    break;
                }
            }
            int opt = stoi(accountChoice);

            do{
                switch (opt){
                    case 1:
                        checkBalance(loggedInUser);
                        break;
                    case 2:
                        withdraw(loggedInUser);
                        break;
                    case 3:
                        deposit(loggedInUser);
                        break;
                    case 4:
                        fundTransfer(loggedInUser);
                        break;
                    case 5:
                        changePinCode(loggedInUser);
                        break;
                    case 6:
                        printto(18, 19, L"Processing Logging Out                       ");
                        printto(18, 20, L"Thank you for choosing us ...                ");
                        gotoxy(48, 20); pressEnter();
                        removeATMCard();
                    default:
                        printto(18, 19, L"Invalid Input. PIN must be 4 digits.         ");
                        printto(18, 20, L"[ Enter ] to Try Again ...                   ");
                        gotoxy(45, 20); pressEnter();
                        userMenu(loggedInUser);
                }
            } while (opt != 5);
        }
};

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    ATM atm;
    atm.insertATMCard();
    return 0;
}
