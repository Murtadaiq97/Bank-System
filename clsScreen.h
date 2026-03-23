#pragma once
#include <iostream>
#include "clsGlobal.h"
#include "clsUsers.h"
#include "clsDate.h"


using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t_______________________________________";
        cout << "\n\n\t\t\t\t\t" << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t_______________________________________\n\n";

        cout << "\n\t\t\t\t\t User : " << Current.UserName;
        cout << "\n\t\t\t\t\t Date : " << clsDate::DateToString(clsDate()) << endl;
    }

    static bool CheckAccessRight(clsUsers::enPermissions Permissions)
    {
        if (!Current.ChechAccessPerMissions(Permissions))
        {
            cout << "\n\t\t\t\t\t_______________________________________\n\n";
            cout << "\n\t\t\t\t\t\tAccess Denied Contact Admin.\n\n";
            cout << "\n\t\t\t\t\t_______________________________________\n\n";
            return false;
        }
        else
        {
            return true;
        }
    }
};

