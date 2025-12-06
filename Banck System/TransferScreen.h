#pragma once

#include<iostream>
#include"BankClient.h"
#include"HeadScreen.h" 
#include"InputValidate.h"
#include"GloblFile.h"

using namespace std;


class TransferScreen : protected HeadScreen 
{

private:

	static void R_PrintClintCardInfo(BankClient& client)
	{
		cout << "\n";  
		cout << P_Tabs(4) << "Client card:\n";
		cout << P_Tabs(4) << string(30, '*') << "\n";
		cout << P_Tabs(4) << "Full name: " << client.FullName() << endl;
		cout << P_Tabs(4) << "Account Number: " << client.AccountNumber() << endl; 
		cout << P_Tabs(4) << "Account Balance: " << client.AccountBalance << endl; 
		cout << P_Tabs(4) << string(30, '*') << "\n\n";   
	}

	static bool Confirm(string  upmessage, const string& message = "Are you sure?")
	{
		char Answer;
		cout << P_Tabs(4) << upmessage << "\n"; 
		cout << P_Tabs(4) << message << " (y/n): "; 
		cin >> Answer;
		return (Answer == 'Y' || Answer == 'y');
	}

	static double R_ReadAmount(BankClient clientfrom) 
	{
		double amount = 0;
		do
		{
			cout << "\n"; 
			cout << P_Tabs(4) << "Enyer Tranfer amount.	";
			cin >> amount;

			if (amount > clientfrom.AccountBalance)  
			cout << "\nAmount must be Less than "<< clientfrom.AccountBalance << ". Try again."; 

		} while (amount > clientfrom.AccountBalance);
		return amount; 
	}

	static void ConfirmTransfer(BankClient &client , double amount , BankClient &destinationClient)
	{
		cout << "\n";

		if (Confirm("Confirm Transfer transaction?")) 
		{

			client.Transfer(amount, destinationClient, CurrentUser.UserName);   
			P_SetColor(2);
			cout << P_Tabs(4) << "Amount Transfer Successfully.\n";
		}
		else
		{
			P_SetColor(4); 
			cout << P_Tabs(4) << "Operation was cancelled.\n";
		}
		P_SetColor(15);     
	}

	static string  R_ReadAccountNumber(const string & message)
	{
		string AccountNumber;

		//أضف التحقق من الطول

		while (true)
		{
			cout << P_Tabs(4) << message /*<< " (letters and digits only, no spaces): "*/;
			cin >> AccountNumber;

			bool valid = true;
			for (char c : AccountNumber)
			{
				if (!isalnum(static_cast<unsigned char>(c))) // يتحقق أنه حرف أو رقم فقط
				{
					valid = false;
					break;
				}
			}

			if (valid && !AccountNumber.empty())
				return AccountNumber;
		}
		cout << P_Tabs(4)  << "Invalid input. Please use only letters and digits, no spaces.\n";

	}

	static void R_IsClientExist(string& accountnumber)
	{
		short maxAttempts = 3;
		short attempts = 0;

		while (!BankClient::IsClientExist(accountnumber) && attempts < maxAttempts)
		{
			cout << P_Tabs(4) << "Client with [" << accountnumber << "] does not exist.\n";

			attempts++;

			short remaining = maxAttempts - attempts;

			if (remaining > 0)
			{
				cout << P_Tabs(4) << "You have " << remaining << " attempt(s) remaining.\n";
				accountnumber = R_ReadAccountNumber("Please enter Account Number");

			}
		}

		if (BankClient::IsClientExist(accountnumber))
		{
			cout << P_Tabs(4) << "Client found with account number: " << accountnumber << endl;
		}
		else
		{
			cout << P_Tabs(4) << "Maximum attempts reached. Exiting...\n";
		}
	}

	static  BankClient R_GetClint(const string& message)
	{ 
		string  accountnumber = R_ReadAccountNumber(message);   
		R_IsClientExist(accountnumber);  
		return  BankClient::Find(accountnumber);   
	}

	

	static void R_TransferScreen()  
	{
		P_ScreenHeder("Transfer Screen"); 
		
		BankClient clientfrom = R_GetClint("Please enter Account Number to Transfer from: "); 
		R_PrintClintCardInfo(clientfrom);
		
		BankClient clientto = R_GetClint("Please enter Account Number to Transfer to: "); 
		R_PrintClintCardInfo(clientto);  

		 
		double amount = R_ReadAmount(clientfrom);  

		ConfirmTransfer(clientfrom, amount, clientto);  

		R_PrintClintCardInfo(clientfrom);  
		R_PrintClintCardInfo(clientto);   
	}

public:

	static void ShowTransferScreen()
	{
		R_TransferScreen();
	}
};

