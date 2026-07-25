// ProjectOneInCource8.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "ClientLib.h"
#include "UsersLib.h"
using namespace std;
using namespace UsersLib;
using namespace ClientLib;
void Login();
void ShowMainMenue();
void StartProgram();
bool  LoadUserInfo(string Username, string Password)
{

    if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
        return true;
    else
        return false;

}
enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eTransactions = 6, enManageUsers = 7,enEixt=8
};
void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();

}
short ReadMainMenueOption()
{
    cout << "Choose what do you want to do? [1 to 8]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eFindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::eTransactions:
        system("cls");
        ShowTransactionsScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::enManageUsers:
        system("cls");
        ShowUsersMenu();
        break;
    case enMainMenueOptions::enEixt:
        system("cls");
       // ShowEndScreen();
        StartProgram();
        break;
    }
}
void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions Screen.\n";
    cout << "\t[7] Manage Users Screen.\n";
    cout << "\t[8] Exit.\n";
    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
void Login()
{
    bool LoginFaild = false;

    string Username, Password;
    do
    {
        system("cls");

        cout << "\n---------------------------------\n";
        cout << "\tLogin Screen";
        cout << "\n---------------------------------\n";

        if (LoginFaild)
        {
            cout << "Invlaid Username/Password!\n";
        }

        cout << "Enter Username? ";
        cin >> Username;

        cout << "Enter Password? ";
        cin >> Password;

        LoginFaild = !LoadUserInfo(Username, Password);

    } while (LoginFaild);

    ShowMainMenue();

}
void StartProgram()
{
    system("cls");
    cout << "\n====================PROGRAM====================\n";
    cout << "\tProgram Window      ";
    cout << "\n====================WELCOME====================\n";
    string Kay;
    do
    {
        cout << "Enter Number 1 to Login OR 2 to Logout? ";
        cin >> Kay;
    } while (Kay.length() > 2 || Kay[0] < '1' || Kay[0] >'2');
    if (Kay[0] == '1')
    {
        system("cls");
        Login();
    }
    else if (Kay[0] == '2')
    {
        system("cls");
        ShowEndScreen();
    }

}
int main()
{
   StartProgram();
    system("pause>0");
    return 0;
}