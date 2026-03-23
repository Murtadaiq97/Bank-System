#pragma once
#include <iostream>
#include "clsCurrecy.h"
#include "clsScreen.h"
#include <iomanip>

class clsCurrencyList
{
private:

	static void PrintClientRecordLine(clsCurrecy ClientList)
	{
		cout << setw(8) << left << "";

		cout << "|" << left << setw(30) << ClientList.Country();
		cout << "|" << left << setw(10) << ClientList.CurrencyCode();
		cout << "|" << left << setw(45) << ClientList.CurrencyName();
		cout << "|" << left << setw(10) << ClientList.Rate();

	}

public:

	static void ShowClientsList()
	{

		vector <clsCurrecy> vCurrencys = clsCurrecy::GetCurrenciesList();

		string Title = "\t\tCurrencies List Screen.";
		string SubTitle = "\t\t   (" + to_string(vCurrencys.size()) + ") Currency(s). ";

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		cout << setw(8) << left << "";
		cout << "|" << left << setw(30) << "Country";
		cout << "|" << left << setw(10) << "Code";
		cout << "|" << left << setw(45) << "Name";
		cout << "|" << left << setw(10) << "Rate";

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		if (vCurrencys.size() == 0)
			cout << "No currency available in the system." << endl;

		else
		{
			for (clsCurrecy C : vCurrencys)
			{
				PrintClientRecordLine(C);

				cout << endl;
			}
		}

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;
	}
};

