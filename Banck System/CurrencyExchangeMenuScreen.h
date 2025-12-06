#pragma once

#include<iostream>
#include"Currency.h"
#include"HeadScreen.h"
#include"InputValidate.h"
#include"ListCurrencyScreen.h" 
#include"FindCurrencyScreen.h"
#include"UpdateCurrencyRate.h"
#include"CurrencyCalculator.h"

using namespace std;


class CurrencyExchangeMenuScreen : protected HeadScreen 
{

private:

	enum CurrencyExchangeOp
	{
		ListCurrency = 1,
		FindCurrency = 2,
		UpdateRate = 3,
		CurrencyCalculator = 4, 
		MainMenue = 5 
	};

	static short R_ReadMenueScreen(const string &Message)     
	{
		P_SetColor(2);
		cout << P_Tabs(5) << Message; 
		cout << P_Tabs(0);
		short Number = InputValidate::ReadIntNumberBetween(1, 5);
		return  Number;
	}

	static void R_ListCurrency()
	{
		ListCurrencyScreen::ShowCurrencyListScreen(); 
	}

	static void R_FindCurrency()
	{
		FindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void R_UpdateRate()
	{
		UpdateCurrencyRate::ShowUpdateRate();
	}

	static void R_CurrencyCalculator()
	{
		CurrencyCalculator::ShowCurrencyCalculatorScreen();
	}


	static void R_Pause()
	{
		P_SetColor(15);    
		cout << "\n";
		cout << P_Tabs(4) << "Press any key to go back to Currency Exchange Menu...";
		cout << P_Tabs(4) << system("pause>0");
	}

	static void R_ExecuteAndReturn(void (*ScreenFunc)())
	{
		ScreenFunc();

	}

	static void R_PrintMenuOption(int optionNumber, const string& optionText)
	{
		cout << P_Tabs(4) << "  [" << optionNumber << "] " << optionText << ".";

		cout << string(60 - optionText.length(), ' ') << "\n";
	}

	static void R_CurrencyExchangeMenue() 
	{
		system("cls");
		P_ScreenHeder(" S C R E E N");
		P_SetColor(15);
		cout << endl;
		cout << P_Tabs(4) << "===========================================================\n\n";
		cout << P_Tabs(5) << "           Currency Exchange Menu         "      << endl << endl;
		cout << P_Tabs(4) << "===========================================================  \n";

		R_PrintMenuOption(1, "List Currency");
		R_PrintMenuOption(2, "Find Currency");
		R_PrintMenuOption(3, "Update Rate");
		R_PrintMenuOption(4, "Currency Calculator");
		R_PrintMenuOption(5, "GoBack To Main Menu");

		cout << P_Tabs(4) << "===========================================================  \n";

	}


	static void R_Operation(bool& running)
	{
		CurrencyExchangeOp Choise = CurrencyExchangeOp(R_ReadMenueScreen(">>Enter Your Choice,(1-5):"));


		switch (Choise)
		{
		case CurrencyExchangeOp::ListCurrency:
		{
			R_ExecuteAndReturn(R_ListCurrency); 
			break;
		}
		case CurrencyExchangeOp::FindCurrency:
		{
			R_ExecuteAndReturn(R_FindCurrency);
			break;
		}
		case CurrencyExchangeOp::UpdateRate:
		{
			R_ExecuteAndReturn(R_UpdateRate);
			break;
		}
		case CurrencyExchangeOp::CurrencyCalculator:
		{
			R_ExecuteAndReturn(R_CurrencyCalculator);
			break;
		}
		case CurrencyExchangeOp::MainMenue:
		{
			running = false;
			break;
		}
		default:
		{
			cout << "\nInvalid choice, try again.\n";
			R_Pause();
		}
		}
	}


	static void R_ShowCurrencyExchangScreen()
	{
		bool running = true;

		while (running)
		{
			R_CurrencyExchangeMenue();
			R_Operation(running);

			if (running) 
			{
				R_Pause();
			}
		}
	}

public:

		static void ShowCurrencyExchangScreen()
		{
			R_ShowCurrencyExchangScreen();  
		}

};

