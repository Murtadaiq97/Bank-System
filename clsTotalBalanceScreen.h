#pragma once

#include <iostream>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
#include <iomanip>
#include "clsUtil.h"

class clsTotalBalanceScreen : protected clsScreen
{
private:

	static void _PrintTotalBalanceCard(clsBankClient ClientList)
	{
		cout << setw(27) << left << "";
		cout << "|" << left << setw(15) << ClientList.AccountNumber();
		cout << "|" << left << setw(40) << ClientList.FullName();
		cout << "|" << left << setw(12) << ClientList.AccountBalance;
	}

public:

	static void ShowTotalBalanceScreen()
	{
		vector <clsBankClient> BankClients = clsBankClient::GetClientsList();

		string Title = "\tTotal Balance Screen .";
		string SubTitle = "\t   (" + to_string(BankClients.size()) + ") Client(s).";
		_DrawScreenHeader(Title, SubTitle);

		cout << "\n" << setw(25) << left << "" << " =================================";
		cout << "===================================\n" << endl;

		cout << setw(27) << left << "";
		cout << "|" << left << setw(15) << "Account";
		cout << "|" << left << setw(40) << "Full Name";
		cout << "|" << left << setw(12) << "Balance";

		cout << "\n" << setw(25) << left << "" << " =================================";
		cout << "===================================\n" << endl;

		double TotalBalance = clsBankClient::GetTotalBalances();

		if (BankClients.size() == 0)
			cout << "No clients available in the system." << endl;

		else
		{
			for (clsBankClient C : BankClients)
			{
				_PrintTotalBalanceCard(C);
				cout << endl;
			}
		}
		cout << "\n" << setw(25) << left << "" << " =================================";
		cout << "===================================\n" << endl;

		cout << "\n\t\t\t\t\tThe Total Balance is : " << TotalBalance << endl;

		cout << "\n\t\t\t\t\t( " << clsUtil::NumberToText(TotalBalance) << ")." << endl;

	}
};

