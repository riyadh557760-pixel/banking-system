#pragma once

#include<iostream>
#include <thread>
#include <chrono>
#include"Person.h"
#include"HeadScreen.h"
#include"BankClient.h"
#include"InputValidate.h"

using namespace std;

class DeleteClients : protected HeadScreen 
{

private:

	   // R_PrintFunction...

	static string ReadAccountNumber(const string Massge)  
	{
		string AccountNumber = "";
		cout << Massge << endl;
		AccountNumber = InputValidate::ReadString();
		return AccountNumber;
	}

   static bool CheckAccountNumber(string& AccountNumber)
   {
	   short attempts = 3;

	   while (!BankClient::IsClientExist(AccountNumber) && attempts > 0)
	   {
		   cout << "\n Account Number [" << AccountNumber << "] does NOT exist.";
		   cout << "\nAttempts left: " << attempts << "\n";

		   cout << "Enter another Account Number Or ( type '0' to cancel): ";
		   AccountNumber = InputValidate::ReadString();

		   if (AccountNumber == "0")
		   {
			   cout << "\n Operation cancelled by user.\n";
			   return false;
		   }

		   attempts--;
		   if (attempts == 0)
		   {
			   cout << "\n Maximum attempts reached! Returning to main menu in 3s...\n";
			   this_thread::sleep_for(chrono::seconds(3));
			   return false;
		   }
	   }

	   return true; // الحساب موجود
   }

   static void OperationDelete(BankClient Client)
	{

		char Answer;
		cout << "Are you sure want to delete this client, (y/n)?. ";
		cin >> Answer;

		

		//toUper....

		while (Answer != 'Y' && Answer != 'N') 
		{
			cout << "\nError, Pleas Enter Correct Answer between (Y/N). ";
			cin.clear(); 
			//cin.ignore(numeric_limits<streamsize>::max(), '\n'); // البحث عن حل
			cin >> Answer; 
		}

		if (Answer == 'N')
		{
			cout << "\nOperation cancelled by user.\n"; 
			return;
		}
			

		if (Answer == 'Y')
		{
			if (Client.Delete())
			{
				cout << "Client Delete Successfully.\n";
				Client.PrintClientInfo();
			}
			else
				cout << "Error Client Was not Deleted.\n";
		}


	}

public:
	  
	  static void DeleteClient() 
	  {
		  if (!P_CheckAccess(User::permissions::DeleteClient))
		  {
			  return;
		  }
		  P_ScreenHeder("Delete Client Screen.");

		  string AccountNumber = ReadAccountNumber("Pleas Enter Account Number."); 

		  if (!CheckAccountNumber(AccountNumber)) 
			  return;

		  BankClient Client = BankClient::Find(AccountNumber); 
		  Client.PrintClientInfo(); 
		   
		  OperationDelete(Client); 
	  }
};

