#pragma once

#include <iostream>
#include <iomanip>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsScreen.h"

class clsDepositScreen :protected clsScreen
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
	static void ShowDepositScreen()
	{
		_DrawScreenHeader("\t   Deposit Screen.");
		string accountNumber = _ReadAccountNumber();
		while (!clsBankClient::IsClientExists(accountNumber))
		{
			accountNumber = _ReadAccountNumber();
		}
		clsBankClient Client = clsBankClient::FindClient(accountNumber);
		_PrintClient(Client);

		float Amount = 0;
		cout << "\nEnter deposit amount?";
		cin >> Amount;

		char Answer = 'y';
		cout << "\nAre you sure you want to deposit? [y/n]?";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			Client.Deposit(Amount);
			cout << "\n The balance client is " << fixed << setprecision(2) << Client.GetAccountBalance() << endl;
		}

		else
		{
			cout << "Operation was cancelled. " << endl;
		}
	}
};

