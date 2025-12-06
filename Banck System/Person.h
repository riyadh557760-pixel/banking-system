#pragma once

#include<iostream>
#include<string>
#include"communication.h"

using namespace std;

class Person : public communication 
{
private:

	string R_FirstName ;
	string R_LastName;
	string R_Email;
	string R_PhoneNumber;

public:

	Person(string FirstName, string LastName, string Email, string PhoneNumber)
	{
		R_FirstName  = FirstName;
		R_LastName = LastName;
		R_Email = Email;
		R_PhoneNumber = PhoneNumber;
	}

	// Setters
	void setFirstName(string firstname)
	{
		R_FirstName  = firstname;
	}
	// Getters
	string GetFirstName()
	{
		return R_FirstName ;
	}

	__declspec(property(get = GetFirstName, put = setFirstName)) string FirstName; 

	void setLastName(string lastname)
	{
		R_LastName = lastname;
	}
	string GetLastName()
	{
		return R_LastName;
	}

	__declspec(property(get = GetLastName, put = setLastName)) string LastName;

	void setEmail(string email)
	{
		R_Email = email;
	}
	string GetEmail()
	{
		return R_Email;
	}

	__declspec(property(get = GetEmail, put = setEmail)) string Email;

	void setPhoneNumber(string phonenumber)
	{
		R_PhoneNumber = phonenumber;
	}
	string GetPhoneNumber()
	{
		return R_PhoneNumber;
	}

	__declspec(property(get = GetPhoneNumber, put = setPhoneNumber)) string PhoneNumber;

	string FullName()
	{
		return R_FirstName  + " " + R_LastName;
	}


	void printPersonInfo() 
	{
		cout << "\n=================================\n";
		cout << "|        Person Details         |\n";
		cout << "=================================\n";

		cout << "Full Name:" << FullName() << endl; 
		cout << "Email:" << R_Email << endl;
		cout << "Phone Number:" << R_PhoneNumber << endl;

		cout << "=================================\n";
	}

	void  SendEmail(string title, string body) override
	{


	}

	void SendSMS(string title, string body) override
	{

	}

	void SendFax(string title, string body) override
	{

	}
};

