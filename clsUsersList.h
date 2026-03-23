#pragma once
#include "clsBankClients.h"
#include <iomanip>
#include "clsScreen.h"
#include "clsUsers.h"


class clsUsersList : protected clsScreen
{

private:

	static void PrintUsersRecordLine(clsUsers Users)
	{
		cout << setw(8) << left << "";

		cout << "|" << left << setw(15) << Users.UserName;
		cout << "|" << left << setw(20) << Users.FullName();
		cout << "|" << left << setw(20) << Users.Email;
		cout << "|" << left << setw(12) << Users.Phone;
		cout << "|" << left << setw(10) << Users.Password;
		cout << "|" << left << setw(12) << to_string(Users.Permissions);
	}

public:

	static void ShowUsersList()
	{
		vector <clsUsers> vUsers = clsUsers::GetUserList();

		string Title = "\t\tUsers List Screen.";
		string SubTitle = "\t\t   (" + to_string(vUsers.size()) + ") User(s). ";

		_DrawScreenHeader(Title, SubTitle);

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		cout << setw(8) << left << "";
		cout << "|" << left << setw(15) << "User Name";
		cout << "|" << left << setw(20) << "Full Name";
		cout << "|" << left << setw(20) << "Email";
		cout << "|" << left << setw(12) << "Phone";
		cout << "|" << left << setw(10) << "Password";
		cout << "|" << left << setw(12) << "Permissions";

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		if (vUsers.size() == 0)
			cout << "No Users available in the system." << endl;

		else
		{
			for (clsUsers C : vUsers)
			{
				PrintUsersRecordLine(C);

				cout << endl;
			}
		}

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;
	}
};

