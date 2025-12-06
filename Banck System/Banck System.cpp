#include<iostream>
#include"LoginScreen.h"
#include"AddNewUserScreen.h"


using namespace std;


int main()
{
	while (true)
	{
		if (!LoginScreen::ShowLoginScreen())
		{
			break;
		}

	}
	
	//Loan Management System >>>>> : حساب الفائدة (APR/AIR/EIR). جدول السداد (Amortization Schedule).
	// لفواتير (Bills & Payments): خدمة دفع فواتير (كهرباء، ماء، اتصالات). حفظ سجل الدفع.
	
	return 0; 
}
