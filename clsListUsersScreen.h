#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsScreen.h"
using namespace std;

class clsListUsersScreen:protected clsScreen
{
private:

	static void _PrintUserLine(clsUser User)
	{
		cout << "\n" << clsUtil::Tabs(1);
		cout << "| " << setw(10) << left << User.GetUserName();
		cout << "| " << setw(30) << User.FullName();
		cout << "| " << setw(12) << User.PhoneNumber;
		cout << "| " << setw(20) << User.Email;
		cout << "| " << setw(10) << User.GetPassword();
		cout << "| " << setw(13) << User.GetPermmisions();
		
	}

public:

	static void ShowListUsersScreen()
	{
		vector<clsUser>vUsers = clsUser::GetUsersList();
		size_t UsresSize = vUsers.size();
		string Title = "List Users Screen";
		string Sutitle = "( " + to_string(UsresSize) + ") User(s).";
		clsScreen::DrawScreenHeader(Title, Sutitle);

	/*	cout << "\n" << clsUtil::Tabs(1) << "____________________________________________________________________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(3) << "   Users List (" << UsresSize << ") User(s)\n";*/
		cout << "\n" << clsUtil::Tabs(1) << "____________________________________________________________________________________________________________\n";

		cout << "\n" << clsUtil::Tabs(1) << "| " << setw(10)<<left<<"User Name";
		cout << "| " << setw(30) << "Full Name";
		cout << "| " << setw(12) << "Phone Number";
		cout << "| " << setw(20) << "Email";
		cout << "| " << setw(10) << "Pasword";
		cout << "| " << setw(13) << "Permissions";
		cout << "\n" << clsUtil::Tabs(1) << "____________________________________________________________________________________________________________\n";

		if (UsresSize == 0)
		{
			cout << "\n" << clsUtil::Tabs(2) << "Sorry There Is No Users For Now:(\n";
		}
		else
		{
			for (clsUser User : vUsers)
			{
				_PrintUserLine(User);
			}
		}		
		cout << "\n" << clsUtil::Tabs(1) << "____________________________________________________________________________________________________________\n";

	}
};

