#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsListUsersScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUerrScreen.h"
using namespace std;

class clsManageUsersScreen:protected clsScreen
{
private:
	enum enManageUsersOptions{eShowUsersList=1,eAddNewUser=2,eDeleteUsers=3,eUpdateUser=4,eFindUser=5
		,eGoBackToMainMenu=6};

	static void _GoBackToManageUsersMenu()
	{
		cout << "\nPress Any Key To Go Back To Manage Usres Menu....";
		system("Pause>0");
		ShowManageUsersScreen();
	}
	static void _PrintManageUsersMenu()
	{
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(7) << "   Manage Usres Menu\n";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(5) << " [1] Show Users List.";
		cout << "\n" << clsUtil::Tabs(5) << " [2] Add New User.";
		cout << "\n" << clsUtil::Tabs(5) << " [3] Delete User.";
		cout << "\n" << clsUtil::Tabs(5) << " [4] Update User.";
		cout << "\n" << clsUtil::Tabs(5) << " [5] Find User.";
		cout << "\n" << clsUtil::Tabs(5) << " [6] Go Back To Main Menu.\n";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";





	}
	static enManageUsersOptions _ReadUserOption()
	{
		short Num = 0;
		Num = clsValidateInput::ReadShortNumberInRange(1, 6,"\n"+clsUtil::Tabs(5)+"Choose What You Want To Do [1 To 6]: ");
		return (enManageUsersOptions)Num;
	}

	static void _ShowUsersListScreen()
	{
		//cout << "\nUsers List Screen Will Be Here";
		clsListUsersScreen::ShowListUsersScreen();
	}
	static void _ShowAddNewUserScreen()
	{
		//cout << "\nAdd New User Screen Will Be Here";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}
	static void _ShowDeleteUserScreen()
	{
		//cout << "\nDelete User Screen Will Be Here";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}
	static void _ShowUpdateUserScreen()
	{
		//cout << "\nUpdate User Screen Will Be Here";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}
	static void _ShowFindUserScreen()
	{
		//cout << "\nFind User Screen Will Be Here";
		clsFindUerrScreen::ShowFindUserScreen();
	}
	static void _PerformeManageUserOpstion(enManageUsersOptions Option)
	{
		switch (Option)
		{
		case clsManageUsersScreen::eShowUsersList:
			system("cls");
			_ShowUsersListScreen();
			_GoBackToManageUsersMenu();
			break;
		case clsManageUsersScreen::eAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case clsManageUsersScreen::eDeleteUsers:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case clsManageUsersScreen::eUpdateUser:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case clsManageUsersScreen::eFindUser:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case clsManageUsersScreen::eGoBackToMainMenu:
		
			
			break;
		
		}
	}

public:

	static void ShowManageUsersScreen()
	{
		system("cls");

		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pManageUsersScreen))
			return;
		clsScreen::DrawScreenHeader("Manage Users Screen");
		_PrintManageUsersMenu();
		_PerformeManageUserOpstion(_ReadUserOption());
	}

};

