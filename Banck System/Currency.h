#pragma once


#include<iostream>
#include<vector>
#include"clsString.h"
#include<fstream>
#include<string>
#include"clsString.h"

using namespace std;


class Currency
{

private:

	static const string  CurrencyFileName;
	static const string  Separator;

	enum Mode {EmptyMode = 0 , UpdateMode = 1};
	Mode R_Mode;

	string R_Country;
	string R_CurrencyCode;
	string R_CurrencyName;
	float R_Rate;


	static Currency R_GetEmptyCurrencyObject()
	{

		return Currency(Mode::EmptyMode, "", "", "", 0.0f);
	}

	static Currency R_ConvertLineUserToobject(string Line) 
	{
		vector<string> CurrencyData = clsString::Split(Line, Separator); 

		if (CurrencyData.size() < 4)
			return R_GetEmptyCurrencyObject(); 
		return Currency(Mode::UpdateMode,CurrencyData[0], CurrencyData[1], CurrencyData[2],  stof(CurrencyData[3]));

	}

	static vector<Currency> R_LoadDateFromFile()
	{

		vector<Currency> currencies;
		fstream File;

		File.open(CurrencyFileName, ios::in);

		if (!File.is_open())
			return{};
		{
			string Line;

			while (getline(File, Line))
			{
				Currency currency = R_ConvertLineUserToobject(Line); 

				currencies.push_back(currency); 
			}
			File.close();
		}
		return currencies;  
	}

	static string R_ConvertDataFromObjectToLine(Currency curr)
	{
		return (curr.R_Country + Separator + curr.R_CurrencyCode + Separator + curr.R_CurrencyName + Separator + to_string( curr.R_Rate));
	}

	static void R_SaveCurrencyDataToFile(vector<Currency> currency)
	{

		fstream File;
		string  DataLine;
		File.open(CurrencyFileName, ios::out);

		if (!File.is_open())
			return;

		{
			for (Currency& curr : currency)
			{

					DataLine = R_ConvertDataFromObjectToLine(curr);
					File << DataLine << endl;
			}
		}
		File.close();
	}

	void R_UpdateRate()
	{
		vector<Currency> currencydata;
		currencydata = R_LoadDateFromFile();


		for (Currency& currency : currencydata)
		{

			if (currency.CurrencyCode() == R_CurrencyCode)
			{
				currency.R_Rate = R_Rate;
			}
		}

		R_SaveCurrencyDataToFile(currencydata);
	}

public:

	Currency(Mode mode , string country , string currencycode , string currencyname , float rate) 
	: R_Mode(mode) , R_Country(country) , R_CurrencyCode(currencycode) ,
		R_CurrencyName(currencyname) , R_Rate(rate)
	{ }



	bool IsEmpty() const
	{
		return R_Mode == Mode::EmptyMode;
	}

	string Country() const
	{
		return R_Country;
	}

	string CurrencyCode() const
	{
		return R_CurrencyCode;
	}

	string CurrencyName() const
	{
		return R_CurrencyName;
	}

	float Rate() const
	{
		return R_Rate;
	}


	 void UpdateRate(float rate)
	{
		R_Rate = rate;
		R_UpdateRate();
	}


	static vector<Currency> GetCurrencyList() 
	{
		return R_LoadDateFromFile(); 
	}

	static Currency FindBycountry(string country) 
	{

		fstream File;

		File.open(CurrencyFileName, ios::in);

		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{

				Currency currency = R_ConvertLineUserToobject(Line); 

				if (currency.Country() == country)
				{
					File.close();
					return currency;
				}
			}
			File.close();
	    }
		return R_GetEmptyCurrencyObject(); 
	}

	static Currency Find(string CurrencyCode)
	{
		fstream File;
		File.open(CurrencyFileName, ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				Currency currency = R_ConvertLineUserToobject(Line);

				if (currency.CurrencyCode() == CurrencyCode) 
				{
					File.close();
					return currency;
				}
			}
			File.close();
		}
		return R_GetEmptyCurrencyObject();
	}

	static bool IsExist(string CurrencyCode)
	{
		Currency currency = Currency::Find(CurrencyCode);

		return (!currency.IsEmpty());
	}


	static Currency GetEmpty()
	{
		return R_GetEmptyCurrencyObject(); 
	}

	float ConvertToUSD(float amount)
	{
		return float((amount / Rate())); 
	}
	
	float ConvertToOtherCurrency(float amount, Currency currencydestination)
	{
		float amountiinUSD = ConvertToUSD(amount);

		if (currencydestination.CurrencyCode() == "USD")
			return amountiinUSD;

			return float((amountiinUSD * currencydestination.Rate()));
	}
};

const string  Currency::CurrencyFileName = "Currencies.txt";
const string  Currency::Separator = "#//#"; 