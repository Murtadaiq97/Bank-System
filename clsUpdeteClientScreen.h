#pragma once

#include <iostream>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

class clsUpdeteClientScreen : protected clsScreen
{
private:

	static void _ReadClientInfo(clsBankClient& Clinent)
	{
		cout << "\nEnter First Name : " << endl;
		Clinent.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name : " << endl;
		Clinent.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email : " << endl;
		Clinent.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone : " << endl;
		Clinent.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Passward : " << endl;
		Clinent.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Account Balance : " << endl;
		Clinent.AccountBalance = clsInputValidate::ReadFloatNumber();
	}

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

public:

	static void ShowUpdateClientScreen()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enUpdateClient))
		{
			return;
		}

		_DrawScreenHeader("\tUpdate Client Screen.");

		string AccountNumber = "";
		cout << "\nEnter Account Number ?" << endl;
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExists(AccountNumber))
		{
			cout << "\nEnter Account Number ?" << endl;
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient UpdateClient = clsBankClient::FindClient(AccountNumber);
     	_PrintClient(UpdateClient);

		char Answer = 'y';
		cout << "Are you sure you want to update this client?";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			_ReadClientInfo(UpdateClient);

			clsBankClient::enSaveResults SaveResults;

			SaveResults = UpdateClient.Save();

			switch (SaveResults)
			{
			case clsBankClient::svFaildEmptyObject:
				cout << "\nSave failed because the client is empty. :-(";
				break;
			case clsBankClient::svSucceeded:
				cout << "client Updated successfully. :-)";
				_PrintClient(UpdateClient);
				break;
			case clsBankClient::svFaildAccountNumberExists:
				cout << "\nSave failed because the client is empty. :-(";
				break;

			}
		}

		


	}
};

