#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include "clsBankClients.h"


class clsTransferLogListScreen :protected clsScreen
{
private:

	static void _PrintClientRecordLine(clsBankClient::stTransferLogRecprod Client)
	{
		cout << setw(8) << left << "";

		cout << "|" << left << setw(25) << Client.DateTime;
		cout << "|" << left << setw(10) << Client.SourseAccountNumber;
		cout << "|" << left << setw(10) << Client.DestinationAccountNumber;
		cout << "|" << left << setw(10) << Client.Amount;
		cout << "|" << left << setw(10) << Client.SourseBalance;
		cout << "|" << left << setw(10) << Client.DestinationBalance;
		cout << "|" << left << setw(10) << Client.UserName;
	}

public:

	static void ShowTransferLogList()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enClientsLst))
		{
			return;
		}

		vector <clsBankClient::stTransferLogRecprod> vTransferLogRecord = clsBankClient::GetTransfersLogList();

		string Title = "\t\tTransfer Log List Screen.";
		string SubTitle = "\t\t   (" + to_string(vTransferLogRecord.size()) + ") Record(s). ";

		_DrawScreenHeader(Title, SubTitle);

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		cout << setw(8) << left << "";
		cout << "|" << left << setw(25) << "Date Time";
		cout << "|" << left << setw(10) << "s.Acct";
		cout << "|" << left << setw(10) << "d.Acct";
		cout << "|" << left << setw(10) << "Amount";
		cout << "|" << left << setw(10) << "s.Balance";
		cout << "|" << left << setw(10) << "d.Balance";
		cout << "|" << left << setw(10) << "UserName";
		

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;

		if (vTransferLogRecord.size() == 0)
			cout << "No clients available in the system." << endl;

		else
		{
			for (clsBankClient::stTransferLogRecprod C : vTransferLogRecord)
			{
				_PrintClientRecordLine(C);

				cout << endl;
			}
		}

		cout << endl;
		cout << setw(7) << left << "" << "====================================";
		cout << "=============================================================\n" << endl;
	}
};

