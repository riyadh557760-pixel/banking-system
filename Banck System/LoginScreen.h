#pragma once

#include<iostream>
#include"GloblFile.h"
#include"User.h"
#include"MainMenue.h"
#include"HeadScreen.h"
#include"AuthService.h"

using namespace std;


class LoginScreen : protected HeadScreen
{

private:

	static void R_Read(string& username, string& password)
	{
		P_SetColor(15);   
		cout << P_Tabs(4) << "Enter User Name: "; 
		username = InputValidate::ReadString();

		cout << P_Tabs(4) << "Enter Password: ";
		password = InputValidate::ReadString(); 
	}

	static bool R_TryLogin()
	{
		string username, password;  
		short attempts = 3;

		while (CurrentUser.IsEmpty() && attempts > 0)
		{ 
			R_Read(username, password); 

			CurrentUser = AuthService::Login(username, password); 

			if (!CurrentUser.IsEmpty())
				return true;
			else
			{
				P_SetColor(12); 
				cout << P_Tabs(4) << "Invlaid UserName or Password. Attempts left: [" << attempts--<<"]. \n"; 
			}
			
		}

		return false; 
	}

	static bool R_Login()
	{
		
		system("cls");
		P_ScreenHeder("Login Screen");

		if(R_TryLogin())
		{
			CurrentUser.LoginRegister(); 
			MainMenue::ShowMainMenueScreen(); 
			return true;
		}
		else
		{
			cout << endl;   
			P_SetColor(4);
			cout << P_Tabs(6) << "Access denied.\n";   
			P_ShowCountdown(3, "Please wait 3 seconds to exit the system, ");  
			return false;
		}
	}

public:


	static bool ShowLoginScreen()
	{
		return R_Login(); 
	}
};

