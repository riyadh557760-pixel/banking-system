#pragma once



#include<iostream>
#include"Currency.h"
#include"HeadScreen.h"
#include"InputValidate.h"

using namespace std;


class CurrencyCalculator : protected HeadScreen
{

private:


	static float R_ReadAmount(const string& Massge)
	{
		float amount = 0.0f;
		cout << "\n";
		cout << P_Tabs(4) << Massge;
		amount = InputValidate::ReadFloatNumber();

		return amount; 
	}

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
			cout << P_Tabs(4) << "     Attempts left: " << attempts << "\n\n";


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
				cout << "\n";  
				cout << P_Tabs(4) << " Maximum attempts reached! Returning to main menu in 3s...\n";
				this_thread::sleep_for(chrono::seconds(3));
				return false;
			}
		}
		return true;
	}

	static Currency R_GetCurrency(const string& Massge)
	{
		string  code = R_ReadText(Massge); 

		if (!R_checkCurrencyCode(code))
		{
			return Currency::GetEmpty();
		}

		Currency currency = Currency::Find(code); 
		return currency;      

	}

	static void R_PrintCurrencyInfo(Currency& currency ,  string Title = "   Currency Card Information  ")
	{
		P_SetColor(15);
		cout << P_Tabs(4) << "\n\n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) <<               Title          << "\n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "Country Name  : " << currency.Country() << endl;
		cout << P_Tabs(4) << "Currency Code : " << currency.CurrencyCode() << endl;
		cout << P_Tabs(4) << "Currency Name : " << currency.CurrencyName() << endl;
		cout << P_Tabs(4) << "Rate(1$)      : " << currency.Rate() << endl;
		cout << P_Tabs(4) << "================================\n\n";
	}

	static void R_ConvertBetweenCurrenciesAndPrintResult(float amount, Currency currencyfrom, Currency currencyTo)
	{
		
		R_PrintCurrencyInfo(currencyfrom, "  Convert From: ");

		float amountinUSD = currencyfrom.ConvertToUSD(amount);

		cout << P_Tabs(4)  << amount << " " << currencyfrom.CurrencyCode() << " = " << amountinUSD << "USD\n"; 

		if (currencyTo.CurrencyCode() == "USD")
			return;

		cout << P_Tabs(4) << "\nConverting from USD to: \n";
		R_PrintCurrencyInfo(currencyTo, " TO: ");

		float amountinUSD2  = currencyfrom.ConvertToOtherCurrency(amount, currencyTo);

		cout << P_Tabs(4) << amount << " " << currencyfrom.CurrencyCode() << " = "
			<< amountinUSD2 << "USD" << " "  << currencyTo.CurrencyCode() << endl; 
	}

	static void R_CurrencyNotFound()
	{
		P_SetColor(4);
		cout << "\n\n";    
		cout << P_Tabs(4) << "The currency code is not found in the system, \n";
		cout << P_Tabs(4) << "   please check the currency code or add the currency code in the system.\n"; 

	}

	static void R_CurrencyCalculator()
	{
		char answer = 'n';

		do
		{
			P_ScreenHeder("Currency Calculator");


			Currency currencyfrom = R_GetCurrency("Enter Currency1 Code: ");

			if (currencyfrom.IsEmpty())
			{
				R_CurrencyNotFound(); 
				break;
			}
				
			
			Currency currencyTo = R_GetCurrency("Enter Currency2 Code: ");      

			if (currencyfrom.IsEmpty() || currencyTo.IsEmpty())  
			{
				R_CurrencyNotFound();
				break; 
			}
			else
			{
				float amount = R_ReadAmount("Please Enter Amount."); 
				R_ConvertBetweenCurrenciesAndPrintResult(amount, currencyfrom, currencyTo);  

				cout << P_Tabs(4) << "Do you want to perform auther calculation? y/n: ";  
				cin >> answer;  
			} 
			
			

		} while (answer == 'y' || answer == 'Y');
	}
public:


	static void ShowCurrencyCalculatorScreen()
	{
		R_CurrencyCalculator();
	}
};

