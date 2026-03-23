#pragma once
#include "iostream"
#include "clsCurrecy.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

class clsUpdateRate : protected clsScreen
{
	static void _PrintCurrency(clsCurrecy Currency)
	{
		cout << "\n\tCUrrency Card";
		cout << "\n__________________________";
		cout << "\nCountry :" << Currency.Country();
		cout << "\nCode    :" << Currency.CurrencyCode();
		cout << "\nName    :" << Currency.CurrencyName();
		cout << "\nRate    :" << Currency.Rate();
		cout << "\n__________________________" << endl;

	}

	static void _ShowResults(clsCurrecy Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
			_PrintCurrency(Currency);
		}
		else
		{
			cout << "\nCurrency was not found :-(\n";
		}

	}

public:

	static void showUpdateRateScreen()
	{
		_DrawScreenHeader("\tUpdate Rate Scren");

		cout << "\nEnter Currrency code?" << endl;
		string CurrencyCode = clsInputValidate::ReadString();
		
		

		while (!clsCurrecy::IsCurrencyExists(CurrencyCode))
		{
		    cout << "\nCurrency was not exists, enter another one?" << endl;
			CurrencyCode = clsInputValidate::ReadString();
		}


		clsCurrecy Currency = clsCurrecy::FindByCode(CurrencyCode);
		_PrintCurrency(Currency);

		char Answer = 'y';
		cout << "\nAre you sure you want to update rate? [y/n]? ";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			cout << "\nEnter New Rate : ";
			float NewRate = clsInputValidate::ReadFloatNumber();
			Currency.UpdateRate(NewRate);

			cout << "\nUpdate Rate Successfully.\n";
			_PrintCurrency(Currency);

		}

	}

	
};

