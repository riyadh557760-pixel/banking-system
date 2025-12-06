#pragma once

#include<iostream>
#include <chrono>
#include <thread>
#include"User.h"
#include"HeadScreen.h"
#include"InputValidate.h"	

using namespace std;

class AddNewUserScreen : protected HeadScreen
{

private:
	struct PermissionOption 
	{
		string Name; 
		int Value; 
	};


	static void PrintUserInfo(User & User)
	{
		cout << "\n\n================================\n";
		cout << "       User Card Information   \n";
		cout << "================================\n";
		cout << "First Name  : " << User.FirstName << endl;
		cout << "Last Name   : " << User.LastName << endl;
		cout << "Full Name   : " << User.FullName() << endl;
		cout << "Email       : " << User.GetEmail() << endl;
		cout << "Phone       : " << User.GetPhoneNumber() << endl;
		cout << "User Name   : " << User.UserName << endl; 
		cout << "Password  : " << User.Password << endl; 
		cout << "Permissions : " << User.Permissions << endl;  
		cout << "================================\n";
	}

	static string R_ReadUserName(const string& Massge)
	{
		string UserName = "";
		cout << Massge << endl;
		UserName = InputValidate::ReadString();
		return UserName;
	}

	static bool R_CheckUserName(string& UserName)
{
    short attempts = 2;
    while (User::IsUserExist(UserName) && attempts > 0) 
    {
        cout << "\n User Name [" << UserName << "] already exists.";
        cout << "\nAttempts left: " << attempts << "\n";

        cout << "Enter another User Name Or ( Enter '0' to cancel): ";
        UserName = InputValidate::ReadString();

        if (UserName == "0")
        {
            cout << "\n Operation cancelled by User.\n";
            return false;
        }

        attempts--;
        if (attempts == 0)
        {
            cout << "\n Maximum attempts reached! Returning to main menu in 3s.\n";
            this_thread::sleep_for(chrono::seconds(3));
            return false;
        }
    }

    return true; // نجح - اسم المستخدم غير موجود
}

	static void R_ReadUserInformation(User& User)
	{

		cout << "\nEnter First name. ";
		User.FirstName = InputValidate::ReadString();

		cout << "\nEnter Last name. ";
		User.LastName = InputValidate::ReadString();

		cout << "\nEnter Email.";
		User.Email = InputValidate::ReadString();

		cout << "\nEnter phone Number. ";
		User.PhoneNumber = InputValidate::ReadString();

		cout << "\nEnter Password. ";
		User.Password = InputValidate::ReadString();

		cout << "\nEnter Permissions. ";
		User.Permissions = R_ReadPermissions(); 
	}

	static int R_ReadPermissions() 
	{
		
		int Permissions = 0;

		vector<PermissionOption> options = 
		{
	       {"Show Client List", User::permissions::ListClient},
	       {"Add New Client", User::permissions::AddNewClient},
	       {"Delete Client", User::permissions::DeleteClient},
	       {"Update Client", User::permissions::UpdateClient},
	       {"Find Client", User::permissions::FindClient},
	       {"Transactions", User::permissions::Tranactions},
	       {"Manage Users", User::permissions::ManageUser},
		   {"Show Login Register List" ,User::permissions::RegisrteList} 

		};

		for (auto& option : options) 
		
		{
			cout << "\n" << option.Name << "? y/n? ";
			char Answer;

			cin >> Answer;
			if (Answer == 'y' || Answer == 'Y')
			{
				Permissions |= option.Value; 
			}
		}

		return Permissions; 
	}

	static void R_SaveAndPrintResult(User &User)
	{
		User::SaveResult  SaveResult; 
		SaveResult = User.Save();

		switch (SaveResult)
		{
		case User::SaveResult::Succeeded:
		{
			cout << "\nUser updated succeessfully.";   
			PrintUserInfo(User);   
			break;
		}
		case User::SaveResult::FileEmptyObject:
		{
			cout << "\nError User was not saved because it's Empty.";
			break;
		}
		case User::SaveResult::FailedUserNameExists: 
		{
			cout << "User Number Aready Used."; 
			break;
		}
		}

	}


public:

	static void AddNewUser()
	{
		P_ScreenHeder("Add New User Screen"); 
		string UserName = R_ReadUserName("Please Enter Username.");

		if (!R_CheckUserName(UserName))
			return; 

		User user = User::GetNewUsertObject(UserName);

		R_ReadUserInformation(user); 

		R_SaveAndPrintResult(user); 


	}
};

