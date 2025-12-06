#pragma once

#include<iostream>

#include <chrono>
#include <thread>

#include"Person.h"
#include"HeadScreen.h"
#include"BankClient.h"
#include"InputValidate.h"	

using namespace std;
class AddNewClient : protected HeadScreen
{

private:

  static string ReadAccountNumber(const string &Massge)
	{
		string AccountNumber = "";
		cout << Massge << endl;
		AccountNumber = InputValidate::ReadString();
		return AccountNumber;
	}

  static void CheckAccountNumber(string& AccountNumber)
	{
		short attempts = 2;
		while (BankClient::IsClientExist(AccountNumber) && attempts > 0)
		{
			cout << "\n Account Number [" << AccountNumber << "] Is Exist.";
			cout << "\nAttempts left: " << attempts << "\n";

			cout << "Enter another Account Number Or ( type 'exit' to cancel): ";
			AccountNumber = InputValidate::ReadString();


			if (AccountNumber == "exit")
			{
				cout << "\n Operation cancelled by user.\n";
				return;
			}

			attempts--;
			if (attempts == 0)
			{
				cout << "\n Maximum attempts reached! Returning to main menu in 3s.\n"; 
				this_thread::sleep_for(chrono::seconds(3)); //???
		
			}
		}
  }

  static void ReadClientInformation(BankClient& Client)
	{

		cout << "\nEnter First name. ";
		Client.FirstName = InputValidate::ReadString();

		cout << "\nEnter Last name. ";
		Client.LastName = InputValidate::ReadString();

		cout << "\nEnter Email.";
		Client.Email = InputValidate::ReadString();

		cout << "\nEnter phone Number. ";
		Client.PhoneNumber = InputValidate::ReadString();

		cout << "\nEnter PIN code. ";
		Client.PINCode = InputValidate::ReadString();

		cout << "\nEnter Balance. ";
		Client.AccountBalance = InputValidate::ReadFloatNumber();
	}

  static void SaveAndPrintResult(BankClient Client)
	{
		BankClient::SaveResult  SaveResult;
		SaveResult = Client.Save();

		switch (SaveResult)
		{
		case BankClient::SaveResult::Succeeded:
		{
			cout << "\nAccount updated succeessfully.";
			Client.PrintClientInfo();
			break;
		}
		case BankClient::SaveResult::FileEmptyObject:
		{
			cout << "\nError account was not saved because it's Empty.";
			break;
		}
		case BankClient::SaveResult::FaildAccountNumberExists:
		{
			cout << "Account Number Aready Used.";
			break;
		}
		}

   }


public:

	static void AddNewClint()
	{
		if (!P_CheckAccess(User::permissions::AddNewClient))
		{
			return;
		}
		P_ScreenHeder("Add New Client Screen");
		string AccountNumber = ReadAccountNumber("Pleas Enter Account Number.");

		CheckAccountNumber(AccountNumber);

		BankClient NewClient = BankClient::R_GetNewClientObject(AccountNumber);
		// Account Number ???? ??? ???? ????
		ReadClientInformation(NewClient);

		SaveAndPrintResult(NewClient);
	}
};

