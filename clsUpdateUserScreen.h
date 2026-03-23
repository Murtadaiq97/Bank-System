#pragma once

#include "clsUsers.h"
#include "clsScreen.h"
#include "clsInputValidate.h"


class clsUpdateUserScreen :protected clsScreen
{

private:
	static short _ReadPermissions()
	{
		short Permissions = 0;

		char Answer = 'y';
		cout << "Are you want to give all permissions?";
		cin >> Answer;

		if (tolower(Answer) == 'y')
			return -1;


		cout << "\nAre you want give :";

		cout << "\nClients List (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enClientsLst;

		cout << "\nAdd New Client (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enAddNewClient;

		cout << "\nDelete Client (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enDeleteCleint;

		cout << "\nUpdate Client (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enUpdateClient;

		cout << "\nFind Client (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enFindClient;

		cout << "\nTransactions Menue (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enTransactionmenue;

		cout << "\nManage Usres Menue (y/n)?";
		cin >> Answer;
		if ((tolower(Answer) == 'y'))
			Permissions += clsUsers::enManageUsers;

		return Permissions;


	}

	static void _ReadUserInfo(clsUsers& User)
	{
		cout << "\nEnter First Name : " << endl;
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name : " << endl;
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email : " << endl;
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone : " << endl;
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Passward : " << endl;
		User.Password = clsInputValidate::ReadString();

		User.Permissions = _ReadPermissions();


	}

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

	static void ShowUpdateUsersScreen()
	{
		_DrawScreenHeader("\tUpdate User Screen");

		cout << "\nEnter User Name : ";
		string UserName = clsInputValidate::ReadString();

		while (!clsUsers::IsUserExists(UserName))
		{
			cout << "\nnot User Name with account number [" << UserName << "] , Enter another One" << endl;
			UserName = clsInputValidate::ReadString();

		}

		clsUsers UpdateUser = clsUsers::Find(UserName);

		char Answer = 'y';
		cout << "\nAre you sure you want to Update this user? [y/n]?";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			_ReadUserInfo(UpdateUser);

			clsUsers::enSaveResults SaveResults;
			SaveResults = UpdateUser.Save();

			switch (SaveResults)
			{
			case clsUsers::svFailedEmptyObject:
				cout << "\nSave Faild becuose Empty User.";
				break;
			case clsUsers::svSuccessded:
			{
				cout << "\n\nUser Added Successfully :-) \n";
				_PrintUser(UpdateUser);
				break;
			}

			case clsUsers::svFailedUserNameExists:
				cout << "\nSave Faild becuose account number exists.";
				break;
			}
		}
	}

};


