#pragma once


#include <iostream>
#include <iomanip>
#include "HeadScreen.h"
#include"User.h"

using namespace std;

class ListUsersScreen : protected HeadScreen 
{ 

private:

    static void R_PrintuserRecordLine(User& user)
    {
        cout << P_Tabs(1) << "| " << setw(10) << left << user.UserName;
        cout << "| " << setw(20) << left << user.FullName();
        cout << "| " << setw(12) << left << user.PhoneNumber;
        cout << "| " << setw(28) << left << user.Email;
        cout << "| " << setw(8) << left << user.Password;
        cout << " | " << setw(11) << right << fixed << setprecision(2) << user.Permissions << " |\n";
    }

    static void R_PrintTitlelRecored() 
    {
        cout << "\n\n"; 
        cout << P_Tabs(1) << "| " << left << setw(10) << "User Name";
        cout << "| " << left << setw(20) << "Full Name";
        cout << "| " << left << setw(12) << "Phone Number";
        cout << "| " << left << setw(28) << "Email";
        cout << "| " << left << setw(8) << "Passwored";
        cout << "| " << right << setw(5) << "Permissions |" << endl;
    }

    static void R_UserList(vector<User>  users) 
    {
        cout << P_Tabs(1) << string(112, '-') << "\n";
         
        if (users.empty())      
        {
            cout << "\n No users Available In the System!\n\n";
        }
        else
        {
            for (User& user : users) 
            {
                R_PrintuserRecordLine(user); 
            }
        }
        cout << P_Tabs(1) << string(112, '-') << "\n";
    }

    static void R_PrintUserList()
    {

        vector<User> users = User::GetUsersList(); 
        string sub = "\t\t   (" + to_string(users.size()) + ") user(s)\n"; 

        P_ScreenHeder(R_Title(), sub); 

        R_PrintTitlelRecored(); 

        R_UserList(users);


    }

    static string R_Title()
    {
        return "user List Screen";
    }

public:

    static void ShowuserList()
    {
 
        R_PrintUserList();
       
    }

};

