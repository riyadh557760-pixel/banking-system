#pragma once

#include<iostream>
#include"InputValidate.h"
#include"HeadScreen.h"
#include"ListUsersScreen.h"
#include"AddNewUserScreen.h"
#include"DeleteUserScreen.h"
#include"UpdateUserScreen.h"
#include"FindUserScreen.h"	

using namespace std;


class ManageUsersMenuScreen : protected HeadScreen
{
private:
	enum ManageUsersMenuOptions
	{
		ListUsers = 1, AddUser = 2, DeleteUser = 3, 
		UpdateUser = 4, FindUser = 5 , MainMenu = 6
	};



	static short R_ReadManageUsersMenuOption(const string &message)
	{
		P_SetColor(2);
		cout << P_Tabs(5) << message;
		short number = InputValidate::ReadIntNumberBetween(1, 6);
		return number; 
	}

	static void R_ShowUsersList()
	{
		ListUsersScreen::ShowuserList();
	}

	static void R_AddUser()
	{
		AddNewUserScreen::AddNewUser();
	}

	static void R_DeleteUser()
	{
		DeleteUserScreen::ShowDeleteUserScreen(); 
	}

	static void R_UpdateUserInformation()
	{
		UpdateUserScreen::ShowUpdateUserScreen();
	}

	static void R_FindUser()
	{
		FindUserScreen::ShowFindUserScreen(); 
	}

	

	static void R_Pause()
	{
		P_SetColor(15);      
		cout << P_Tabs(4) << "Press any key to go back to Manage Users Menu...";
		cout << P_Tabs(4) <<  system("pause>0"); 
	}

	static void R_ExecuteAndReturn(void (*ScreenFunc)())
	{
		ScreenFunc();
	
	}

	static void R_PrintMenuOption(int optionNumber, const string& optionText)
	{
		cout << P_Tabs(4) << "  [" << optionNumber << "] " << optionText<<".";
		
		cout << string(60 - optionText.length(), ' ') << "\n";
	}

	static void R_ManageUserMenu()
	{
		system("cls");
		P_ScreenHeder(" S C R E E N");
		P_SetColor(15);
		cout << endl;
		cout << P_Tabs(4) << "===========================================================\n\n";
		cout << P_Tabs(5) << "               MANAGE USERS Menu         " << endl << endl;
		cout << P_Tabs(4) << "===========================================================  \n";

	    	R_PrintMenuOption(1, "List User");
			R_PrintMenuOption(2,"Add User");
			R_PrintMenuOption(3, "Delete User");
			R_PrintMenuOption(4,"Update User");
			R_PrintMenuOption(5,"Find User");
			R_PrintMenuOption(6, "GoBack To Main Menu");

		cout << P_Tabs(4) << "===========================================================  \n";
	}

	static void R_Operation(bool &running)
	{
		ManageUsersMenuOptions choice = ManageUsersMenuOptions(R_ReadManageUsersMenuOption(">>Enter Your Choice,(1-6):"));
			switch (choice)
			{
			case ManageUsersMenuOptions::ListUsers:
			{
				R_ExecuteAndReturn(R_ShowUsersList);
				break;
			}
			case ManageUsersMenuOptions::AddUser:
			{
				R_ExecuteAndReturn(R_AddUser);
				break;
			}
			case 
				ManageUsersMenuOptions::DeleteUser:
			{
				R_ExecuteAndReturn(R_DeleteUser);
				break;
			}
			case ManageUsersMenuOptions::UpdateUser:
			{
				R_ExecuteAndReturn(R_UpdateUserInformation);
				break;
			}
			case ManageUsersMenuOptions::FindUser:
			{
				R_ExecuteAndReturn(R_FindUser);
				break;
			}
			case ManageUsersMenuOptions::MainMenu:
			{
				running = false;
				break;
			}
			default:
			{
				cout << "\nInvalid choice, try again.\n";
				R_Pause(); 
				break;
			}
		    }
	}


	static void R_StartManageUser()
	{
		bool running = true;

		while (running)
		{
			R_ManageUserMenu();

			R_Operation(running); 

			if (running) 
			{
				R_Pause();
			} 
		}
	}


public:

	static void ShowManageUserMenu()
	{
		R_StartManageUser();
	}

};

