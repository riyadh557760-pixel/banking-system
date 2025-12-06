#pragma once

#include <iostream>
#include "HeadScreen.h"
#include "Person.h"
#include "BankClient.h"
#include "InputValidate.h"	

using namespace std;

class FindClients : protected HeadScreen
{

private:

	static void PrintClientInfo(BankClient& Client)
	{

		P_ScreenHeder("Find Clients Screen", "\t\tClient Found"); 

		P_SetColor(14);
		cout << P_Tabs(5) << "===================================\n";
		cout << P_Tabs(5) << "       Client Card Information   \n";
		cout << P_Tabs(5) << "===================================\n";
		cout << P_Tabs(5) << left << setw(15) << "  First Name:" << Client.FirstName << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Last Name:" << Client.LastName << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Full Name:" << Client.FullName() << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Email:" << Client.GetEmail() << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Phone:" << Client.GetPhoneNumber() << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Account No:" << Client.AccountNumber() << endl;
		cout << P_Tabs(5) << left << setw(15) << "  PIN Code:" << Client.PINCode << endl;
		cout << P_Tabs(5) << left << setw(15) << "  Balance:" << fixed << setprecision(2) << "$" << Client.AccountBalance << endl;
		cout << P_Tabs(5) << "===================================\n";
		P_SetColor(10);
	}

	static string ReadAccountNumber(const string& Message) 
	{
		cout << Message << endl;
		return InputValidate::ReadString();
	}

	static bool EnsureClientExists(string& AccountNumber)
	{
		short attempts = 2;
		while (!BankClient::IsClientExist(AccountNumber) && attempts > 0)
		{
			cout << "\nAccount Number [" << AccountNumber << "] not found.";
			cout << "\nAttempts left: " << attempts << "\n";
			cout << "Enter another Account Number or type 'exit' to cancel: ";

			AccountNumber = InputValidate::ReadString();
			attempts--;

			if (AccountNumber == "exit")
			{
				cout << "\nOperation cancelled by user.\n";
				return false;
			}

			if (attempts == 0)
			{
				cout << "\nMaximum attempts reached! Returning to main menu.\n";
				return false;
			}
		}
		return true;
	}

	static void CheckClient( BankClient& Client)
	{
		if (Client.IsEmpty())
		{
			cout << P_Tabs(3) << "Client was not found.\n";
		}
		else
		{
			
			PrintClientInfo(Client); 
		}
	}

public:

	static void FindClient()
	{
		if (!P_CheckAccess(User::permissions::FindClient))
		{
			return;
		}
		string AccountNumber = ReadAccountNumber("Please Enter Account Number:");

		if (!EnsureClientExists(AccountNumber))
			return;

		BankClient Client = BankClient::Find(AccountNumber);
		CheckClient(Client);
	}
};
