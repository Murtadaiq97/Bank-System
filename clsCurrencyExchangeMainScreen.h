#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrencyList.h"
#include "clsFindCurrency.h"
#include "clsUpdateRate.h"
#include "clsCurrencyCalcluator.h"



class clsCurrencyExchangeMainScreen : protected clsScreen
{

private:

	enum enCurrencyMenueOptions {
		eListCurreny = 1, eFindCurrency = 2, eUpdateRate = 3,
		eCurrencyCalculator = 4, eShowMianMenue = 6
	};

	static void _BactToCurrencyMainScreen()
	{
		cout << setw(37) << left << "" << "Press any ket to go back to Currency Exchange Menue...";
		system("pause>0");

		ShowCurrencyMenue();
	}

	static short ReadCurrencyMenue()
	{
		cout << setw(39) << left << "" << "Choise What do you want to do? [1 to 5]?";
		short Choise = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5 ? ");
		return Choise;
	}

	static void _ShowListCurrencyScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsCurrencyList::ShowClientsList();

	}

	static void _ShowFindCurrencyScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsFindCurrency::ShowFindCurrencyScreen();
		

	}

	static void _ShowUpdateRateScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsUpdateRate::showUpdateRateScreen();

	}

	static void _ShowTransferScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		
		clsCurrencyCalcluator::showCurrencyCalculatorScreen();

	}



	static void _PerFormCurrencyMenue(enCurrencyMenueOptions CurrencyMenue)
	{
		switch (CurrencyMenue)
		{
		case enCurrencyMenueOptions::eListCurreny:
		{
			system("cls");
			_ShowListCurrencyScreen();
			_BactToCurrencyMainScreen();
			break;
		};

		case enCurrencyMenueOptions::eFindCurrency:
		{
			system("cls");
			_ShowFindCurrencyScreen();
			_BactToCurrencyMainScreen();
			break;
		}

		case enCurrencyMenueOptions::eUpdateRate:
		{
			system("cls");
			_ShowUpdateRateScreen();
			_BactToCurrencyMainScreen();

			break;
		}

		case enCurrencyMenueOptions::eCurrencyCalculator:
		{
			system("cls");
			_ShowTransferScreen();
			_BactToCurrencyMainScreen();

			break;
		}

		case enCurrencyMenueOptions::eShowMianMenue:
		{
			
		}

		

		}


	}

public:
	static void ShowCurrencyMenue()
	{
		
		system("cls");
		clsScreen::_DrawScreenHeader("\t\tCurrency Screen");

		cout << setw(37) << left << "\t\t\t\t\t=======================================\n";
		cout << setw(37) << left << "" << "\t\tCurrency Menue" << endl;
		cout << setw(37) << left << "" << "\t=======================================\n" << endl;
		cout << setw(37) << left << "" << "\t[1]List Currency." << endl;
		cout << setw(37) << left << "" << "\t[2]Find Currency." << endl;
		cout << setw(37) << left << "" << "\t[3]Update Rate." << endl;
		cout << setw(37) << left << "" << "\t[4]Currency Calcluator." << endl;
		cout << setw(37) << left << "" << "\t[5]Main Meune." << endl;

		cout << setw(37) << left << "" << "\t=======================================" << endl;

		clsCurrencyExchangeMainScreen::_PerFormCurrencyMenue((enCurrencyMenueOptions)ReadCurrencyMenue());

	}

};

