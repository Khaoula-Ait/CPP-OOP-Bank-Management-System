#pragma once
#include<iostream>
#include"clsScreen.h"

using namespace std;

class clsloginRegisterScreen:protected clsScreen
{
private:

	static void _PrintLoginRegisterLine(clsUser::stLogInRegister LogIn)
	{
		cout << "\n" << clsUtil::Tabs(3) <<"| " << setw(20) << LogIn.SDate;
		cout << "| " << setw(20) << LogIn.UserName;
		cout << "| " << setw(15) << LogIn.Password;
		cout << "| " << setw(15) << LogIn.Permission;
	}
public:

	static void ShowLoginRegisterScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pShowLoginRegisterScreen))
		{
			return;
		}

		vector < clsUser::stLogInRegister>vLogIns = clsUser::GetLogInRegisterList();
		size_t Logins = vLogIns.size();
		string Title = "Login Register List Screen";
		string Subtitle = "(" + to_string(Logins) + ") Record(s)";
		clsScreen::DrawScreenHeader(Title,Subtitle);

		cout << "\n" << clsUtil::Tabs(3) << "____________________________________________________________________________\n";
        cout << "\n" << clsUtil::Tabs(3) << "| " << setw(20) << left << "Date Time";
		cout<< "| " << setw(20) << "UsernName";
		cout<< "| " << setw(15) << "Password";
		cout<< "| " << setw(15) << "Permission";
		cout << "\n" << clsUtil::Tabs(3) << "____________________________________________________________________________\n";

		if (Logins == 0)
		{
			cout << "\n" << clsUtil::Tabs(5) << "Sorry there Is No LogIns Register ";
		}
		else
		{
			for (clsUser::stLogInRegister LogIn : vLogIns)
				_PrintLoginRegisterLine(LogIn);
		}
		cout << "\n" << clsUtil::Tabs(3) << "____________________________________________________________________________\n";


	}
};

