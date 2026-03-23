#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrecy.h"
#include "clsInputValidate.h"

class clsCurrencyCalcluator : protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrecy Currency, string Title)
	{
		cout << Title << endl;
		cout << "\n__________________________";
		cout << "\nCountry :" << Currency.Country();
		cout << "\nCode    :" << Currency.CurrencyCode();
		cout << "\nName    :" << Currency.CurrencyName();
		cout << "\nRate    :" << Currency.Rate();
		cout << "\n__________________________" << endl;

	}

	static void _PrintCalculationResults(float Amount, clsCurrecy Currency1, clsCurrecy Currency2)
	{
		_PrintCurrency(Currency1, "From :");

		float AmountInUSD = Currency1.ConvertToUSD(Amount);

		cout << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInUSD << endl;
		

		if (Currency2.CurrencyCode() == "USD")
			return;


		cout << "\nConvert From USD To : \n";

		_PrintCurrency(Currency2, "To : ");

		float AmountInCurrency2 = Currency1.ConvertToOtherCountry(Amount, Currency2);

		cout << Amount << " " << Currency1.CurrencyCode() << " = "  << AmountInCurrency2 << " " << Currency2.CurrencyCode() << endl;

	}

	static clsCurrecy _GetCurrencyCode(string Message)
	{
		cout << Message << endl;
		string CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrecy::IsCurrencyExists(CurrencyCode))
		{
			cout << "\nCurrency with Code not exists. Enter another one?";
			CurrencyCode = clsInputValidate::ReadString();
		}
		clsCurrecy Currency = clsCurrecy::FindByCode(CurrencyCode);

		return Currency;

	}

public:

	static void showCurrencyCalculatorScreen()
	{
		char Continue = 'y';

		while (tolower(Continue))
		{
			_DrawScreenHeader("\tCurrency Calculator Screent");
			
			clsCurrecy SourseCurrency = _GetCurrencyCode("\nEnter Currency1 Code : ");

			clsCurrecy DestantionCurrency = _GetCurrencyCode("\nEnter Currency2 Code : ");

			cout << "\nEnter Amount : \n";
			float Amount = clsInputValidate::ReadFloatNumber();

			_PrintCalculationResults(Amount, SourseCurrency, DestantionCurrency);


		}
		
	}
};

