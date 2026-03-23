#pragma once
#include <iostream>
#include "clsCurrecy.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

class clsFindCurrency : protected clsScreen
{
private:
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

	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\tFind Client Screen.");

		cout << "\nFind By [1]Code or [2]Country?";
		short Answer = clsInputValidate::ReadShortNumber();

		if (Answer == 1)
		{
			string CurrencyCode;
			cout << "\n Enter Currency Code : ";
			CurrencyCode = clsInputValidate::ReadString();
			clsCurrecy Code = clsCurrecy::FindByCode(CurrencyCode);
			_ShowResults(Code);
			
		}

		else
		{
			string Country;
			cout << "\n Enter Currency Country : ";
			Country = clsInputValidate::ReadString();
			clsCurrecy Currency = clsCurrecy::FindByCode(Country);
			_ShowResults(Currency);
		}

	}
};

