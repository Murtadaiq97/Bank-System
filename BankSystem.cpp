
#include <iostream>
#include "clsCurrecy.h"
#include "clsLoginScreen.h"


int main()
{
	
	//clsMainScreen::ShowMainMenue();
	
	while (true)
	{

		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}

	}
}

