#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;
const string UsersFileName = "Users.txt";
void ShowMainMenue();

namespace UsersLib
{
    vector<string> SplitString(string S1, string Delim)
    {
        vector<string> vString;
        size_t pos = 0;
        string sWord;

        while ((pos = S1.find(Delim)) != string::npos)
        {
            sWord = S1.substr(0, pos);
            if (!sWord.empty())
                vString.push_back(sWord);

            S1.erase(0, pos + Delim.length());
        }

        if (!S1.empty())
            vString.push_back(S1);

        return vString;
    }
    void  ShowUsersMenu();
    enum enPermission {
        enAll = -1, enShowClient = 1, enAddNewClint = 2, enDeleteClient = 4,
        enUpdateClient = 8, enFidClient = 16, enTransaction = 32, enMangeUsers = 64
    };
    struct stUser
    {
        string UserName;
        string Password;
        int Permissions ;
        bool MarkForDelete = false;
    };
    stUser CurrentUser;
    stUser ConvertUsersLineToRecord(string Line, string Seperator = "#//#")
    {
        stUser User;
        vector<string> vData;
        vData= SplitString(Line, Seperator);

        if (vData.size() < 3)
            return User;

        User.UserName = vData[0];
        User.Password = vData[1];
        User.Permissions = stoi(vData[2]);
        return User;
    }
    string ConvertUserRecordToLine(stUser User, string Seperator = "#//#")
    {
        string Line = "";

        Line += User.UserName + Seperator;
        Line += User.Password + Seperator;
        Line += to_string(User.Permissions) + Seperator;

        return Line;
    }
    string ReadUserName()
    {
        string UserName;
        cout << "Enter username: ";
        cin >> UserName;
        cin.ignore();
        return UserName;
    }
    int ReadPermissionsToSet()
    {
        int permistion = 0;

        char Answer;
        cout << "\nDo you want to gove this users full acsses? y/n..?  ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }
        else
        {
            cout << "\nDo you want to give acsses to: \n";
            cout << "\nShow Client List? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enShowClient;
            cout << "\nAdd New Client? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enAddNewClint;

            cout << "\nDelete Client ? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enDeleteClient;

            cout << "\nUpdate Client ? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enUpdateClient;

            cout << "\nFind Client ? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enFidClient;

            cout << "\n Transactions? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enTransaction;

            cout << "\nManage USers? y/n?  ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
                permistion += enPermission::enMangeUsers;

        }
        return permistion;

    }
    bool UserExistsByUserName(string UserName, string FileName)
    {
        fstream MyFile;
        MyFile.open(FileName, ios::in);

        if (MyFile.is_open())
        {
            string Line;
            vector<string> vData;

            while (getline(MyFile, Line))
            {
                vData = SplitString(Line, "#//#");
                if (vData.size() > 0 && vData[0] == UserName)
                {
                    MyFile.close();
                    return true;
                }
            }
            MyFile.close();
        }
        return false;
    }
    stUser ReadNewUser()
    {
        stUser User;
       
        cout << "Enter user name: ";
        cin.ignore();
        getline(cin, User.UserName);

        while (UserExistsByUserName(User.UserName, UsersFileName))
        {
            cout << "This username already exists, enter another username.: \n";
            cout << "Enter user name: ";
            cin.ignore();
            getline(cin, User.UserName);
        }
        cout << "Enter password: ";
        cin.ignore();
        getline(cin, User.Password);

        User.Permissions = ReadPermissionsToSet();

        return User;
    }
    void AddUsersLineToFile(string UFileName, string  stUserLine)
    {
        fstream MyFile;
        MyFile.open(UFileName, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stUserLine << endl;

            MyFile.close();
        }
    }
    void AddNewUser()
    {
        stUser User = ReadNewUser();
        AddUsersLineToFile(UsersFileName, ConvertUserRecordToLine(User));

        cout << "\nUser Added Successfully.\n";
    }

    void AddNewUsers()
    {
        char AddMore = 'Y';
        do
        {
            cout << "\nAdding New Usuers:\n\n";
            AddNewUser();
            cout << "\nDo you want to add more users? Y/N: ";
            cin >> AddMore;
            cin.ignore();
        } while (toupper(AddMore) == 'Y');
    }
    vector<stUser> ReadUsersFromFile(string FileName)
    {
        vector<stUser> vUsers;
        fstream MyFile;
        MyFile.open(FileName, ios::in);

        if (MyFile.is_open())
        {
            string Line;
            stUser USer;

            while (getline(MyFile, Line))
            {
                USer = ConvertUsersLineToRecord(Line);
                if (USer.UserName != "") //   ignor empty line
                    vUsers.push_back(USer);
            }
            MyFile.close();
        }
        return vUsers;
    }
    void PrintUserRecordLine(stUser User)
    {
        cout << "| " << setw(25) << left << User.UserName;
        cout << "| " << setw(20) << left << User.Password;
        cout << "| " << setw(10) << left << User.Permissions;
    }


    void PrintUserCard(stUser User)
    {
        cout << "\n-----------------------------------\n";
        cout << "User Name : " << User.UserName << endl;
        cout << "Password  : " << User.Password << endl;
        cout << "Permission : " << User.Permissions << endl;
        cout << "\n-----------------------------------\n";
    }

    bool FindUserByUserName(string USerName, vector<stUser> vUsers, stUser& User)
    {
        for (stUser& T : vUsers)
        {
            if (T.UserName == USerName)
            {
                User = T;
                return true;
            }
        }
        return false;
    }
    bool MarkUserForDeleteByUserName(string UserName, vector<stUser>& vUser)
    {
        for (stUser& T : vUser)
        {
            if (T.UserName == UserName)
            {
                T.MarkForDelete = true;
                return true;
            }
        }
        return false;
    }

    void SaveUSersToFile(vector<stUser> vUsers)
    {
        fstream MyFile;
        MyFile.open(UsersFileName, ios::out);

        if (MyFile.is_open())
        {
            for (stUser& T : vUsers)
                if (!T.MarkForDelete)
                    MyFile << ConvertUserRecordToLine(T) << endl;
            MyFile.close();
        }
    }
    bool FindUserByUsernameAndPassword(string Username, string Password, stUser& User)
    {

        vector <stUser> vUsers = ReadUsersFromFile(UsersFileName);

        for (stUser U : vUsers)
        {

            if (U.UserName == Username && U.Password == Password)
            {
                User = U;
                return true;
            }

        }
        return false;

    }

    bool CheckAccessPermission(enPermission Permission)
    {
        if (CurrentUser.Permissions == enPermission::enAll)
            return true;

        if ((Permission & CurrentUser.Permissions) == Permission)
            return true;
        else
            return false;

    }

    bool DeleteUserByUserName(string UserName, vector<stUser>& vUsers)
    {
        if (UserName == "Admin")
        {
            cout << "\n\nYou cannot Delete This User.";
            return false;

        }
        stUser User;
        char Answer = 'n';

        if (FindUserByUserName(UserName, vUsers, User))
        {
            PrintUserCard(User);
            cout << "Are you sure you want delete this User? y/n: ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                MarkUserForDeleteByUserName(UserName, vUsers);
                SaveUSersToFile(vUsers);
                cout << "User Deleted Successfully.\n";
                return true;
            }
        }
        else
            cout << "User not found!\n";

        return false;
    }
    void ShowAccessDeniedMessage()
    {
        cout << "\n------------------------------------\n";
        cout << "Access Denied, \nYou dont Have Permission To Do this,\nPlease Conact Your Admin.";
        cout << "\n------------------------------------\n";
    }
   
    stUser ChangeUserRecord(string UserName, bool ChangeUserName = false)
    {
        stUser User;
        if (ChangeUserName)
        {

            cout << "Enter user name: ";
            cin.ignore();
            getline(cin, User.UserName);

            while (UserExistsByUserName(User.UserName, UsersFileName))
            {
                cout << "This username already exists, enter another username.: \n";
                cout << "Enter user name: ";
                cin.ignore();
                getline(cin, User.UserName);
            }
        }
        else
        {
            User.UserName = UserName;
        }
            

        cout << "Enter Password: ";
        getline(cin >> ws, User.Password);

        User.Permissions = ReadPermissionsToSet();

        return User;

    }
    void ShowAllUsersScreen()
    {
        vector<stUser> vUsers = ReadUsersFromFile(UsersFileName);

        cout << "\n\t\tUSER LIST (" << vUsers.size() << ") USER(s).\n";
        cout << "------------------------------------------------------------------------\n";

        cout << "| " << left << setw(25) << "User Name";
        cout << "| " << left << setw(20) << "PassWord";
        cout << "| " << left << setw(10) << "Permission";


        cout << "\n------------------------------------------------------------------------\n";

        if (vUsers.empty())
            cout << "\n\t\t\tNo Teachers Available.\n";
        else
            for (stUser& T : vUsers)
            {
                PrintUserRecordLine(T);
                cout << endl;
            }

        cout << "------------------------------------------------------------------------\n";
    }
    bool UpdateUserByUserName(string UserName, vector<stUser>& vUsers)
    {
        stUser User;
        char Answer = 'n';

        if (FindUserByUserName(UserName, vUsers, User))
        {
            PrintUserCard(User);

            cout << "\nAre you sure you want to update this user? y/n? ";
            cin >> Answer;
            bool chanusername;
            cout << "\nDo you want to update username?..y[1]/n[0]? ";
            cin >> chanusername;
            if (Answer == 'y' || Answer == 'Y')
            {
                for (stUser& T : vUsers)
                {
                    if (T.UserName == UserName)
                    {

                        T = ChangeUserRecord(UserName, chanusername);
                        break;
                    }
                }
                   

                SaveUSersToFile(vUsers);
                cout << "User Updated Successfully.\n";
                return true;
            }
        }
        else
            cout << "User with this [" << UserName << "] username not found!\n";

        return false;
    }

    void ShowFindUserScreen()
    {
        cout << "\n-----------------------------------\n";
        cout << "\tFind User Screen";
        cout << "\n-----------------------------------\n";

        vector<stUser> vUser = ReadUsersFromFile(UsersFileName);
        stUser User;
        string UserName = ReadUserName();

        if (FindUserByUserName(UserName, vUser, User))
            PrintUserCard(User);
        else
            cout << "User not found!\n";
    }

    void ShowAddNewUserScreen()
    {
        cout << "\n-----------------------------------\n";
        cout << "\tAdding New User  Screen";
        cout << "\n-----------------------------------\n";

        AddNewUsers();
    }

    void ShowDeleteUserScreen()
    {
        cout << "\n-----------------------------------\n";
        cout << "\tDelete User Screen";
        cout << "\n-----------------------------------\n";
        vector<stUser> vTeachers = ReadUsersFromFile(UsersFileName);
        string ID = ReadUserName();
        DeleteUserByUserName(ID, vTeachers);
    }

    void ShowUpdateUserScreen()
    {

        cout << "\n-----------------------------------\n";
        cout << "\tUpdate USer Screen";
        cout << "\n-----------------------------------\n";
        vector<stUser> vTeachers = ReadUsersFromFile(UsersFileName);
        string ID = ReadUserName();
        UpdateUserByUserName(ID, vTeachers);
    }

    enum enUsersMenuOptions
    {
        eListUsers = 1,
        eAddNewUser = 2,
        eDeleteUser = 3,
        eUpdateUser = 4,
        eFindUser = 5,
        eBackToMainMenu = 6
    };

    void GoBackToUsersMenue()
    {
        cout << "\n\nPress any key to go back to Users Menue...";
        system("pause>0");
        ShowUsersMenu();

    }

    short ReadUsersMenuOption()
    {
        short Choice;
        cout << "Choose what do you want to do? [1 to 6]: ";
        cin >> Choice;
        cin.ignore();
        return Choice;
    }

    void PerformUsersMenuOption(enUsersMenuOptions Option)
    {
        switch (Option)
        {
        case eListUsers:
            system("cls");
            ShowAllUsersScreen();
            GoBackToUsersMenue();
            break;

        case eAddNewUser:
            system("cls");
            ShowAddNewUserScreen();
            GoBackToUsersMenue();
            break;

        case eDeleteUser:
            system("cls");
            ShowDeleteUserScreen();
            GoBackToUsersMenue();
            break;

        case eUpdateUser:
            system("cls");
            ShowUpdateUserScreen();
            GoBackToUsersMenue();
            break;

        case eFindUser:
            system("cls");
            ShowFindUserScreen();
            GoBackToUsersMenue();
            break;

        case eBackToMainMenu:
            ShowMainMenue();
            return;
        }
    }
    void ShowUsersMenu()
    {
        if (!CheckAccessPermission(UsersLib::enPermission::enMangeUsers))
        {  
            ShowAccessDeniedMessage();
            return;
        }
        system("cls");
        cout << "===========================================\n";
        cout << "\t\tUsers Management Menu\n";
        cout << "===========================================\n";
        cout << "\t[1] Show Users List\n";
        cout << "\t[2] Add New User\n";
        cout << "\t[3] Delete User\n";
        cout << "\t[4] Update User\n";
        cout << "\t[5] Find User\n";
        cout << "\t[6] Back To Main Menu\n";
        cout << "===========================================\n";

        PerformUsersMenuOption((enUsersMenuOptions)ReadUsersMenuOption());


    }

}
