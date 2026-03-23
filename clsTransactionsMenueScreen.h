#pragma once

#include <iostream>
#include <iomanip>
#include "clsBankClients.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogListScreen.h"
#include "clsTotalBalanceScreen.h"



class clsMainMenue;

class clsTransactionsMenueScreen : protected clsScreen
{
private:

	enum enTransactionsMenueOptions { eDepositScreen = 1, eWithdrawScreen = 2, eTotalBalance = 3,
		eTransfer = 4, eTransferLog = 5, eShowMianMenue = 6 };

	static void _BactToTrasactionsMenueScreen()
	{
		cout << setw(37) << left << "" << "Press any ket to go back to Trasactions Menue...";
		system("pause>0");

		ShowTansactionsMenue();
	}

	static short ReadTransactionsMenue()
	{
		cout << setw(39) << left << "" << "Choise What do you want to do? [1 to 6]?";
		short Choise = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 6 ? ");
		return Choise;
	}

	static void _ShowDepositScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsDepositScreen::ShowDepositScreen();

	}

	static void _ShowWithdrawScreen()
	{
		//cout << "Iam Happy :-)" << endl;

		clsWithdrawScreen::ShowWithdrawScreen();
		
	}

	static void _ShowTatalBalanceScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsTotalBalanceScreen::ShowTotalBalanceScreen();
		
	}
	
	static void _ShowTransferScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsTransferScreen::TransferScreen();
		
		
	}

	static void _ShowTransferLogScreen()
	{
		cout << "Iam Happy :-)" << endl;
		clsTransferLogListScreen::ShowTransferLogList();
		
		
	}

	

	static void _PerFormTransactionsMenue(enTransactionsMenueOptions TrasactionsMenue)
	{
		switch (TrasactionsMenue)
		{
		case clsTransactionsMenueScreen::eDepositScreen:
		{
			system("cls");
			_ShowDepositScreen();
			_BactToTrasactionsMenueScreen();
			break;
		};

		case clsTransactionsMenueScreen::eWithdrawScreen:
		{
			system("cls");
			_ShowWithdrawScreen();
			_BactToTrasactionsMenueScreen();
			break;
		}

		case clsTransactionsMenueScreen::eTotalBalance:
		{
			system("cls");
			_ShowTatalBalanceScreen();
			_BactToTrasactionsMenueScreen();

			break;
		}
		
		case clsTransactionsMenueScreen::eTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_BactToTrasactionsMenueScreen();

			break;
		}
		
		case clsTransactionsMenueScreen::eTransferLog:
		{
			system("cls");
			_ShowTransferLogScreen();
			_BactToTrasactionsMenueScreen();

			break;
		}
		
		case clsTransactionsMenueScreen::eShowMianMenue:
		{
			
			
		}

		}

		
	}

public:
	static void ShowTansactionsMenue()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enTransactionmenue))
		{
			return;
		}

		system("cls");
		clsScreen::_DrawScreenHeader("\t\tTransactions Screen");

		cout << setw(37) << left << "\t\t\t\t\t=======================================\n";
		cout << setw(37) << left << "" << "\t\tTransactions Menue" << endl;
		cout << setw(37) << left << "" << "\t=======================================\n" << endl;
		cout << setw(37) << left << "" << "\t[1]Depost." << endl;
		cout << setw(37) << left << "" << "\t[2]Withdraw." << endl;
		cout << setw(37) << left << "" << "\t[3]Total Balance." << endl;
		cout << setw(37) << left << "" << "\t[4]Transfer." << endl;
		cout << setw(37) << left << "" << "\t[5]Transfer Log." << endl;
		cout << setw(37) << left << "" << "\t[6]Main Meune." << endl;
		
		cout << setw(37) << left << "" << "\t=======================================" << endl;

		clsTransactionsMenueScreen::_PerFormTransactionsMenue((enTransactionsMenueOptions)clsTransactionsMenueScreen::ReadTransactionsMenue());

	}

};


