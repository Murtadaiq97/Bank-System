#pragma once

#include "clsScreen.h"
#include "clsUsers.h"
#include "clsInputValidate.h"

class clsFintUserScreen : protected clsScreen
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

	static void ShowFindUsersScreen()
	{
		_DrawScreenHeader("\tFind User Screen");

		cout << "\nEnter User Name : ";
		string UserName = clsInputValidate::ReadString();

		while (!clsUsers::IsUserExists(UserName))
		{
			cout << "\nnot User Name with account number [" << UserName << "] , Enter another One" << endl;
			UserName = clsInputValidate::ReadString();

		}

		clsUsers User = clsUsers::Find(UserName);

		if (!User.IsEmpty())
		{
			cout << "\nUser Found.";
		}
		else
		{
			cout << "\nUser is not Found.";
		}
		_PrintUser(User);
		

	}

};

