#pragma once

#include<iostream>
#include"BankClient.h"
#include"HeadScreen.h" 
#include"InputValidate.h"
#include"BeehiveOfCoudes.h"
#include <locale>
#include <sstream> 

class TotalBalanceScreen : protected HeadScreen 
{

    static void R_PrintFiled()
    {
        cout << "\n" << P_Tabs(2) << string(88, '-') << "\n";
        cout << P_Tabs(2) << "| " << left << setw(15) << "Account Number"; 
        cout << "| " << left << setw(40) << "Client Name"; 
        cout << "| " << left << setw(10) << "Balance\n"; 
        cout << P_Tabs(2) << string(88, '-') << "\n"; 

    }

    static void R_PrintClientRecordLine(BankClient& Client)
    {
        cout  << P_Tabs(2) << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(40) << left << Client.FullName();
        cout << "| " << setw(10) << right << fixed << setprecision(2) << FormatNumber(Client.AccountBalance) << "\n";
    }

    static void R_PrintClientsList(vector<BankClient>& Clients)
    {
        if (Clients.empty())
        {
            cout << P_Tabs(3) << "No Clients Available In the System!" << endl;
        }
        else
        {
            for (BankClient& Client : Clients)
            {
                R_PrintClientRecordLine(Client);
            }
        }
        cout << P_Tabs(2) << string(88, '-') << "\n";  
    }

  static  string FormatNumber(double value) 
    {
        stringstream ss;
        ss.imbue(locale("")); // يستخدم الفاصلة المحلية كفاصل للألاف
        ss << fixed << setprecision(2) << value;
        return ss.str();
    }

  static void R_PrintTotalBalance(double TotalBalances) 
  {

      cout << P_Tabs(4) << "  Total Balances = " << fixed << setprecision(2)
          << FormatNumber(TotalBalances) << endl;
      cout << P_Tabs(3) << "  (" << BeehiveOfCoudes::NumberToText(TotalBalances) << ")";
  }

public :


    static void ShowTotalBalanceScreen()
    {

        vector<BankClient> Clients = BankClient::R_GetClientsList();
        double TotalBalances = BankClient::TotalBalances(); 

        P_ScreenHeder("Balance List Screen", P_Tabs(2) + "  (" + to_string(Clients.size()) + ") Clients");
       
        R_PrintFiled();

        R_PrintClientsList(Clients);

        R_PrintTotalBalance(TotalBalances);
    }
};

