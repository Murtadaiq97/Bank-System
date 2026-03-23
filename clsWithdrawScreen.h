#pragma once

#include <iostream>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
#include <iomanip>

class clsWithdrawScreen :protected clsScreen
{
private:
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\n\tCleint Card";
		cout << "\n__________________________";
		cout << "\nFirst Name :" << Client.FirstName;
		cout << "\nLast Name  :" << Client.LastName;
		cout << "\nFull Name  :" << Client.FullName();
		cout << "\nEmail      :" << Client.Email;
		cout << "\nPhone      :" << Client.Phone;
		cout << "\nAccount    :" << Client.AccountNumber();
		cout << "\nPassword   :" << Client.PinCode;
		cout << "\nBalance    :" << Client.AccountBalance;
		cout << "\n__________________________";
	}

	static string _ReadAccountNumber()
	{
		string accountNumber = "";
		cout << "\nEnter Account number : ";
		accountNumber = clsInputValidate::ReadString();

		return accountNumber;
	}

public:
	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t   Withdraw Screen.");
		string accountNumber = _ReadAccountNumber();
		while (!clsBankClient::IsClientExists(accountNumber))
		{
			accountNumber = _ReadAccountNumber();
		}
		clsBankClient Client = clsBankClient::FindClient(accountNumber);
		_PrintClient(Client);

		cout << "\nEnter withdraw amount?";
		float Amount = clsInputValidate::ReadFloatNumber();

		char Answer = 'y';
		cout << "Ayr you sure you want to withdraw amount? ";
		cin >> Answer;
		
		if (tolower(Answer) == 'y')
		{
			if (Client.Withdraw(Amount))
			{
				cout << "\nWithdraw amount successfully.";
				cout << "\nThe total balance is " << Client.GetAccountBalance() << endl;

			}

			else
			{
				cout << "\nConnot withdraw amount because : ";
				cout << "\nRequested Amount : " << Amount;
				cout << "\nCurrent balance  : " << Client.GetAccountBalance() << endl;

			}
		}
		

		
	}
};



