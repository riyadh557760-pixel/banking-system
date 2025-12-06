#pragma once

#include<iostream>
#include"BankClient.h"
#include"HeadScreen.h" 
#include"InputValidate.h"

using namespace std;


class WithdrawScreen : protected HeadScreen 
{

private:

	static void R_PrintClient(BankClient client)
	{

		cout << "\n\n================================\n";
		cout << "       Client Card Information   \n";
		cout << "================================\n";
		cout << "First Name  : " << client.FirstName << endl;
		cout << "Last Name   : " << client.LastName << endl;
		cout << "Full Name   : " << client.FullName() << endl;
		cout << "Email       : " << client.GetEmail() << endl;
		cout << "Phone       : " << client.GetPhoneNumber() << endl;
		cout << "Account No  : " << client.AccountNumber() << endl;
		cout << fixed << setprecision(2);
		cout << "Balance     : $" << client.AccountBalance << endl;
		cout << "================================\n";
	}

	static string  R_ReadAccountNumber()
	{
		string AccountNumber;

		//أضف التحقق من الطول

		while (true)
		{
			cout << "\nPlease enter Account Number (letters and digits only, no spaces): ";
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

			cout << "❌ Invalid input. Please use only letters and digits, no spaces.\n";
		}
	}

	static bool Confirm(string  upmessage, const string& message = "Are you sure?")
	{
		char Answer;
		cout << upmessage << "\n" << message << " (y/n): ";
		cin >> Answer;
		return (Answer == 'Y' || Answer == 'y');
	}

	static bool R_IsClientExist(string& accountnumber)
	{
		short maxAttempts = 3;
		short attempts = 0;

		while (!BankClient::IsClientExist(accountnumber) && attempts < maxAttempts)
		{
			cout << "\nClient with [" << accountnumber << "] does not exist.\n";

			attempts++;

			short remaining = maxAttempts - attempts;

			if (remaining > 0)
			{
				cout << "You have " << remaining << " attempt(s) remaining.\n";
				accountnumber = R_ReadAccountNumber();

			}
		}

		if (BankClient::IsClientExist(accountnumber))
		{
			cout << "\n✅ Client found with account number: " << accountnumber << endl;
			return true;
		}
		else
		{
			cout << "\n❌ Maximum attempts reached. Exiting...\n";
			return false;
		}
	}

	static void ConfirmWithdraw(BankClient client)
	{
		double amount = 0;

		do
		{
			cout << "\nPlease enter Withdraw amount? ";
			amount = InputValidate::ReadDblNumber();

			if (amount > client.AccountBalance || amount <= 0)
				cout << "\nThe amount must be less than or equal account balance. Try again.";
			

		} while (amount > client.AccountBalance || amount <= 0);


		if (Confirm("Confirm Withdraw transaction?"))
		{

			client.Withdraw(amount); 
			cout << "\nAmount Withdrawed Successfully.\n";
			cout << "\nNew Balance Is: " << client.AccountBalance;

		}
		else
		{
			cout << "\nOperation was cancelled.\n";
		}
	}

public:

	static void ShowWithdrowScreen()
	{

		P_ScreenHeder(" W I T H D R A W"); 

		string  accountnumber = R_ReadAccountNumber();

		if (!R_IsClientExist(accountnumber))
			return; 

		BankClient client = BankClient::Find(accountnumber); 

		R_PrintClient(client); 

		ConfirmWithdraw(client); 

	}

};

