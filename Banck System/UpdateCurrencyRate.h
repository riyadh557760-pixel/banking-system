#pragma once

#include<iostream>
#include"Currency.h"
#include"HeadScreen.h"
#include"InputValidate.h"	
#include <chrono>
#include <thread>

using namespace std;


class UpdateCurrencyRate : protected HeadScreen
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

	static bool Confirm(string  upmessage, const string& message = "Are you sure?")
	{
		char Answer;
		cout << P_Tabs(4) << upmessage << "\n" << message << " (y/n): ";
		cin >> Answer;
		return (Answer == 'Y' || Answer == 'y');
	}


	static void ConfirmUpdateRate(Currency &currency)
	{
		float NewRat = 0.00f;  

		do
		{
			cout << P_Tabs(4) << "\nPlease Enter New Rate ? ";
			NewRat = InputValidate::ReadFloatNumber();

			if (NewRat <= 0.00f)
				cout << P_Tabs(4) << "\nThe Rate must not be equal to 0. Try again..";

		} while (NewRat <= 0.00f);

		if (Confirm("Confirm Update Read?"))
		{

			currency.UpdateRate(NewRat);
			cout << P_Tabs(4) << "\nRate Update Successfully.\n";
			cout << P_Tabs(4) << "\nNew Rate Is: " <<currency.Rate();

		}
		else
		{
			cout << P_Tabs(4) << "\nOperation was cancelled.\n";
		}
	}


	static void R_PrintCurrencyInfo(Currency& currency)
	{
		P_SetColor(15);
		cout << P_Tabs(4) << "\n\n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "   Currency Card Information  \n";
		cout << P_Tabs(4) << "================================\n";
		cout << P_Tabs(4) << "Country Name  : " << currency.Country() << endl;
		cout << P_Tabs(4) << "Currency Code : " << currency.CurrencyCode() << endl;
		cout << P_Tabs(4) << "Currency Name : " << currency.CurrencyName() << endl;
		cout << P_Tabs(4) << "Rate          : " << currency.Rate() << endl;
		cout << P_Tabs(4) << "================================\n\n";
	}



	static void R_UpdateRate()
	{
		P_ScreenHeder("U P D A T E  R A T E");

		string  coude = R_ReadText("Enter Currency Code.");

		R_checkCurrencyCode(coude); 


		Currency currency = Currency::Find(coude);
		R_PrintCurrencyInfo(currency);


		ConfirmUpdateRate(currency);
		R_PrintCurrencyInfo(currency); 
	}
public:

	static void ShowUpdateRate()
	{
		R_UpdateRate(); 
	}
};

