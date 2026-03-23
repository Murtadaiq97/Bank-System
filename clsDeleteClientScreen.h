#pragma once

#include <iostream>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

class clsDeleteClientScreen : protected clsScreen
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

public:

	static void ShowDeleteClientScreen()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enDeleteCleint))
		{
			return;
		}

		_DrawScreenHeader("\n\tDelete Client Screen.");
		cout << "\nEnter Account Number ?";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExists(AccountNumber))
		{
			cout << "\nNo client whit accont number [" << AccountNumber << "], enter another one?";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient DeleteClient = clsBankClient::FindClient(AccountNumber);
		_PrintClient(DeleteClient);

		char Answer = 'y';
		cout << "\nAre you sure you want to delete this client?";
		cin >> Answer;
		
		if (tolower(Answer) == 'y')
		{
			if (DeleteClient.Delete())
			{
				cout << "\nClient Deleted successfully. :-) ";
				_PrintClient(DeleteClient);
			}

			else
			{

				cout << "\nFailed to delete client. :-( ";
			}
		}
		
	}

};

