#pragma once


//Business Logic Layer

#include<iostream>
#include"User.h"

using namespace std;


class AuthService
{
public:

	static User Login(const string& username, const string& password) 
	{
		return User::Find(username, password);
	}
};

