#pragma once
#include <iostream>
#include "clsBankClients.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsClientsList.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdeteClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsMenueScreen.h"
#include "clsManageUserMenueScreen.h"
#include "clsLoginRejecter.h"
#include "clsCurrencyExchangeMainScreen.h"
#include "clsGlobal.h"

class clsMainScreen : protected clsScreen
{
private:

	enum enMainMenueOptions{ eClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, 
		enShowTransactionsMenue = 6, eShowManageUsersMenue = 7, eLoginRegister = 8, eCurrencyExchange = 9, eLogout = 10 };

	static short ReadMainMenue()
	{
		cout << setw(39) << left << "" << "Choise What do you want to do? [1 to 10]?";
		short Choise = clsInputValidate::ReadShortNumberBetween(1, 10, "Enter Number between 1 to 10 ? ");
		return Choise;
	}

	static void _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

		system("pause>0");
		ShowMainMenue();
	}

	static void _ShowAllClientsScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsClientScreen::ShowClientsList();

	}
	
	static void _ShowAddNewClieneScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}
	
	static void _ShowDeleteClientScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}
	
	static void _ShowUpdateClientScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsUpdeteClientScreen::ShowUpdateClientScreen();

	}
	
	static void _ShowFindClientScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsFindClientScreen::ShowFindClientScreen();
	}
	
	static void _ShowTransactiosScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsTransactionsMenueScreen::ShowTansactionsMenue();
		
	}
	
	static void _ShowManageUsers()
	{
		/*cout << "Iam bad :-(" << endl;*/
		clsManageUserMenueScreen::ShowManageUsersMenue();
	}
	
	static void _ShowLoginRegisterListScreen()
	{
		/*cout << "Iam bad :-(" << endl;*/
		clsLoginRejecter::ShowLoginRegisterList();
	}
	
	static void _ShowCurrencyExchanges()
	{
		cout << "Iam bad :-(" << endl;
		clsCurrencyExchangeMainScreen::ShowCurrencyMenue();
	}
	
	static void _Logout()
	{
		/*cout << "Iam bad :-(" << endl;*/
		system("cls");
		Current = clsUsers::Find("", "");
	}

	static void _PerFormMainMenue(enMainMenueOptions MainMenue)
	{
		switch (MainMenue)
		{
		case clsMainScreen::eClientList:
		{
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenue();
			break;
		};

		case clsMainScreen::eAddNewClient:
		{
			system("cls");
			_ShowAddNewClieneScreen();
			_GoBackToMainMenue();
			break;
		}
			
		case clsMainScreen::eDeleteClient:
		{
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenue();
			break;
		}
			
		case clsMainScreen::eUpdateClient:
		{
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenue();
			break;
		}
			
		case clsMainScreen::eFindClient:
		{
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenue();
			break;
		}
			
		case clsMainScreen::enShowTransactionsMenue:
		{
			system("cls");
			_ShowTransactiosScreen();
			_GoBackToMainMenue();
			break;
		}

		case clsMainScreen::eShowManageUsersMenue:
		{
			system("cls");
			_ShowManageUsers();
			_GoBackToMainMenue();
			break;
		}

		case clsMainScreen::eLoginRegister:
		{
			system("cls");
			_ShowLoginRegisterListScreen();
			_GoBackToMainMenue();
			break;
		}
		
		case clsMainScreen::eCurrencyExchange:
		{
			system("cls");
			_ShowCurrencyExchanges();
			_GoBackToMainMenue();
			break;
		}
		
		case clsMainScreen::eLogout:
		{
			_Logout();

			break;
		}
	
		}
	}

public:
	static void ShowMainMenue()
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\t\tMain Screen");

		cout << setw(37) << left << "\t\t\t\t\t=======================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menue" << endl;
		cout << setw(37) << left << "" << "\t=======================================\n" << endl;
		cout << setw(37) << left << "" << "\t[1]Clients List." << endl;
		cout << setw(37) << left << "" << "\t[2]Add New Client." << endl;
		cout << setw(37) << left << "" << "\t[3]Delete Client." << endl;
		cout << setw(37) << left << "" << "\t[4]Update Client." << endl;
		cout << setw(37) << left << "" << "\t[5]Find Client." << endl;
		cout << setw(37) << left << "" << "\t[6]Transactions." << endl;
		cout << setw(37) << left << "" << "\t[7]Manage Users." << endl;
		cout << setw(37) << left << "" << "\t[8]Login Register." << endl;
		cout << setw(37) << left << "" << "\t[9]CurrencyExchange." << endl;
		cout << setw(37) << left << "" << "\t[10]Logout." << endl;
		cout << setw(37) << left << "" << "\t=======================================" << endl;

		clsMainScreen::_PerFormMainMenue((enMainMenueOptions)clsMainScreen::ReadMainMenue());

	}

};

