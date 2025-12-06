#pragma once


#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include"clsString.h"
#include"GloblFile.h"
#include"User.h"
#include"Histocode.h";
#include"HeadScreen.h"


using namespace std;
 

class LoginRegisteScreen : protected HeadScreen 
{
private:


    static void R_PrintRegisterRecordLine(User::LoginRegisrteList &record)
    {

        cout << P_Tabs(2) << "| " << left << setw(30) << record.DateTime; 
        cout << "| " << left << setw(15) << record.UserNmae; 
        cout << "| " << left << setw(15) << record.Password; 
        cout << "| " << right << setw(15)  << record.Permissions << " |\n"; 
    }

    static void R_PrintTitlelRecored()
    {
        cout << "\n";
        cout << P_Tabs(2) << "| " << left << setw(30) << "DateTime";
        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(13) << "Passwored";
        cout << "| " << left << setw(15) << "Permissions |" << endl;
    }

    static void R_RegisterList(vector<User::LoginRegisrteList>  &record)
    {
       
        if (record.empty()) 
        {
            cout << "\n No Record Available In the System!\n\n";
        }
        else
        {
            R_PrintTitlelRecored();  

            cout << P_Tabs(2) << string(85, '*') << "\n";  
            for (User::LoginRegisrteList& user : record)
            {
                R_PrintRegisterRecordLine(user); 
            }
            cout << P_Tabs(2) << string(85, '*') << "\n"; 
        }
       
    }

    static string R_Title()
    {
        return "Login Register List Screen";
    }

    static void R_LoginRegiste()
    {
        if (!P_CheckAccess(User::permissions::RegisrteList)) 
        {
            return;
        }

        vector<User::LoginRegisrteList>  LoginRegisterListrecord = User::GetLoginRegisteList();
        string sub = "\t\t   (" + to_string(LoginRegisterListrecord.size()) + ") Register(s)\n"; 

        P_ScreenHeder(R_Title(), sub);
        
        R_RegisterList(LoginRegisterListrecord); 

    }

public:

	
	static void ShowLoginRegisteScreen()
	{
        R_LoginRegiste();

	}
};

