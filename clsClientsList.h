#pragma once
#include <iostream>
#include "clsBankClients.h"
#include "clsScreen.h"
#include <iomanip>

class clsClientScreen : protected clsScreen
{
private:

	static void PrintClientRecordLine(clsBankClient ClientList)
	{
		cout << setw(8) << left << "";

		cout << "|" << left << setw(15) << ClientList.AccountNumber();
		cout << "|" << left << setw(20) << ClientList.FullName();
		cout << "|" << left << setw(12) << ClientList.Phone;
		cout << "|" << left << setw(25) << ClientList.Email;
		cout << "|" << left << setw(10) << ClientList.PinCode;
		cout << "|" << left << setw(12) << ClientList.AccountBalance;
	}

public:

	static void ShowClientsList()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enClientsLst))
		{
			return;
		}

		vector <clsBankClient> BankClients = clsBankClient::GetClientsList();

		string Title = "\t\tClients List Screen.";
		string SubTitle = "\t\t   (" + to_string(BankClients.size()) + ") Client(s). ";

		_DrawScreenHeader(Title, SubTitle);

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		cout << setw(8) << left << "";
		cout <<"|" << left << setw(15) << "Account";
		cout <<"|" << left << setw(20) << "Client Name";
		cout <<"|" << left << setw(12) << "Phone";
		cout <<"|" << left << setw(25) << "Email";
		cout <<"|" << left << setw(10) << "Pin Code";
		cout <<"|" << left << setw(12) << "Balance";

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		if (BankClients.size() == 0)
			cout << "No clients available in the system." << endl;

		else
		{
			for (clsBankClient C : BankClients)
			{
				PrintClientRecordLine(C);

				cout << endl;
			}
		}

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;
	}
};

