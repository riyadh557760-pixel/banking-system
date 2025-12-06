#pragma once


#include<iostream>
#include <chrono>
#include <thread>
#include"User.h"
#include"HeadScreen.h"
#include"InputValidate.h"	

using namespace std;

class DeleteUserScreen : protected HeadScreen 
{

private:


	static string R_ReadUserName(const string& message)
	{
		string  username;
		cout << P_Tabs(4) << message; 
		 username = InputValidate::ReadString();  
		return username; 
	}

	static bool R_checkUserName(string &username ) 
	{
		
		short attempts = 3;


		while (!User::IsUserExist(username) && attempts > 0) 
		{
			cout << "\n"; 
			cout << P_Tabs(4) << " User Name [" << username << "] does NOT exist.\n"; 
			cout << P_Tabs(4) << "Attempts left: " << attempts << "\n\n"; 


			cout << P_Tabs(4) << "Enter another Account Number Or ( type '0' to cancel): ";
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

	static void R_OperationDelete(User user)
	{
		char Answer;
		cout << P_Tabs(4) << "Are you sure want to delete this User, (y/n)?. ";
		cin >> Answer;


		if (Answer == 'N' || Answer == 'n')
		{
			cout << P_Tabs(4) << "\nOperation cancelled by user.\n";
			return;
		}

		if (Answer == 'Y' || Answer == 'y')
		{
			if (user.Delete())
			{
				cout << P_Tabs(4) << "User Delete Successfully.\n"; 
				R_PrintUserInfo(user); 
			}
			else
				cout << P_Tabs(4)  << "Error User Was not Deleted.\n"; 
		}
	}

	static void R_PrintUserInfo(User& User)
	{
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


	static void R_DeleteUser()
	{
		P_ScreenHeder("Delete User Screen.");

		string username = R_ReadUserName("Please Enter User Name. ");

		if (!R_checkUserName(username))
			return;

		User user = User::Find(username);
		R_PrintUserInfo(user); 

		R_OperationDelete(user); 
	}

public:


	static void ShowDeleteUserScreen()
	{ 
		R_DeleteUser(); 
	}

};

