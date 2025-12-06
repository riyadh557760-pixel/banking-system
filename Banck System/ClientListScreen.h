#pragma once

#include <iostream>
#include <iomanip>
#include "Person.h"
#include "HeadScreen.h"
#include "BankClient.h"
#include "InputValidate.h"

using namespace std;

class ClientListScreen : protected HeadScreen
{
private:

    static void R_PrintClientRecordLine(BankClient& Client)
    {
        cout << P_Tabs(2) << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(20) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.PhoneNumber;
        cout << "| " << setw(25) << left << Client.Email;
        cout << "| " << setw(8) << left << Client.PINCode;
        cout << "| " << setw(10) << right << fixed << setprecision(2) << Client.AccountBalance << " |\n";
    }

    static string R_Title()
    {
        return "Client List Screen";
    }

public:

    static void ShowClientList()
    {

        if (!P_CheckAccess(User::permissions::ListClient))
        {
            return;
        }
        vector<BankClient> clients = BankClient::R_GetClientsList();

        P_ScreenHeder(R_Title());

        cout << "\n\n";
        cout << P_Tabs(5) << "Client List (" << clients.size() << ") Client(s)\n";
       

        cout << P_Tabs(2) << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone Number";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(8) << "PIN";
        cout << "| " << right << setw(10) << "Balance    |" << endl;

        cout << P_Tabs(1) << string(112, '-') << "\n";

        if (clients.empty())
        {
            cout << "\n No Clients Available In the System!\n\n";
        }
        else
        {
            for (BankClient& Client : clients)
            {
                R_PrintClientRecordLine(Client);
            }
        }
        cout << P_Tabs(1) << string(112, '-') << "\n";
    }
};
