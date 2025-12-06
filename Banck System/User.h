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


class User : public Person
{

private:

	static const string Separator;
	static const string  FileName;
	static const string LoginRegisterFile;

	enum Mode
	{
		EmptyMode = 0 ,
		UpdateMode = 1,
		AddNewMode = 2
	};

	Mode R_Mode;
	string R_UserName;
	string R_Password;
	short R_Permissions;
	bool R_MarkedForDelete = false;


	static User R_GetEmptyUserObject()
	{
		return User(Mode::EmptyMode, "", "", "", "", "", "", 0); 
	}

	static User R_ConvertLineUserToobject(string Line ) 
	{
		vector<string> UsersData;

		UsersData = clsString::Split(Line, Separator);

		//Guard Clause (Early Return) -- (nesting)
		if (UsersData.size() < 7)
			return R_GetEmptyUserObject();
		else
		return User(Mode::UpdateMode, UsersData[0], UsersData[1], UsersData[2], UsersData[3],
			UsersData[4], BeehiveOfCoudes::XORCipher(UsersData[5]), stoi(UsersData[6])); 
	}

	static vector<User> R_LoadUsersDataFromFile()
	{
		vector<User> users;
		fstream File;

		File.open(FileName, ios::in); 

		if (!File.is_open())
			return{};
		{
			string Line; 
			 
			while (getline(File, Line)) 
			{
				User user = R_ConvertLineUserToobject(Line);

				users.push_back(user);
			}
			File.close();
		}
		return users; 
	}

	static string R_ConvertDataFromObjectToLine(User user )  
	{
		return (user.FirstName + Separator + user.LastName + Separator + user.Email + Separator + user.PhoneNumber + Separator +
			user.UserName + Separator + BeehiveOfCoudes::XORCipher( user.Password )+ Separator + to_string(user.Permissions));
	}

	static void R_SaveUserDataToFile(vector<User> users)
	{
		fstream File;
		string  DataLine;
		File.open(FileName, ios::out); 

		if (!File.is_open())
			return;

		{
			for (User& user : users)
			{

				if (user.MarkedForDelete() == false)
				{
					DataLine = R_ConvertDataFromObjectToLine(user); 
					File << DataLine << endl; 
				}
					 
			}
		}
		File.close();

	}

	 void R_Update()
	{
		vector<User> users;
		users = R_LoadUsersDataFromFile();

		for (User& user : users)
		{
			if (user.UserName == UserName)
			{
				user = *this;
				break;
			}

		}

		R_SaveUserDataToFile(users);
	 }

	 static void R_AddDataNewUserToFile(string	 NewUser)
	 {
		 fstream File;

		 File.open(FileName, ios::out | ios::app);

		 if (File.is_open())
		 {
			 File << NewUser << endl;
			 File.close();
		 }
	 }

	  void R_AddUser()
	 {
		 R_AddDataNewUserToFile(R_ConvertDataFromObjectToLine(*this));
	 }

	  string R_PrepareLoginRegister()
	  {
		  return (Histocode::Now() + Separator + UserName + Separator +
			  BeehiveOfCoudes::XORCipher(Password )+ Separator + to_string(Permissions));
	  }

	  

public:

	enum permissions
	{
		/*A11 = -1 ,*/ListClient = 1, AddNewClient = 2,
		DeleteClient = 4, UpdateClient = 8, FindClient = 16,
		Tranactions = 32,
		ManageUser = 64,
		RegisrteList = 128 
	};

	struct LoginRegisrteList
	{
		string DateTime;
		string  UserNmae;
		string Password;
		short Permissions;
	};

	static  LoginRegisrteList R_ConvertLoginRegisteToLine(string Line)
	{
		LoginRegisrteList Record; 
		vector<string> RegisteLine;


		RegisteLine = clsString::Split(Line, Separator);

		Record.DateTime = RegisteLine[0];
		Record.UserNmae = RegisteLine[1];
		Record.Password = BeehiveOfCoudes::XORCipher(RegisteLine[2]); 
		Record.Permissions = stoi(RegisteLine[3]);

		return  Record;
	}

	User(Mode mode , string  firstname , string lastname , string email , string phone ,
		string username , string passwored , short permission) :
		R_Mode(mode) , R_UserName(username) , R_Password(passwored) , R_Permissions(permission),
		Person(firstname, lastname, email, phone){ }


	bool IsEmpty()
	{
		return (R_Mode == Mode::EmptyMode);
	}

	bool MarkedForDelete()
	{
		return R_MarkedForDelete;
	}


	string GetUserName() 
	{
		return R_UserName;
	}  
	void SetUserName(string  username)
	{
		R_UserName = username;
	}
	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;     


	string GetPassword()
	{
		return R_Password;
	}
	void SetPassword(string password)
	{
		R_Password = password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;


	short GetPermissions()
	{
		return R_Permissions;
	}
	void SetPermissions(short permissions)
	{
		R_Permissions = permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions)) short Permissions;



	static User Find(const string &username)
	{
		fstream File;

		File.open(FileName, ios::in);

		if (!File.is_open())
			return R_GetEmptyUserObject();
		else
		{
			string Line;
			while (getline(File, Line))
			{
				User Users = R_ConvertLineUserToobject(Line);

				if (Users.GetUserName() == username)
				{
					File.close();
					return Users;
				}

			}
		}
		File.close(); 

		return R_GetEmptyUserObject(); 
	}

	static User Find(const string &username, const string &password)
	{
		fstream File;

		File.open(FileName, ios::in);

		if (!File.is_open())
			return R_GetEmptyUserObject();

		else
		{
			string Line;
			while (getline(File, Line))
			{
				User user = R_ConvertLineUserToobject(Line);

				if (user.GetUserName() == username && user.GetPassword() == password)
				{
					File.close();
					return user;
				}
			}
		}

		File.close();
		return R_GetEmptyUserObject();
	}

	static bool IsUserExist(string username)
	{
		User user = User::Find(username);
		return (!user.IsEmpty());
	}

	static vector<User> GetUsersList() 
	{
		return R_LoadUsersDataFromFile();
	}

	static User GetNewUsertObject(string  username)
	{
		return User(Mode::AddNewMode, "", "", "", "", username, "", 0);
	}

	bool Delete()
	{
		vector<User> users;
		users = R_LoadUsersDataFromFile();

		for (User& user : users)
		{

			if (user.UserName == UserName)
			{
				user.R_MarkedForDelete = true; 
				break;
			}
		}

		R_SaveUserDataToFile(users);

		*this = R_GetEmptyUserObject();

		return true;
	}

	enum SaveResult
	{
		FileEmptyObject = 0,
		Succeeded = 1,
		FailedUserNameExists = 2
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
		case Mode::AddNewMode:
		{
			if (IsUserExist(R_UserName))
				return SaveResult::FailedUserNameExists;
			else
			{
				R_AddUser();
				R_Mode = Mode::UpdateMode;
				return SaveResult::Succeeded; 
			}
		}
		}

		return SaveResult::FileEmptyObject;
	}

	static const User& Empty() 
	{
		static const User empty = R_GetEmptyUserObject();
		return empty;
	}

	 void LoginRegister()
	{
		 string DateLine = R_PrepareLoginRegister();
		 fstream File;

		 File.open(LoginRegisterFile, ios::out | ios::app);

		 if (File.is_open())
		 {
			 File << DateLine << endl;    
			 File.close();
		 }
		 // قم بإضافة خيار إظهار جميع محاولات الدخول من الملف وتكون خاصة للمستخدم الذي لدية خميع الصالاخيات
	 }

	 static vector<LoginRegisrteList> GetLoginRegisteList()
	 {
		 vector<LoginRegisrteList> LoginRegisteListData;

		 fstream  File;
		 File.open(LoginRegisterFile, ios::in); 

		 if (File.is_open())
		 {

			 string  Line;
			 LoginRegisrteList Record;

			 while (getline(File, Line))
			 {
				 Record = R_ConvertLoginRegisteToLine(Line);

				 LoginRegisteListData.push_back(Record);
			 }
			 File.close();
		 }

		 return LoginRegisteListData;
	 }

	bool CheckAccessPermissions(permissions required)  
	{
		/*return ((this->Permissions & required) ^ required) == 0;*/

		if ((required & this->Permissions) == required) 
			return true;
		else
			return false;
	}

};

const string User::Separator = "#//#"; 
const string User::FileName = "Users.txt"; 
const string User::LoginRegisterFile = "LoginRegisterFile.txt"; 

