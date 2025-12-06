#pragma once



#include<iostream>
#include <chrono>
#include <thread>
#include"User.h"
#include"HeadScreen.h"
#include"InputValidate.h"	

using namespace std;

class FindUserScreen : protected HeadScreen 
{

private:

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

		// for (short attempts = 2; attempts >= 0; --attempts)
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


	static void R_FindUser()
	{
		P_ScreenHeder("find User Screen");
		string username = R_ReadUsername("Please Enter User Name: ");


		if (!R_checkUserName(username))
		return;


		User user = User::Find(username);
		R_PrintUserInfo(user);
	}


public:

	static void ShowFindUserScreen()
	{
		R_FindUser(); 
	}

};

