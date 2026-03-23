#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClients.h"
#include "clsScreen.h"


class clsTransferScreen : protected clsScreen
{
private:

	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card : " << endl;
		cout << "\n_____________________: " << endl;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n_____________________: " << endl;

	} 

	static string _ReadAccountNumber(string AccountNumber = "")
	{
		
		string AccNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExists(AccNumber) || AccNumber == AccountNumber)
		{
			cout << "\nClient With account aumber [" << AccNumber << "] Does not Exists.";
			cout << "\nEnter another one";
			AccNumber = clsInputValidate::ReadString();
		}

		return AccNumber;
	}

	static double _ReadAmount(clsBankClient Client)
	{
		double Amount = clsInputValidate::ReadDoublNumber();

		while (Client.AccountBalance < Amount)
		{
		    cout << "\nAccount  Exceeds availble balance, enter another one ?";
		    Amount = clsInputValidate::ReadDoublNumber();

		}
		return Amount;
	}

public:

	static void TransferScreen()
	{
		

		cout << "\nEnter account number transfer from :";
		clsBankClient SourseCleint = clsBankClient::FindClient(_ReadAccountNumber());
		_PrintClientCard(SourseCleint);

		cout << "\nEnter account number transfer from :";
		clsBankClient dectentionsCleint = clsBankClient::FindClient(_ReadAccountNumber(SourseCleint.AccountNumber()));

		_PrintClientCard(dectentionsCleint);

		double Amount = _ReadAmount(SourseCleint);

		char Answer = 'y';
		cout << "\nAre you sure you want to Transfer Amount? [y/n]? ";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (SourseCleint.TransferBalance(Amount, dectentionsCleint))
				cout << "\nTransfer Amount Successfully. ";

			else
				cout << "\nFailes Transfer Amount. ";
		}

		_PrintClientCard(SourseCleint);
		_PrintClientCard(dectentionsCleint);


	}
};
