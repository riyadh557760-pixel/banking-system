#pragma once

#include<iostream>
#include"HeadScreen.h"
#include"Person.h"
#include"BankClient.h"
#include"InputValidate.h"	

using namespace std;

class UpdateClient : protected HeadScreen
{

private:

	static string ReadAccountNumber(const string Massge)
	{
		string AccountNumber = "";
		cout << Massge << endl;
		AccountNumber = InputValidate::ReadString();
		return AccountNumber;
	}

	static void CheckClientIsExist(string& AccountNumber)
	{
		short attempts = 2;
		while (!BankClient::IsClientExist(AccountNumber) && attempts > 0)
		{
			cout << "\n Account Number [" << AccountNumber << "] not found.";
			cout << "\nAttempts left: " << attempts << "\n";

			cout << "Enter another Account Number Or ( type 'exit' to cancel): ";
			AccountNumber = InputValidate::ReadString();

			attempts--;

			if (AccountNumber == "exit")
			{
				cout << "\n Operation cancelled by user.\n";
				return;
			}

			if (attempts == 0)
				cout << "\n Maximum attempts reached! Returning to main menu.\n";
			//?????? ??? ???????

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

	static void Choices()
	{
		P_SetColor(9);
		cout << "\n-----------------------------------------------------------\n";
		cout << "\nUpdate Client Information.";
		cout << "\n-----------------------------------------------------------\n";
		cout << "\n1.Updat All";
		cout << "\n2.Update first name." << "   | 3.Updat Last name.";
		cout << "\n4.Updat Email." << "         | 5.Update Phone Number.";
		cout << "\n6.Updat PIN code." << "      | 7.Update Balance.";
		cout << "\n8.Cancel updat. ";
		cout << "\n-----------------------------------------------------------\n";
	}

	static void ModifyClientField(BankClient& Client)
	{
		//Do..while{}???
		Choices();
		short Choose = InputValidate::ReadIntNumberBetween(1, 8);

		switch (Choose)
		{
		case 1:
		{
			cout << "\nUpdate All\n";
			ReadClientInformation(Client);
			break;
		}
		case 2:
		{
			cout << "\nEnter First name. ";
			Client.FirstName = InputValidate::ReadString();
			break;
		}
		case 3:
		{
			cout << "\nEnter Last name. ";
			Client.LastName = InputValidate::ReadString();
			break;
		}
		case 4:
		{
			cout << "\nEnter Email.";
			Client.Email = InputValidate::ReadString();
			break;
		}
		case 5:
		{
			cout << "\nEnter phone Number. ";
			Client.PhoneNumber = InputValidate::ReadString();
			break;
		}
		case 6:
		{
			cout << "\nEnter PIN code. ";
			Client.PINCode = InputValidate::ReadString();
			break;
		}
		case 7:
		{
			cout << "\nEnter Balance. ";
			Client.AccountBalance = InputValidate::ReadFloatNumber();
			break;
		}
		case 8:
		{
			return; 
		}
		}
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
		}

	}

public:

   static void UpdateClients()   
   {
	   if (!P_CheckAccess(User::permissions::UpdateClient))
	   {
		   return;
	   }
	string AccountNumber = "";

	 P_ScreenHeder("Update Clients Screen");

	     AccountNumber = ReadAccountNumber("Please Enter client Account Number: ");

	         CheckClientIsExist(AccountNumber);

	             BankClient Client = BankClient::Find(AccountNumber);
	              Client.PrintClientInfo();


	   ModifyClientField(Client);


	   SaveAndPrintResult(Client); 

   }

};

