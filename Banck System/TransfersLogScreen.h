#pragma once


#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include"clsString.h"
#include"GloblFile.h"
#include"BankClient.h"
#include"Histocode.h"
#include"HeadScreen.h"

using namespace std;


class TransfersLogScreen : protected HeadScreen
{


private:

    static void R_PrintRegisterRecordLine(const BankClient::TransfersLogRecord& record)
    {
        cout << P_Tabs(1) << "| " << left << setw(20) << record.DateTime;
        cout << "| " << left << setw(15) << record.AcountNumberFrom;
        cout << "| " << left << setw(15) << record.AcountNumberTo;
        cout << "| " << right << setw(12) << fixed << setprecision(2) << record.Amount;
        cout << "| " << right << setw(15) << fixed << setprecision(2) << record.BalanceFromAfter;
        cout << "| " << right << setw(15) << fixed << setprecision(2) << record.BalanceToAfter;
        cout << "| " << left << setw(5) << record.UserName << "|\n";
    }

    static void R_PrintTitlelRecored()
    {
        cout << "\n";
        cout << P_Tabs(1) << "| " << left << setw(20) << "DateTime";
        cout << "| " << left << setw(15) << "Acc.Number From";
        cout << "| " << left << setw(15) << "Acc.Number To";
        cout << "| " << left << setw(12) << "Amount";
        cout << "| " << left << setw(15) << "Balance From";
        cout << "| " << left << setw(15) << "Balance To"; 
        cout << "| " << left << setw(5) << "User" << "|\n";

        cout << P_Tabs(1) << string(112, '-') << "\n";
    }

    static void R_RegisterList(vector<BankClient::TransfersLogRecord>& records)
    {
        cout << P_Tabs(1) << string(112, '*') << "\n";

        if (records.empty())
        {
            cout << "\n" << P_Tabs(2) << "No Record Available In the System!\n\n";
        }
        else
        {
            R_PrintTitlelRecored();

            for (const auto& record : records)
            {
                R_PrintRegisterRecordLine(record);
            }
        }
        cout << P_Tabs(1) << string(112, '*') << "\n";
    }

    static string R_Title()
    {
        return "Transfers Log List Screen";
    }


	static void R_TransfersLog()
	{
		

        vector<BankClient::TransfersLogRecord>  records = BankClient::GetTransfersLogRecord();

        string sub = "\t\t   (" + to_string(records.size()) + ") Register(s)\n";

        P_ScreenHeder(R_Title() , sub);


        R_RegisterList(records); 
	}

public:


	static void ShowTransfersLogScreen()
	{

        R_TransfersLog();
	}
};

