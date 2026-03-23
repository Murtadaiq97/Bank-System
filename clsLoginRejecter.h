#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsString.h"
#include "clsUsers.h"
#include "clsGlobal.h"
#include <iomanip>

class clsLoginRejecter : protected clsScreen
{


private:

	static void PrintUsersRecordLine(clsUsers::stLoginRegisterRecord LoingRecord)
	{
		cout << setw(8) << left << "";

		cout << "|" << left << setw(30) << LoingRecord.DateTime;
		cout << "|" << left << setw(15) << LoingRecord.UserName;
		cout << "|" << left << setw(10) << LoingRecord.Password;
		cout << "|" << left << setw(12) << LoingRecord.Permissions;
	}

public:

	static void ShowLoginRegisterList()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enLoginRegister))
		{
			return;
		}
		vector <clsUsers::stLoginRegisterRecord> vLoginRegisterRecord = clsUsers::GetLoginRigisterRecord();

		string Title = "\t\tLogin Register List Screen.";
		string SubTitle = "\t\t   (" + to_string(vLoginRegisterRecord.size()) + ") User(s). ";

		_DrawScreenHeader(Title, SubTitle);

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		cout << setw(8) << left << "";
		cout << "|" << left << setw(30) << "Date Time";
		cout << "|" << left << setw(15) << "User Name";
		cout << "|" << left << setw(10) << "Password";
		cout << "|" << left << setw(12) << "Permissions";

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		if (vLoginRegisterRecord.size() == 0)
			cout << "No Register available in the system." << endl;

		else
		{
			for (clsUsers::stLoginRegisterRecord C : vLoginRegisterRecord)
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

