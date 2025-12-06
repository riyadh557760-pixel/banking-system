#pragma once



#include<iostream>
#include <chrono>
#include <thread>
#include"Currency.h"
#include"HeadScreen.h"
#include"InputValidate.h"	

using namespace std;



class FindCurrencyScreen : protected HeadScreen 
{

private:

	static string R_ReadText(const string& Massge)
	{
		string Text = "";
		cout << P_Tabs(4) << Massge;
		Text = InputValidate::ReadString();
		return Text;   
	}

	static bool R_checkCurrencyCode(string& CurrencyCode)
	{

		short attempts = 3;

		// for (short attempts = 2; attempts >= 0; --attempts)
		while (!Currency::IsExist(CurrencyCode) && attempts > 0)
		{
			cout << "\n";
			cout << P_Tabs(4) << " Country Currency Code[" << CurrencyCode << "] does NOT exist.\n";
			cout << P_Tabs(4) << "Attempts left: " << attempts << "\n\n";


			cout << P_Tabs(4) << "Enter another Country Currency Code Or ( type '0' to cancel): ";
			CurrencyCode = InputValidate::ReadString();

			if (CurrencyCode == "0")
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

	static void R_PrintCurrencyInfo(Currency& currency)
	{
		P_SetColor(15);
		cout << P_Tabs(4) << "\n\n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "   Currency Card Information  \n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "Country Name  : " << currency.Country() << endl;
		cout << P_Tabs(4) << "Currency Code : " << currency.CurrencyCode()<< endl;
		cout << P_Tabs(4) << "Currency Name : " << currency.CurrencyName() << endl;
		cout << P_Tabs(4) << "Rate          : " << currency.Rate() << endl;
		cout << P_Tabs(4) << "================================\n\n";
	}


	static void R_FindCurrency()
	{
		P_ScreenHeder("Find Country Currency Screen");
		string Currencyname = R_ReadText("Please Enter Currency Code: ");

		if (!R_checkCurrencyCode(Currencyname))
			return;

		Currency currency = Currency::Find(Currencyname);
		R_PrintCurrencyInfo(currency);    
	}

public:


	static void ShowFindCurrencyScreen()
	{
		R_FindCurrency(); 
	}


};

