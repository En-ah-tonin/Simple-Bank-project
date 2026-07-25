#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "UsersLib.h"

using namespace std;
void ShowMainMenue();

namespace ClientLib
{
    const string ClientsFileName = "BankClient.txt";

    void ShowTransactionsScreen();

    struct sClient
    {
        string AccountNumber;
        string PinCode;
        string Name;
        string Phone;
        double AccountBalance;
        bool MarkForDelete = false;
    };
    bool IsNumber(string s)
    {
        if (s == "")
            return false;

        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] < '0' || s[i] > '9')
                return false;
        }
        return true;
    }
    bool IsValidPhone(string Phone)
    {
        return(Phone.length() != 9) ? false :
            ((Phone.substr(0, 2) != "71" && Phone.substr(0, 2) != "73") &&
                (Phone.substr(0, 2) != "77" && Phone.substr(0, 2) != "78")) ? false :
            IsNumber(Phone);
    }

    vector<string> SplitString(string S1, string Delim)
    {
        vector<string> vString;
        size_t pos = 0;
        string sWord; // define a string variable  

        // use find() function to get the position of the delimiters  
        while ((pos = S1.find(Delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // store the word   
            if (sWord != "")
            {
                vString.push_back(sWord);
            }

            S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
        }

        if (S1 != "")
        {
            vString.push_back(S1); // it adds last word of the string.
        }

        return vString;

    }
    sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
    {
        sClient Client;
        vector<string> vClientData;
        vClientData = SplitString(Line, Seperator);

        Client.AccountNumber = vClientData[0];
        Client.PinCode = vClientData[1];
        Client.Name = vClientData[2];
        Client.Phone = vClientData[3];
        Client.AccountBalance = stod(vClientData[4]);//cast string to double
        return Client;
    }
    string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.AccountNumber + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += Client.Name + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += to_string(Client.AccountBalance);
        return stClientRecord;
    }
    bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
    {

        vector <sClient> vClients;
        fstream MyFile;
        MyFile.open(FileName, ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            sClient Client;

            while (getline(MyFile, Line))
            {
                Client = ConvertLinetoRecord(Line);
                if (Client.AccountNumber == AccountNumber)
                {
                    MyFile.close();
                    return true;
                }
                vClients.push_back(Client);
            }

            MyFile.close();

        }
        return false;
    }
    sClient ReadNewClient()
    {
        sClient Client;
        cout << "Enter Account Number? ";

        // Usage of std::ws will extract allthe whitespace character
        getline(cin >> ws, Client.AccountNumber);

        while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
        {
            cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
            getline(cin >> ws, Client.AccountNumber);
        }

        cout << "Enter PinCode? ";
        getline(cin, Client.PinCode);

        cout << "Enter Name? ";
        getline(cin, Client.Name);
        do
        {
            cout << "Enter Phone? ";
            getline(cin, Client.Phone);
        } while (!IsValidPhone(Client.Phone));
       

        string temp;
        do
        {
            cout << "\nEnter BankBalance: ";
            cin >> temp;
        } while (!IsNumber(temp));
        Client.AccountBalance = stoi(temp);
        return Client;
    }
    vector <sClient> LoadCleintsDataFromFile(string FileName)
    {
        vector <sClient> vClients;
        fstream MyFile;
        MyFile.open(FileName, ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            sClient Client;

            while (getline(MyFile, Line))
            {
                Client = ConvertLinetoRecord(Line);
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return vClients;
    }
    void PrintClientRecordLine(sClient Client)
    {
        cout << "| " << setw(15) << left << Client.AccountNumber;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(40) << left << Client.Name;
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(12) << left << Client.AccountBalance;
    }
    void PrintTotalTransaction(sClient Client)
    {
        cout << "| " << setw(20) << left << Client.AccountNumber;
        cout << "| " << setw(40) << left << Client.Name;
        cout << "| " << setw(12) << left << Client.AccountBalance;
    }
    void ShowAllClientsScreen()
    {

        if (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enShowClient))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

        cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
        cout << "\n=========================================================";
        cout << "=======================================\n" << endl;

        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n=========================================================";
        cout << "=======================================\n" << endl;

        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else {
            for (sClient Client : vClients)
            {

                PrintClientRecordLine(Client);
                cout << "\n_______________________________________________________";
                cout << "_________________________________________" << endl;

            }
        }
    }
    void ShowTotalTransaction()
    {
        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        double Total = 0;
        cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << "| " << left << setw(20) << "Accout Number";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (sClient Client : vClients)
            {
                Total += Client.AccountBalance;
                PrintTotalTransaction(Client);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;
        cout << "\t\t\t\t\tTotal Balances = " << Total << endl;
    }
    void PrintClientCard(sClient Client)
    {
        cout << "\nThe following are the client details:\n";
        cout << "-----------------------------------";
        cout << "\nAccout Number: " << Client.AccountNumber;
        cout << "\nPin Code     : " << Client.PinCode;
        cout << "\nName         : " << Client.Name;
        cout << "\nPhone        : " << Client.Phone;
        cout << "\nAccount Balance: " << Client.AccountBalance;
        cout << "\n-----------------------------------\n";
    }
    bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
    {
        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                Client = C;
                return true;
            }

        }
        return false;
    }
    sClient ChangeClientRecord(string AccountNumber)
    {
        sClient Client;

        Client.AccountNumber = AccountNumber;

        cout << "\n\nEnter PinCode? ";
        getline(cin >> ws, Client.PinCode);

        cout << "Enter Name? ";
        getline(cin, Client.Name);

        do
        {
            cout << "Enter Phone? ";
            getline(cin, Client.Phone);
        } while (!IsValidPhone(Client.Phone));

        cout << "Enter AccountBalance? ";
        cin >> Client.AccountBalance;
        return Client;
    }
    bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
    {

        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.MarkForDelete = true;
                return true;
            }
        }

        return false;
    }
    vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
    {
        fstream MyFile;
        MyFile.open(FileName, ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (sClient C : vClients)
            {
                if (C.MarkForDelete == false)
                {
                    //we only write records that are not marked for delete.  
                    DataLine = ConvertRecordToLine(C);
                    MyFile << DataLine << endl;
                }

            }

            MyFile.close();
        }

        return vClients;
    }
    void AddDataLineToFile(string FileName, string  stDataLine)
    {
        fstream MyFile;
        MyFile.open(FileName, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }
    }
    void AddNewClient()
    {
        sClient Client;
        Client = ReadNewClient();
        AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
    }
    void AddNewClients()
    {
        char AddMore = 'Y';
        do
        {
            //system("cls");
            cout << "Adding New Client:\n\n";

            AddNewClient();
            cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
            cin >> AddMore;

        } while (toupper(AddMore) == 'Y');

    }
    bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
    {
        sClient Client;
        char Answer = 'n';

        if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        {

            PrintClientCard(Client);

            cout << "\n\nAre you sure you want delete this client? y/n ? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
                SaveCleintsDataToFile(ClientsFileName, vClients);

                //Refresh Clients 
                vClients = LoadCleintsDataFromFile(ClientsFileName);

                cout << "\n\nClient Deleted Successfully.";
                return true;
            }

        }
        else
        {
            cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
            return false;
        }
    }
    sClient UpdateClientInfo(string choice,sClient C)
    {
      
        if (choice[0] == '1')
        {
            cout << "\nEnter New AccountNumber: ";
            cin >> C.AccountNumber;
            while (ClientExistsByAccountNumber(C.AccountNumber, ClientsFileName))
            {
                cout << "\nClient with [" << C.AccountNumber << "] already exists, Enter another Account Number? ";
                getline(cin >> ws, C.AccountNumber);
            }
            return C;
        }
         if (choice[0] == '2')
        {
            cout << "\nEnter New PinCode: ";
            cin >> C.PinCode;
            return C;
        }
         if (choice[0] == '3')
        {
            cout << "\nEnter New Name: ";
            getline(cin >> ws, C.Name);
            return C;
        }
         if (choice[0] == '4')
        {
             do
             {
                 cout << "Enter Phone? ";
                 getline(cin, C.Phone);
             } while (!IsValidPhone(C.Phone));

            return C;
        }
         if (choice[0] == '5')
         {
             string temp;
             do
             {
                 cout << "\nEnter New BankBalance: ";
                 cin >> temp;
             } while (!IsNumber(temp));
             C.AccountBalance = stoi(temp);
            
            return C;
         }
    }
    bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
    {

        sClient Client;
        char Answer = 'n';

        if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        {

            PrintClientCard(Client);
            cout << "\n\nAre you sure you want update this client? y/n ? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                for (sClient& C : vClients)
                {
                    if (C.AccountNumber == AccountNumber)
                    {
                        char v;
                        cout << "\n Update All Client Info Expet Accountnumber?..y/n?  ";
                        cin >> v;
                        if (v == 'Y' || v == 'y')
                        {
                            C = ChangeClientRecord(AccountNumber);
                            break;
                        }
                        else
                        {
                            string x;
                            do
                            {
                                cout << "1.AcountNumber\n2.PinCode\n3.Name\n4.Phone\n5AccountBalance";
                                cout << "\nChoice what do you want to Update,,1,2,3,4,5, ?. ";
                                cin >> x;
                            } while (x.length() > 1 || x[0] < '1' || x[0]>'5');
                            C = UpdateClientInfo(x, C);
                            break;

                        }
                    }
                }

                SaveCleintsDataToFile(ClientsFileName, vClients);

                cout << "\n\nClient Updated Successfully.";
                return true;
            }

        }
        else
        {
            cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
            return false;
        }
    }
    string ReadClientAccountNumber()
    {
        string AccountNumber = "";

        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        return AccountNumber;

    }
    void ShowDeleteClientScreen()
    {
        if  (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enDeleteClient))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        cout << "\n-----------------------------------\n";
        cout << "\tDelete Client Screen";
        cout << "\n-----------------------------------\n";

        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        string AccountNumber = ReadClientAccountNumber();
        DeleteClientByAccountNumber(AccountNumber, vClients);
    }
    void ShowUpdateClientScreen()
    {
        if (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enUpdateClient))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        cout << "\n-----------------------------------\n";
        cout << "\tUpdate Client Info Screen";
        cout << "\n-----------------------------------\n";

        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        string AccountNumber = ReadClientAccountNumber();
        UpdateClientByAccountNumber(AccountNumber, vClients);

    }
    void ShowAddNewClientsScreen()
    {
        if (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enAddNewClint))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        cout << "\n-----------------------------------\n";
        cout << "\tAdd New Clients Screen";
        cout << "\n-----------------------------------\n";

        AddNewClients();
    }
    void ShowFindClientScreen()
    {
        if (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enFidClient))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        cout << "\n-----------------------------------\n";
        cout << "\tFind Client Screen";
        cout << "\n-----------------------------------\n";

        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        sClient Client;
        string AccountNumber = ReadClientAccountNumber();
        if (FindClientByAccountNumber(AccountNumber, vClients, Client))
            PrintClientCard(Client);
        else
            cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
    }
    void ShowEndScreen()
    {
        cout << "\n-----------------------------------\n";
        cout << "\tProgram Ends :-)";
        cout << "\n-----------------------------------\n";
    }
    bool DepositeBalanceToClientByAccountNumber(string AccountNumber, double amount, vector <sClient>& vClients)
    {
        char Answer = 'a';

        cout << "\n\nAre you sure do you want perform this transaction? y/n ? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C.AccountBalance += amount;
                    SaveCleintsDataToFile(ClientsFileName, vClients);
                    cout << "\n\nDone Succssfuly. New Blance is: " << C.AccountBalance;

                    return true;
                }
            }

        }
        else
        {
            cout << "\nthis opration is Canceled!! ";
            return false;
        }
    }
    void ShowDepositScreen()
    {
        cout << "\n-----------------------------------\n";
        cout << "\t Depost Screen";
        cout << "\n-----------------------------------\n";
        sClient Client;
        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        string AccountNumber = ReadClientAccountNumber();

        while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
        {
            cout << "\nAccountNumber with [" << AccountNumber << "]  Not exits! ";
            AccountNumber = ReadClientAccountNumber();
        }
        PrintClientCard(Client);

        double Amount = 0;
        cout << "\nPlease enter deposit amount? ";
        cin >> Amount;
        DepositeBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);
    }
    void ShowWithDrowScreen()
    {

        cout << "\n-----------------------------------\n";
        cout << "\t With Drow Screen";
        cout << "\n-----------------------------------\n";
        sClient Client;
        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        string AccountNumber = ReadClientAccountNumber();

        while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
        {
            cout << "\nAccountNumber with [" << AccountNumber << "]  Not exits! ";
            AccountNumber = ReadClientAccountNumber();
        }

        PrintClientCard(Client);
        double Amount = 0;
        cout << "\nPlease enter deposit amoun? ";
        cin >> Amount;
        while (Amount > Client.AccountBalance)
        {
            cout << "\nAmount Exce the Balance,you can withdrow up to : " << Client.AccountBalance << endl;
            cout << "Please enter anthor amount? ";
            cin >> Amount;
        }
        DepositeBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);

    }
   
    void GoBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause>0");
        ShowTransactionsScreen();

    }
    enum enTransactionsOptions
    {
        enDeposit = 1, enWithDraw = 2
        , enTotaleBlances = 3, enMainMenue = 4

    };
   
    short ReadTransactionsOption()
    {
        cout << "Choose what do you want to do? [1 to 4]? ";
        short Choice = 0;
        cin >> Choice;

        return Choice;
    }
   
    void PerfromTranstionMenueOption(enTransactionsOptions TransactionMenueOption)
    {
        switch (TransactionMenueOption)
        {
        case enTransactionsOptions::enDeposit:
        {
            system("cls");
            ShowDepositScreen();
            GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsOptions::enWithDraw:
            system("cls");
            ShowWithDrowScreen();
            GoBackToTransactionsMenue();
            break;

        case enTransactionsOptions::enTotaleBlances:
            system("cls");
            ShowTotalTransaction();
            GoBackToTransactionsMenue();
            break;

        case enTransactionsOptions::enMainMenue:
            system("cls");
            ShowMainMenue();
            break;

        }
    }
    void ShowTransactionsScreen()
    {
        if (!UsersLib::CheckAccessPermission(UsersLib::enPermission::enTransaction))
        {
            UsersLib::ShowAccessDeniedMessage();
            return;
        }
        system("cls");
        cout << "===========================================\n";
        cout << "\t\tMain Menue Screen\n";
        cout << "===========================================\n";
        cout << "\t[1] Deposite.\n";
        cout << "\t[2] WithDrow.\n";
        cout << "\t[3] Totale Balances.\n";
        cout << "\t[4] Main Menue.\n";
        cout << "===========================================\n";
        PerfromTranstionMenueOption((enTransactionsOptions)ReadTransactionsOption());
    }
}
