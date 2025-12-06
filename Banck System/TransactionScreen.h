#pragma once


#include<iostream>
#include"InputValidate.h"
#include"HeadScreen.h"
#include"DepositScreen.h"
#include"DepositScreen.h"
#include"WithdrawScreen.h"
#include"TotalBalanceScreen.h"
#include"TransferScreen.h" 
#include"TransfersLogScreen.h" 

using namespace std;


class TransactionScreen : protected HeadScreen  
{
private:

	enum enTransactionScreen
	{
		DepositScreen = 1, WithDrawScreen = 2, TotalBalances = 3 , Transfer = 4 , TransferLog = 5, ShowMainMenue = 6
	};

	static short ReadMinMenueScreen(const string Message)
	{
		P_SetColor(2); 
		cout << P_Tabs(5) << Message; 
		cout << P_Tabs(0);
		short Number = InputValidate::ReadIntNumberBetween(1, 6);
		return  Number;
	}    

	static void R_ShowDepositScreen()
	{
		system("cls"); 
		DepositScreen::ShowDepositScreen();
	}

	static void R_ShowWithDrowScreen() 
	{
		system("cls"); 
		WithdrawScreen::ShowWithdrowScreen(); 
	}

	static void R_ShowTotalBalancesScreen()
	{
		system("cls");  
		TotalBalanceScreen::ShowTotalBalanceScreen(); 

	}

	static void R_ShowTransferScreen()
	{
		TransferScreen::ShowTransferScreen();
	}

	static void R_ShowTransfersLogScreen()
	{
	
		TransfersLogScreen::ShowTransfersLogScreen();
	}

	static void R_GoBackToTransactionMenue()
	{
		cout << "\n\nPress any key to go back to Transactions Menue...";
		system("pause>0");
		ShowTransactionsMenue();
	}



	static void R_ExecuteAndReturn(void (*ScreenFunc)())
	{
		ScreenFunc(); 
		R_GoBackToTransactionMenue(); 
	}

	static void R_Operation()
	{

		enTransactionScreen chois = enTransactionScreen(ReadMinMenueScreen(">>Enter Your Choice,(1-6):"));


		switch (chois)
		{
		case enTransactionScreen::DepositScreen:
			{
			R_ExecuteAndReturn(R_ShowDepositScreen);
			break;
			}
		case enTransactionScreen::WithDrawScreen:
		{
			R_ExecuteAndReturn(R_ShowWithDrowScreen); 
			break;
		}
		case enTransactionScreen::TotalBalances:
		{
			R_ExecuteAndReturn(R_ShowTotalBalancesScreen); 
			break;
		}
		case enTransactionScreen::Transfer:
		{
			R_ExecuteAndReturn(R_ShowTransferScreen);
			break;
		}
		case enTransactionScreen::TransferLog:
		{
			R_ExecuteAndReturn(R_ShowTransfersLogScreen);
		}
		case enTransactionScreen::ShowMainMenue:
		{

		}
		default:
			break;
		}
	}



public:

	static void ShowTransactionsMenue() 
	{
		system("cls");   
		P_ScreenHeder(" S C R E E N");  
		P_SetColor(15); 
		cout << endl;
		cout << P_Tabs(4) << "===========================================================  \n\n"; 
		cout << P_Tabs(5) << "               TRANSACTION MENUE         " << endl << endl; 
		cout << P_Tabs(4) << "===========================================================    \n";
		cout << P_Tabs(4) << "  [1] Deposit.                                                 \n";
		cout << P_Tabs(4) << "  [2] WithDrow.                                                \n"; 
		cout << P_Tabs(4) << "  [3] TotalBalances.                                           \n";
		cout << P_Tabs(4) << "  [4] Transfer.                                                \n";
		cout << P_Tabs(4) << "  [5] Transfer Log                                             \n";
		cout << P_Tabs(4) << "  [6] Main Menue.                                              \n";
		cout << P_Tabs(4) << "===========================================================    \n"; 

		R_Operation();
		
	}

};

