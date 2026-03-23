#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"


class clsAddNewClientScreen : protected clsScreen
{
private:

	static void _ReadClientInfo(clsBankClient& Clinent)
	{
		cout  << "\nEnter First Name : " << endl;
		Clinent.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name : " << endl;
		Clinent.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email : " << endl;
		Clinent.Email = clsInputValidate::ReadString();

		cout  << "\nEnter Phone : " << endl;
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
		cout << "\nFirst Name :" <<Client.FirstName;
		cout << "\nLast Name  :" <<Client.LastName;
		cout << "\nFull Name  :" <<Client.FullName();
		cout << "\nEmail      :" <<Client.Email;
		cout << "\nPhone      :" <<Client.Phone;
		cout << "\nAccount    :" <<Client.AccountNumber();
		cout << "\nPassword   :" <<Client.PinCode;
		cout << "\nBalance    :" <<Client.AccountBalance;
		cout << "\n__________________________";
	}

public:
	
	static void ShowAddNewClientScreen()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enAddNewClient))
		{
			return;
		}

		_DrawScreenHeader("\tAdd New Client Screen");

		cout << "\nEnter Account Number : ";
		string AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExists(AccountNumber))
		{
			cout << "\nClient with account number [" << AccountNumber << "] is already exists, Enter another One" << endl;
			AccountNumber = clsInputValidate::ReadString();

		}

		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(NewClient);

		clsBankClient::enSaveResults SaveResults;
		SaveResults = NewClient.Save();

		switch (SaveResults)
		{
		case clsBankClient::svFaildEmptyObject:
			cout << "\nSave Faild becuose Empty client.";
			break;
		case clsBankClient::svSucceeded:
		{
			cout << "\n\nAccount Added Successfully :-) \n";
			_PrintClient(NewClient);
			break;
		}
			
		case clsBankClient::svFaildAccountNumberExists:
			cout << "\nSave Faild becuose account number exists.";
			break;
		}
	}

};

