#pragma once

#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include"Person.h"
#include"clsString.h"
#include"Histocode.h"
#include"BeehiveOfCoudes.h"

using namespace std;

class BankClient : public Person
{
private:

	static const string R_TransferLogFile;
	static const string  R_Seperator;

	enum Mode
	{
		EmptyMode = 0 ,
		UpdateMode = 1,
		AddNewClient = 2 

	};

	Mode R_Mode;
	string R_AccountNumber;
	string R_PINCode;
	float R_AccountBalance;
	bool R_IsHear = false;

	static BankClient  R_ConvertLineClientToObject(string Line, string Seperator = "#//#")
	{
		vector<string> clientdata;

		clientdata = clsString::Split(Line , Seperator); 
		//إضافه تحقق
		return BankClient(Mode::UpdateMode, clientdata[0], clientdata[1], clientdata[2], clientdata[3],
			clientdata[4], clientdata[5], stod(clientdata[6]));
	}

	static BankClient R_GetEmptyClientOpject()
	{
		return BankClient(Mode::EmptyMode, "", "", "", "", "", "", 0);
	}


	static BankClient* R_GetNullClientPointer()
	{
		return nullptr;
	}

	static string R_ConverDateFromObjectToLine(BankClient client ,const string Seperator = "#//#")   
	{
		return client.FirstName + Seperator + client.LastName + Seperator + client.Email + Seperator +
			client.PhoneNumber + Seperator + client.AccountNumber() + Seperator + client.PINCode + Seperator +
			to_string(client.AccountBalance);
    }

	static vector<BankClient> R_LodeClientDataFromfile()
	{
		vector<BankClient> vclient;
		fstream File;

		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				BankClient client = R_ConvertLineClientToObject(Line);

				vclient.push_back(client);  
			}
			File.close(); 
		}
		return vclient; 
	}

	static void R_SaveClientDataToFile(vector<BankClient> Client)
	{
		fstream  File;
		File.open("Clients.txt", ios::out);

		string DataLine;
		if (File.is_open())
		{

			for (BankClient &client : Client)
			{
				if (client.IsHear() == false)
				{
					DataLine = R_ConverDateFromObjectToLine(client); 
					/*if (DataLine.empty())
					{
						cout << "\nIs Empty.\n";
						exit(0);
					}*/
					File << DataLine << endl; 
				} 
			}
			File.close(); 
		}
	}

	void R_Update()
	{
		vector<BankClient> vclient;
		vclient = R_LodeClientDataFromfile();

		for (BankClient& client : vclient)
		{
			if (client.AccountNumber() == AccountNumber())
			{
				client = *this;
				break; 
			}
				 
		}
		R_SaveClientDataToFile(vclient); 
	}

	static void R_AddDataNewClientToFile(string	 NewClient) 
	{
		fstream File;
		File.open("Clients.txt", ios::out | ios::app);

		if (File.is_open())
		{
			
			File << NewClient << endl; 
			File.close();   
		}
	}

	 void R_AddClient()
	 {
		R_AddDataNewClientToFile(R_ConverDateFromObjectToLine(*this)); 
	 }


	  string R_PrepareTransferLogRecord(double amount,BankClient  destinationClient , string username)
	 {
		  return (Histocode::Now() + R_Seperator + AccountNumber() + R_Seperator +
			  destinationClient.AccountNumber() + R_Seperator
			  + to_string(amount) + R_Seperator + to_string(AccountBalance) + R_Seperator +
			  to_string(destinationClient.AccountBalance) + R_Seperator
			  + username);
	 }

	  void R_RegisterTransferLog(double amount, BankClient  destinationClient, string username)
	  {
		  string   Record = R_PrepareTransferLogRecord(amount, destinationClient, username);

		  fstream File;

		  File.open(R_TransferLogFile, ios::out | ios::app);

		  if (File.is_open())
		  {
			  File << Record << endl;
			  File.close(); 
		  }
	  }



	  /*struct TransfersLogRecord
	  {
		  string DateTime;
		  string AcountNumberFrom;
		  string AcountNumberTo;
		  double Amount;
		  double BalanceFromAfter;
		  double BalanceToAfter;
		  string UserName;
	  };


	  static TransfersLogRecord R_ConvertTransfersLogRecordToLine(string Line)
	  {
		  TransfersLogRecord RecordData;
		  vector<string> LineData;

		  LineData = clsString::Split(Line, R_Seperator);

		  RecordData.DateTime = LineData[0];
		  RecordData.AcountNumberFrom = LineData[1];
		  RecordData.AcountNumberTo = LineData[2];
		  RecordData.Amount = stod(LineData[3]);
		  RecordData.BalanceFromAfter = stod(LineData[4]);
		  RecordData.BalanceToAfter = stod(LineData[5]);
		  RecordData.UserName = LineData[6];

		  return RecordData;
	  }
	*/


	 
public:

	struct TransfersLogRecord
	{
		string DateTime;
		string AcountNumberFrom;
		string AcountNumberTo;
		double Amount;
		double BalanceFromAfter;
		double BalanceToAfter;
		string UserName;

		TransfersLogRecord(const vector<string>& LineData)
			: DateTime(LineData[0]),
			AcountNumberFrom(LineData[1]),
			AcountNumberTo(LineData[2]),
			Amount(stod(LineData[3])),
			BalanceFromAfter(stod(LineData[4])),
			BalanceToAfter(stod(LineData[5])),
			UserName(LineData[6])
		{}
	};

	static TransfersLogRecord R_ConvertTransfersLogRecordToLine(const string& Line)
	{
		return TransfersLogRecord(clsString::Split(Line, R_Seperator));
	}

	
	BankClient(Mode mode, string firstname, string lastname, string email, string phone, string AccountNumber,
		string PINCode, float AccountBalance) :
		Person(firstname, lastname, email, phone) 
	{
		R_Mode = mode;
		R_PINCode = PINCode;
		R_AccountNumber = AccountNumber;
		R_AccountBalance = AccountBalance;
	}

	bool IsEmpty()
	{
		return (Mode::EmptyMode == R_Mode);
	}

	string AccountNumber()
	{
		return R_AccountNumber;
	}

	bool IsHear()
	{
		return R_IsHear;
	}

	void setPinCode(string pincode)
	{
		R_PINCode = pincode;
	}

	string GetPinCode()
	{
		return R_PINCode;
	}

	__declspec(property(get = GetPinCode, put = setPinCode)) string PINCode;



	void setAccountBalance(float accountbalance)
	{
		R_AccountBalance = accountbalance;
	}

	float GetAccountBalance()
	{
		return R_AccountBalance; 
	}

	__declspec(property(get = GetAccountBalance, put = setAccountBalance)) float AccountBalance;



	void PrintClientInfo() 
	{
		cout << "\n\n================================\n";
		cout << "       Client Card Information   \n";
		cout << "================================\n";
		cout << "First Name  : " << FirstName << endl; 
		cout << "Last Name   : " << LastName << endl; 
		cout << "Full Name   : " << FullName() << endl;
		cout << "Email       : " << GetEmail() << endl;
		cout << "Phone       : " << GetPhoneNumber() << endl;
		cout << "Account No  : " << R_AccountNumber << endl;
		cout << "PIN Code    : " << R_PINCode << endl;
		cout << fixed << setprecision(2); 
		cout << "Balance     : $" << R_AccountBalance << endl;
		cout << "================================\n";
	}

	static BankClient Find(string AccountNumber)  
	{
		fstream File;
		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				BankClient Client = R_ConvertLineClientToObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					File.close();
					return Client;
				}
			}
			File.close();
		}
		return R_GetEmptyClientOpject();
	}

	static BankClient Find(string AccountNumber , string PinCode)
	{
		fstream File;
		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				BankClient Client = R_ConvertLineClientToObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PINCode == PinCode) 
				{
					File.close();
					return Client;
				}
			}
			File.close(); 
		}
		return R_GetEmptyClientOpject();   
	}

	static BankClient* FindPointer(const string& AccountNumber, const string& PinCode)
	{
		fstream File("Clients.txt", ios::in);
		if (!File.is_open()) return R_GetNullClientPointer();

		string Line;
		while (getline(File, Line))
		{
			BankClient Client = R_ConvertLineClientToObject(Line);
			if (Client.AccountNumber() == AccountNumber && Client.GetPinCode() == PinCode) 
			{
				File.close();
				return new BankClient(Client); // إرجاع مؤشر إلى كائن العميل
			}
		}
		File.close();
		return R_GetNullClientPointer();
	}

	static bool IsClientExist(string AccountNumber)
	{
		BankClient Client = BankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	static BankClient R_GetNewClientObject(string NewAccountNumber)
	{
		return BankClient(Mode::AddNewClient, "", "", "", "", NewAccountNumber, "", 0);
	}

	enum SaveResult
	{
		FileEmptyObject = 0,
		Succeeded = 1,
		FaildAccountNumberExists = 2
	};

	SaveResult Save()
	{
		switch (R_Mode)
		{
		case Mode::EmptyMode:
		{
			return SaveResult::FileEmptyObject;
		}
		case Mode::UpdateMode:
		{
			R_Update();
			return SaveResult::Succeeded;
		}
		case  Mode::AddNewClient:
		{
			   if (IsClientExist(R_AccountNumber))
			   {
			     	return SaveResult::FaildAccountNumberExists;
			   }
			    else
			    {
			    	R_AddClient();

					R_Mode = Mode::UpdateMode; 
				    return SaveResult::Succeeded;
			    }
		}
		}
	}

	bool Delete()
	{
		bool toDelete = false;
		vector<BankClient> vClient;
		vClient = R_LodeClientDataFromfile();

		for (BankClient& Client : vClient)
		{
			if (Client.AccountNumber() == R_AccountNumber)
			{
				Client.R_IsHear = true;
				toDelete = true;
				break;
			}
		}

		if (toDelete)
		{
			R_SaveClientDataToFile(vClient); 
			*this = R_GetEmptyClientOpject(); 
		}
	
			return toDelete;   
	}

	static vector<BankClient>  R_GetClientsList() 
	{
		return R_LodeClientDataFromfile();
	}

	static float TotalBalances() 
	{
		float TotalBalance = 0.0f;
		vector<BankClient> Clients = R_LodeClientDataFromfile();

		if (Clients.empty())
			return 0.0f;

		for (BankClient& client : Clients)
		{
			TotalBalance += client.AccountBalance; 
		}
		return TotalBalance; 
	}

	 void Deposit(double amount)
	{
		R_AccountBalance += amount; 
		Save(); 
	}

	 void Withdraw(double amount) 
	 {
			 R_AccountBalance -= amount; 
			 Save(); 
	 }

	 void Transfer(double amount , BankClient & destinationClient,string username)
	 {
		 Withdraw(amount);
		 destinationClient.Deposit(amount);
		 R_RegisterTransferLog(amount, destinationClient, username);
	 }

	 static vector< TransfersLogRecord> GetTransfersLogRecord()
	 {
		 vector< TransfersLogRecord>  TransfersLogRecordData;
		
		 fstream File;
		 File.open(R_TransferLogFile, ios::in);

		 if (File.is_open())
		 {
			 string Line;

			 while (getline(File, Line))
			 {
				 TransfersLogRecordData.push_back(R_ConvertTransfersLogRecordToLine(Line)); 
			 }
			 File.close();
		 }
		 return TransfersLogRecordData; 
	 }
};

const string BankClient::R_TransferLogFile = "TransferLog.txt"; 
const string  BankClient::R_Seperator = "#//#";