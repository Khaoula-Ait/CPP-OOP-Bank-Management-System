#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"clsDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsTransactionsScreen.h"
#include"clsManageUsersScreen.h"
#include"clsloginRegisterScreen.h"
#include"clsCurrencyMainScreen.h"
using namespace std;

class clsMainScreen:protected clsScreen
{
private:
	enum enMainMenuOptions{eShowClientsList=1,eAddNewClient=2,eDeleteClient=3,eUpdateClient=4,
	eFindClient=5,eTransactions=6,eManageUsers=7,eShowLoginRegisterScreen=8,eCurrencyExchange=9,eLogout=10};

	static void _GoBackToMainMenu()
	{
		cout << "\nPress Any Key To Go Back To Main Menu Screen....";
		system("pause>0");
		ShowMainMenuScreen();
	}

	static enMainMenuOptions _ReadMainMenuOption()
	{
	
			short Num = 0;
		Num = clsValidateInput::ReadShortNumberInRange(1, 10,clsUtil::Tabs(5) + " Choose What You What To Do [1 To 10]: ");
		return(enMainMenuOptions)Num;
	}

	static void _PrintShowMainMenuScreenHeader()
	{
		cout << "\n"<<clsUtil::Tabs(5)  << "________________________________________________\n";
		cout << "\n"<<clsUtil::Tabs(7)  << "   Main Screen";
		cout << "\n"<<clsUtil::Tabs(5)  << "________________________________________________\n";
	}
	
	static void _PrintMainMenu()
	{
		cout << "\n\n" << clsUtil::Tabs(5)  << "================================================\n";
		cout << "\n" << clsUtil::Tabs(7)  << "   Main Menu";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(5) << " [1] Show Client List.";
		cout << "\n" << clsUtil::Tabs(5) << " [2] Add New Client.";
		cout << "\n" << clsUtil::Tabs(5) << " [3] Delete Client.";
		cout << "\n" << clsUtil::Tabs(5) << " [4] Update Client Info.";
		cout << "\n" << clsUtil::Tabs(5) << " [5] Find Client.";
		cout << "\n" << clsUtil::Tabs(5) << " [6] Transactions.";
		cout << "\n" << clsUtil::Tabs(5) << " [7] Manage Users.";
		cout << "\n" << clsUtil::Tabs(5) << " [8] Login Register.";
		cout << "\n" << clsUtil::Tabs(5) << " [9] Currency Exchange.";
		cout << "\n" << clsUtil::Tabs(5) << " [10] Logout";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		
	}


	static void _ShowCliensListScreen()
	{
		//cout << "\nClient List Screen Code Will Be Here";
		clsClientListScreen::ShowClientsListScreen();
	}

	static void _ShowAddNewClientScreen()
	{
		//cout << "\nAdd New Client Screen Code Will Be Here";
		clsAddNewClientScreen::ShowAddNewClientScreen();

	}

	static void _ShowDeleteClientScreen()
	{
		//cout << "\nDelete Cleint Screen Will Be Here";
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientScreen()
	{
		//cout << "\nUpdate Client Screen Will Be Here";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		//cout << "\nFind Client Screen Will Be Here";
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsScreen()
	{
		//cout << "\nTransactions Screen will Be Here";
		clsTransactionsScreen::ShowTransactionsScreen();
	}

	static void _ShowManageUsersScreen()
	{
		//cout << "\nManage Users Screen Will Be Here ";
		clsManageUsersScreen::ShowManageUsersScreen();
	}

	static void _ShowLoginRegisterScreen()
	{
		//cout << "\nLogin Register Screen Will Be Here";
		clsloginRegisterScreen::ShowLoginRegisterScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
	//cout << "\nCurrency Exchange Screen Will Be Here \n";
		clsCurrencyMainScreen::ShowCurrencyExchaneScreen();
	}

	static void _Logout()
	{
		//cout << "\nLogout Screen.";
			                     //Dummy Find
			CurrentUser = clsUser::Find("", "");

		//clsShowLoginScreen::ShowLoginScreen();
	}

	static void _PerformeMainMenuOptions(enMainMenuOptions Option)
	{
		switch (Option)
		{
		case clsMainScreen::eShowClientsList:
		{
			system("cls");
			_ShowCliensListScreen();
			_GoBackToMainMenu();
			break; 
		}

		case clsMainScreen::eAddNewClient:
		{
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::eDeleteClient:
		{
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::eUpdateClient:
		{
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::eFindClient:
		{
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::eTransactions:
		{
			system("cls");
			_ShowTransactionsScreen();
			ShowMainMenuScreen();
			break;
		}
		case clsMainScreen::eManageUsers:
		{
			system("cls");
			_ShowManageUsersScreen();
			ShowMainMenuScreen();
			break;
		}

		case clsMainScreen::eShowLoginRegisterScreen:
		{
			system("cls");
			_ShowLoginRegisterScreen();
			break;
		}

		case clsMainScreen::eCurrencyExchange:
		{
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToMainMenu();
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

	static void ShowMainMenuScreen()
	{
		//system("Color 04");
		system("cls");
		clsScreen::DrawScreenHeader("Main Screnn");
		_PrintMainMenu();
		_PerformeMainMenuOptions(_ReadMainMenuOption());
	}
};

