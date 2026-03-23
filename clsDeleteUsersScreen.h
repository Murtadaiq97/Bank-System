#pragma once
#include "clsScreen.h"
#include "clsUsers.h"
#include "clsInputValidate.h"

class clsDeleteUsersScreen : protected clsScreen
{
private:

	static void _PrintUser(clsUsers Users)
	{
		cout << "\n\tCleint Card";
		cout << "\n__________________________";
		cout << "\nFirst Name  :" << Users.FirstName;
		cout << "\nLast Name   :" << Users.LastName;
		cout << "\nFull Name   :" << Users.FullName();
		cout << "\nEmail       :" << Users.Email;
		cout << "\nPhone       :" << Users.Phone;
		cout << "\nUser Name   :" << Users.UserName;
		cout << "\nPassword    :" << Users.Password;
		cout << "\nPermissions :" << Users.Permissions;
		cout << "\n__________________________";
	}

public:

	static void ShowDeleteUsersScreen()
	{
		_DrawScreenHeader("\tDelete User Screen");

		cout << "\nEnter User Name : ";
		string UserName = clsInputValidate::ReadString();

		while (!clsUsers::IsUserExists(UserName))
		{
			cout << "\nnot User Name with account number [" << UserName << "] , Enter another One" << endl;
			UserName = clsInputValidate::ReadString();

		}

		clsUsers DeleteUser = clsUsers::Find(UserName);
		_PrintUser(DeleteUser);

		char Answer = 'y';
		cout << "\nAre you sure you want to delete this user? [y/n]?";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (DeleteUser.Delete())
			{
				cout << "\nUser Deleted Successfully." << endl;
				_PrintUser(DeleteUser);
			}
			else
			{
				cout << "Not User Delete.";
			}
		}

	}


};


