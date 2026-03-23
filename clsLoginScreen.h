#pragma once

#include <iostream>
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsGlobal.h"

class clsLoginScreen : protected clsScreen
{
	static bool _Login()
	{
		bool isFailedLogin = false;
		short faildLoginCount = 0;

		do
		{
			if (isFailedLogin)
			{
				faildLoginCount++;
				cout << "\nInvalid Username and password?";
				cout << "\nYou have " << (3 - faildLoginCount) <<" trials to login \n";
			}

			if (faildLoginCount == 3)
			{
				cout << "\nYour locked after 3 failed login.";
				return false;
			}

			string UserName, Password;
			cout << "\nEnter Username : ";
			cin >> UserName;

			cout << "\nEnter Password : ";
			cin >> Password;

			Current = clsUsers::Find(UserName, Password);

			isFailedLogin = Current.IsEmpty();
		} while (isFailedLogin );
		
		Current.RejesterLogin();
		clsMainScreen::ShowMainMenue();
	}

public:
	static bool ShowLoginScreen()
	{
		_DrawScreenHeader("\tLogin Screen.");

		return _Login();
	}
};

