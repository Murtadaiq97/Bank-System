#pragma once

#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsUsersList.h"
#include "clsAddNewUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsDeleteUsersScreen.h"
#include "clsFintUserScreen.h"


class clsManageUserMenueScreen : protected clsScreen
{

private:

	enum enManageUsersMenueOptions {
		eUsersList = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eShowMainMenue = 6
		
	};

	static short ReadUserMenue()
	{
		cout << setw(39) << left << "" << "Choise What do you want to do? [1 to 6]?";
		short Choise = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 6 ? ");
		return Choise;
	}

	static void _GoBackToManageUsersMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Manage Users Menue...\n";

		system("pause>0");
		ShowManageUsersMenue();
	}

	static void _ShowAllUsersScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsUsersList::ShowUsersList();

		

	}

	static void _ShowAddNewUsersScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsAddNewUser::ShowAddNewUsersScreen();
		
	}

	static void _ShowDeleteUsersScreen()
	{
		//cout << "Iam Happy :-)" << endl;
		clsDeleteUsersScreen::ShowDeleteUsersScreen();
	}

	static void _ShowUpdateUserScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsUpdateUserScreen::ShowUpdateUsersScreen();

	}
	
	static void _ShowFindUserScreen()
	{
		/*cout << "Iam Happy :-)" << endl;*/
		clsFintUserScreen::ShowFindUsersScreen();
		

	}
	


	static void _PerFormManageUsersMenue(enManageUsersMenueOptions ManageUsersMenue)
	{
		switch (ManageUsersMenue)
		{
		case clsManageUserMenueScreen::eUsersList:
		{
			system("cls");
			_ShowAllUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		};

		case clsManageUserMenueScreen::eAddNewUser:
		{
			system("cls");
			_ShowAddNewUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		}

		case clsManageUserMenueScreen::eDeleteUser:
		{
			system("cls");
			_ShowDeleteUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		}

		case clsManageUserMenueScreen::eUpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenue();
			break;
		}

		case clsManageUserMenueScreen::eFindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenue();
			break;
		}

		

		case clsManageUserMenueScreen::eShowMainMenue:
		{
			
		}

		}
	}

public:
	static void ShowManageUsersMenue()
	{
		if (!CheckAccessRight(clsUsers::enPermissions::enManageUsers))
		{
			return;
		}
		system("cls");
		clsScreen::_DrawScreenHeader("\tManage Users Screen");

		cout << setw(37) << left << "\t\t\t\t\t=======================================\n";
		cout << setw(37) << left << "" << "\t\tMain Menue" << endl;
		cout << setw(37) << left << "" << "\t=======================================\n" << endl;
		cout << setw(37) << left << "" << "\t[1]Users List." << endl;
		cout << setw(37) << left << "" << "\t[2]Add New User." << endl;
		cout << setw(37) << left << "" << "\t[3]Delete User." << endl;
		cout << setw(37) << left << "" << "\t[4]Update User." << endl;
		cout << setw(37) << left << "" << "\t[5]Find User." << endl;
		cout << setw(37) << left << "" << "\t[6]Main Menue." << endl;
		
		cout << setw(37) << left << "" << "\t=======================================" << endl;

		clsManageUserMenueScreen::_PerFormManageUsersMenue((enManageUsersMenueOptions)clsManageUserMenueScreen::ReadUserMenue());

	}
};


