#pragma once
#include <iostream>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

class clsFindClientScreen : protected clsScreen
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

	static void ShowFindClientScreen()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enFindClient))
		{
			return;
		}

		_DrawScreenHeader("\tFind Client Screen.");

		cout << "\nEnter Account Number?";
		string AccountNumber = "";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExists(AccountNumber))
		{

			cout << "\nClient with account number [" << AccountNumber << "]does not exists, enter another one";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient FindClient = clsBankClient::FindClient(AccountNumber);

		if (!FindClient.IsEmpty())
		{

			cout << "\nClient Found :-)" <<endl;
		}

		else
		{
			cout << "\nClient is not Found " << endl;
		}
			_PrintClient(FindClient);

		
	}
};

