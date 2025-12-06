#pragma once

#include<iostream>
#include<string>
#include<iomanip>
#include"InputValidate.h"
#include"HeadScreen.h"
#include"ClientListScreen.h"
#include"AddNewClient.h"
#include"UpdateClient.h"
#include"FindClients.h" 
#include"DeleteClients.h"
#include"TransactionScreen.h"
#include"ManageUsersMenueScreen.h"
#include"GloblFile.h" 
#include"LoginRegisteScreen.h"	
#include"CurrencyExchangeMenuScreen.h"

using namespace std;


class MainMenue : protected HeadScreen 
{
private:

	enum MainMenuOperations
	{ 
		ShowClientsList = 1,
		AddClint = 2,
		UpdateClientInformation = 3,
		FinedClient = 4,
		DeleteClient = 5, 
		Transaction = 6,
		ManageUsers = 7, 
		LoginRegister = 8,
		CurrencyExchange = 9,  
		LogOut = 10 
	};

	static short ReadMinMenueScreen(const string Message)
	{
		P_SetColor(2); 
		cout << P_Tabs(5) << Message;
		cout << P_Tabs(0);
		short Number = InputValidate::ReadIntNumberBetween(1, 10);
		return  Number;
	}

	static void R_ShowClientsList()
	{ 
		system("cls");
		ClientListScreen::ShowClientList();
	}

	static void R_AddClient()
	{
		AddNewClient::AddNewClint();
	}

	static void R_UpdateClientInformation() 
	{ 
		UpdateClient::UpdateClients();
	}

	static void R_FindClient() 
	{ 
		FindClients::FindClient();
	}

	static void R_DeleteClient()
	{
		DeleteClients::DeleteClient();
	}

	static void R_ProcessTransaction()
	{
		system("cls");   
		TransactionScreen::ShowTransactionsMenue();
	}

	static void R_ManageUsers() 
	{ 
		ManageUsersMenuScreen::ShowManageUserMenu(); 
	}

	static void R_LoginRegister()
	{
		LoginRegisteScreen::ShowLoginRegisteScreen();
	}

	static void R_CurrencyExchange()
	{
		CurrencyExchangeMenuScreen::ShowCurrencyExchangScreen();
	}

	static void R_Logout() 
	{
		CurrentUser = User::Empty();  

		cout << "\n\n";
		P_ScreenHeder(" S C R E E N");
		P_SetColor(15);  
		cout << P_Tabs(5) << "===========================================\n";
		cout << P_Tabs(5) << "|                                         |\n";
		cout << P_Tabs(5) << "|               GOOD BYE!                 |\n";
		cout << P_Tabs(5) << "|                                         |\n";
		cout << P_Tabs(5) << "|=========================================|\n";
		cout << P_Tabs(5) << "|                                         |\n";
		cout << P_Tabs(5) << "|    Thank you for using our system!      |\n";
		cout << P_Tabs(5) << "|                                         |\n";
		cout << P_Tabs(5) << "|     We hope to see you again soon.      |\n";
		cout << P_Tabs(5) << "|                                         |\n";
		cout << P_Tabs(5) << "===========================================\n";
		cout << "\n\n";

		P_ShowCountdown(3, " Returning to main menu in 3s , please wait ");
	}



	static void R_Pause()
	{
		cout << "\n\n";
		P_SetColor(15);    
		cout << P_Tabs(4) << "Press any key to go back to Main Menu....";
		cout << P_Tabs(4) << system("pause>0");
	}

	static void R_PrintMenuOption(int optionNumber, const string& optionText)
	{
		cout << P_Tabs(4) << "  [" << optionNumber << "] " << optionText << ".";

		cout << string(60 - optionText.length(), ' ') << "\n";
	}


	static void R_MainMenue()
	{
		P_ScreenHeder(" S C R E E N");
		P_SetColor(15);
		cout << endl;
		cout << P_Tabs(4) << "===========================================================\n\n";
		cout << P_Tabs(5) << "         M I N  M E N U E  S C R E E N           " << endl << endl;
		cout << P_Tabs(4) << "=========================================================== \n";

		R_PrintMenuOption(1, "Show Clients List");
		R_PrintMenuOption(2, "Add Clint");
		R_PrintMenuOption(3,"Update Client Information");
		R_PrintMenuOption(4, "Fined Client");
		R_PrintMenuOption(5, "Delete Client");
		R_PrintMenuOption(6, "Transaction");
		R_PrintMenuOption(7, "Manage Users");
		R_PrintMenuOption(8, "Login Register List");
		R_PrintMenuOption(9, "Currency Exchange");
		R_PrintMenuOption(10, "LogOut");

		cout << P_Tabs(4) << "=========================================================== \n";

	}

	static void R_Operation(bool &choice)
	{

			MainMenuOperations Choice = MainMenuOperations(ReadMinMenueScreen(">>Enter Your Choice,(1-10):"));

			cout << P_Tabs(4)  << "You selected Option: " << Choice << endl; 

			switch (Choice)
			{
			case MainMenuOperations::ShowClientsList:
			{
				R_ShowClientsList(); 
				choice = true;
				break;
			}
			case MainMenuOperations::AddClint:
			{
				R_AddClient();
				choice = true;
				break;
			}
			case MainMenuOperations::UpdateClientInformation:
			{
				R_UpdateClientInformation();
				choice = true;
				break;
			}
			case MainMenuOperations::FinedClient:
			{
				R_FindClient();
				choice = true;
				break;
			}
			case MainMenuOperations::DeleteClient:
			{
				R_DeleteClient();
				choice = true; 
				break;
			}
			case MainMenuOperations::Transaction:
			{
				R_ProcessTransaction(); 
				choice = false;
				break;
			}
			case MainMenuOperations::ManageUsers:
			{
				R_ManageUsers();
				break;
			}
			case MainMenuOperations::LoginRegister:
			{
				R_LoginRegister();
				choice = false;
				break;
			}
			case MainMenuOperations::CurrencyExchange:
			{
				R_CurrencyExchange();
				choice = false; 
				break;

			}
			case MainMenuOperations::LogOut:
			{
				R_Logout();
				choice = false; 
				return;
			}
			
			default:
				cout << "\nInvalid choice! Please enter a valid option (1-10).\n";
			}

			
		
	}


	static void R_ShowMainMenueScreen()
	{
		bool choice = false;

		while (true)
		{
			R_MainMenue();
			R_Operation(choice);

			if (choice)
			{
				R_Pause();  
			}
			
		}
	}

public:

	static void ShowMainMenueScreen()
	{		
		R_ShowMainMenueScreen();
	}


};

