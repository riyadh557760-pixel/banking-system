#pragma once

#include<iostream>
#include <iomanip>
#include<string>	
#include "HeadScreen.h" 
#include"Currency.h"	

using namespace std; 

class ListCurrencyScreen : protected HeadScreen	 
{

private:


	static void R_PrintTitlelRecored()
	{
		cout << "\n\n";
		cout << P_Tabs(2) << "| " << left << setw(37) << "Country"; 
		cout << "| " << left << setw(7) << "Code"; 
		cout << "| " << left << setw(38) << "Name"; 
		cout << "| " << left << setw(9) << "Rate/(1$)" << endl;  
		cout << P_Tabs(2) << string(100, '-') << "\n"; 
	}

	static void R_PrintCurrencyRecoredLine(Currency& currency)
	{
		cout << P_Tabs(2) << "| " << setw(37) << left << currency.Country(); 
		cout << "| " << setw(7) << left << currency.CurrencyCode();
		cout << "| " << setw(38) << left << currency.CurrencyName();
		cout << "| " << setw(9) << right << currency.Rate() << "|";
		cout << endl; 
	}

	static void PrintCurrencyList(vector<Currency> &currencyrecord)
	{
		if (currencyrecord.empty()) 
		{
			cout << "\n No currencies Available In the System!\n\n";
		}
		else
		{
			for (Currency & currency : currencyrecord)
			{
				R_PrintCurrencyRecoredLine(currency);    
			}
			cout << P_Tabs(2) << string(100, '-') << "\n";   
		}
	}


	static const string R_Title()
	{
		return "Currency List Screen";
	} 


	static void R_CurrencyListScreen()
	{
		vector<Currency> currencyrecord = Currency::GetCurrencyList();
		string subtitle = "\t\t (" + to_string(currencyrecord.size()) + ") Currency(ies).";


		P_ScreenHeder(R_Title(), subtitle);

		R_PrintTitlelRecored();

		PrintCurrencyList(currencyrecord); 
	}

public:

	static void ShowCurrencyListScreen()
	{
		R_CurrencyListScreen(); 
	}
};

