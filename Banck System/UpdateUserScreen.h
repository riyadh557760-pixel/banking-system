#pragma once


#include<iostream>
#include <chrono>
#include <thread>
#include"User.h"
#include"HeadScreen.h"
#include"InputValidate.h"	

using namespace std;


class UpdateUserScreen : protected HeadScreen 
{

private:
	struct PermissionOption 
	{
		string Name;
		int Value;
	};


	static short R_ReadOption(const string& massge)
	{
		P_SetColor(2);
		cout << P_Tabs(5) << massge;
		short number = InputValidate::ReadIntNumberBetween(1, 8);
		return number;

	}

	static string R_ReadUsername(const string& Massge)
	{
		string Username = "";
		cout << P_Tabs(4) << Massge;
		Username = InputValidate::ReadString();
		return Username; 
	}

	static bool R_checkUserName(string& username) 
	{

		short attempts = 3;


		while (!User::IsUserExist(username) && attempts > 0)
		{
			cout << "\n";
			cout << P_Tabs(4) << " User Name [" << username << "] does NOT exist.\n";
			cout << P_Tabs(4) << "Attempts left: " << attempts << "\n\n";


			cout << P_Tabs(4) << "Enter another User Name Or ( type '0' to cancel): ";
			username = InputValidate::ReadString();

			if (username == "0")
			{
				cout << P_Tabs(4) << " Operation cancelled by user.\n";
				return false;
			}



			attempts--;
			if (attempts == 0)
			{
				cout << P_Tabs(4) << " Maximum attempts reached! Returning to main menu in 3s...\n";
				this_thread::sleep_for(chrono::seconds(3));
				return false;

			}


		}
		return true;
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

	static void R_ReadUserInformation(User & user)
	{


		cout << P_Tabs(4) << "Enter First name. ";
		user.FirstName = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter Last name. ";
		user.LastName = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter Email.";
		user.Email = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter phone Number. ";
		user.PhoneNumber = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter Password. ";
		user.Password = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter Permissions. ";
		user.Permissions = R_ReadPermissions(); 
	}

	static void Choices()
	{
		cout << "\n\n";
		P_SetColor(9);
		cout << P_Tabs(4) << "----------------------------------\n";
		cout << P_Tabs(5) << "Update User Information.\n";
		cout << P_Tabs(4) << "----------------------------------\n";
		cout << P_Tabs(4) << "1.Update All.\n";
		cout << P_Tabs(4) << "2.Update first name.\n";
		cout << P_Tabs(4) << "3.Update Last name.\n";
		cout << P_Tabs(4) << "4.Update Email.\n";
	    cout << P_Tabs(4) << "5.Update Phone Number.\n";
		cout << P_Tabs(4) << "6.Update Password code.\n";
		cout << P_Tabs(4) << "7.Update Permissions.\n";
		cout << P_Tabs(4) << "8.Cancel updat.\n";
		cout << P_Tabs(4) << "----------------------------------\n";
	}

	static void ModifyClientField(User& user, bool &cancel)
	{
		
		Choices();
		short Choose = R_ReadOption(">>Enter Your Choice,(1-8):");

		switch (Choose)
		{
		case 1:
		{
			cout << P_Tabs(4) << "Update All\n";
			R_ReadUserInformation(user);
			break;
		}
		case 2:
		{
			cout << P_Tabs(4) << "Enter First name. ";
			user.FirstName = InputValidate::ReadString();
			break;
		}
		case 3:
		{
			cout << P_Tabs(4) << "Enter Last name. ";
			user.LastName = InputValidate::ReadString();
			break;
		}
		case 4:
		{
			cout << P_Tabs(4) << "Enter Email.";
			user.Email = InputValidate::ReadString();
			break;
		}
		case 5:
		{
			cout << P_Tabs(4) << "Enter phone Number. ";
			user.PhoneNumber = InputValidate::ReadString(); 
			break;
		}
		case 6:
		{
			cout << P_Tabs(4) << "Enter Password code. ";
			user.Password = InputValidate::ReadString();
			break;
		}
		case 7:
		{
			cout << P_Tabs(4) << "Enter Permissions. ";
			user.Permissions = R_ReadPermissions(); 
			break;
		}
		case 8:
		{

			cancel = true;
			break;
		}
		}
	}

	static  void R_SaveAndPrintResult(User user) 
	{
		User::SaveResult saveuser;
		saveuser = user.Save();

		switch (saveuser)
		{
		case User::SaveResult::Succeeded:
		{
			cout << P_Tabs(4) << "User updated succeessfully.";
			R_PrintUserInfo(user);
			break;
		}
		case User::SaveResult::FileEmptyObject:
		{
			cout << P_Tabs(4) << "Error User was not saved because it's Empty.";
			break;
		}
		}

	}

	static void R_PrintUserInfo(User& User)
	{
		P_SetColor(15);
		cout << P_Tabs(4) << "\n\n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "       User Card Information   \n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "First Name  : " << User.FirstName << endl;
		cout << P_Tabs(4) << "Last Name   : " << User.LastName << endl;
		cout << P_Tabs(4) << "Full Name   : " << User.FullName() << endl;
		cout << P_Tabs(4) << "Email       : " << User.GetEmail() << endl;
		cout << P_Tabs(4) << "Phone       : " << User.GetPhoneNumber() << endl;
		cout << P_Tabs(4) << "User Name   : " << User.UserName << endl;
		cout << P_Tabs(4) << "Password    : " << User.Password << endl;
		cout << P_Tabs(4) << "Permissions : " << User.Permissions << endl;
		cout << P_Tabs(4) << "================================\n";
	}



	static void R_UpdateUser()
	{
		P_ScreenHeder("Update User Screen"); 
		bool cancel = false; 
		string username = R_ReadUsername("Please Enter User Name: ");

		if (!R_checkUserName(username))
			return;

		User user = User::Find(username);
		R_PrintUserInfo(user);

		ModifyClientField(user, cancel); 

		if (cancel)
		{
			P_SetColor(4);
			cout << P_Tabs(4) << "Update User Information Canceld. \n"; 
			return; 
		}

		R_SaveAndPrintResult(user); 

	}


public:

	static void ShowUpdateUserScreen()
	{
		R_UpdateUser();
	}
};

