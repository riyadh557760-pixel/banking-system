#pragma once

#include<iostream>
#include<string>
#include <windows.h>  
#include<iomanip>
#include <chrono>
#include <thread>
#include"GloblFile.h"
#include"User.h"
#include"Histocode.h";

using namespace std;

class HeadScreen
{
protected:

	static void PrintKeyValue(const string& key, const string& value)
	{
		cout << P_Tabs(4) << key << " : " << value << endl;
	}

	static void P_SetColor(int color)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
	}

	static string P_Tabs(short Number) 
	{
		string Tab;
		for (short T = 1; T <= Number; T++)
		{
			Tab += "\t";
		}
		return Tab; 
	} 

	static void P_ScreenHeder(string Title , string SubTitle = " ")
	{
		system("cls");
		P_SetColor(15);
		cout << P_Tabs(4) << "-----------------------------------------------------------\n";
		cout << P_Tabs(7) << Title << endl;
		if (SubTitle != " ") 
			cout << P_Tabs(5) << SubTitle << endl;  
		cout << P_Tabs(4) << "-----------------------------------------------------------\n"; 
		cout << P_Tabs(4) << "User: " << CurrentUser.UserName << endl; 
		cout << P_Tabs(4) << "Date: " << Histocode::DateToString(Histocode()); 
		cout << "\n\n";

	}

	static void P_ShowCountdown(short seconds, const string& messagePrefix, short tabs = 4) 
	{
		cout << "\n";
		P_SetColor(8); 
		for (int i = seconds; i >= 0; --i) 
		{
			cout << P_Tabs(tabs) << messagePrefix << i << "s ...\r"; 
			cout.flush();
			this_thread::sleep_for(chrono::seconds(1));
		}
		cout << "\n\n\n";
	}
	
	static bool P_CheckAccess(User::permissions required)
	{
		if (CurrentUser.CheckAccessPermissions(required))
			return true;

		P_SetColor(12);
			cout << P_Tabs(4) << string(52, '=') << endl;
			cout << P_Tabs(4) << "Access Denied: You do not have the required permissions. \n";
			cout << P_Tabs(4) << string(52, '=') << endl;
			return false;
	}

};

