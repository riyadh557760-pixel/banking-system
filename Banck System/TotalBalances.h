#pragma once

#include<iostream>
#include"HeadScreen.h"
#include"BankClient.h"
#include"InputValidate.h"
#include"BeehiveOfCoudes.h"

using namespace std;

class TotalBalances : protected HeadScreen
{

private:
   static void PrintClientRecordBalanceLine(BankClient Client)
   {
        cout << P_Tabs(2) << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(40) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.AccountBalance << endl;
   }

public:

    static void ShowTotalBalances()
    {
       
        vector<BankClient> vClients = BankClient::R_GetClientsList();

        cout << endl;
        cout << P_Tabs(5) << "Balances List (" << vClients.size() << ") Client(s).\n";
        cout << P_Tabs(1) << string(88, '-') << "\n";

        
        cout << P_Tabs(2) << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Balance\n";

        cout << P_Tabs(1) << string(88, '-') << "\n";
        
        double TotalBalances = BankClient::TotalBalances();

        if (vClients.empty())
        {
            cout << P_Tabs(3) << "No Clients Available In the System!" << endl;
        }
        else
        {
           
            for (BankClient& Client : vClients)
            {
                PrintClientRecordBalanceLine(Client);
            }
        }
        
        cout << P_Tabs(1) << string(88, '-') << "\n";

        cout << P_Tabs(3) << "Total Balances = " << fixed << setprecision(2) << TotalBalances << endl;
        cout << P_Tabs(3) << "  (" << BeehiveOfCoudes::NumberToText(TotalBalances) << ")";
    }

};

