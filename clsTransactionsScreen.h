#pragma once
#include<iostream>
#include<vector>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsUtil.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalancesScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogScreen.h"
using namespace std;

class clsTransactionsScreen:protected clsScreen
{
private:
	enum enTransactionsOptions{eDeposit=1,eWithdraw=2,eTotalBalances=3,eTransfer=4,eShowTransferList=5,eGoBackToMainMenu=6};


	static void _GoBackToTransactionMainMenuScreen()
	{
		cout << "\nPress Any Key To Go Back Back To Transactions Main Menu......\n";
		system("Pause>0");
		ShowTransactionsScreen();

	}
	static enTransactionsOptions _ReadTransactionsOptions()
	{
		short Num = 0;
		Num = clsValidateInput::ReadShortNumberInRange(1, 6,"\n" + clsUtil::Tabs(7) + "Choose What You Want To Do [1 To 6]: ");
		return (enTransactionsOptions)Num;
	}

	static void _PrintTransactionsMenu()
	{
		cout << "\n\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(7) << "   Transactions Menu";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(5) << " [1] Deposit.";
		cout << "\n" << clsUtil::Tabs(5) << " [2] Withdraw.";
		cout << "\n" << clsUtil::Tabs(5) << " [3] Show Total Balances List";
		cout << "\n" << clsUtil::Tabs(5) << " [4] Transfer.";
		cout << "\n" << clsUtil::Tabs(5) << " [5] Show Transfer List.";
		cout << "\n" << clsUtil::Tabs(5) << " [6] Go Back To Main Menu.";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";

	}

	static void _ShowDepositScreen()
	{
		//cout << "\nDeposit Screen Code Will Be Here :)\n";
		clsDepositScreen::ShowDepositScreen();
	}

	static  void _ShowWithdrawScreen()
	{
		//cout << "\nWithdraw Screen Code Will Be Here :)\n";
		clsWithdrawScreen::ShowWithdrawScreen();
	}
	
	static void _ShowTransferScreen()
	{
		//cout << "\nTransfer Screen Will Be Here\n";
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTotalBalancesScreen()
	{
		//cout << "\nTotal Balances Screen Code Will Be Here :)\n";
		clsTotalBalancesScreen::ShowTotalBalancesScreen();
	}

	static void _ShowTransferListScreen()
	{
		//cout << "\nTransfer List Screen Will Be Here :)\n";
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerformTransactionsOption(enTransactionsOptions Option)
	{
		switch (Option)
		{
		case clsTransactionsScreen::eDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMainMenuScreen();
			break;
		case clsTransactionsScreen::eWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMainMenuScreen();
			break;
		case clsTransactionsScreen::eTotalBalances:
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMainMenuScreen();
			break;
		case clsTransactionsScreen::eTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMainMenuScreen();

		case clsTransactionsScreen::eShowTransferList:
			system("cls");
			_ShowTransferListScreen();
			_GoBackToTransactionMainMenuScreen();
		case clsTransactionsScreen::eGoBackToMainMenu:
			
			break;
		
		}
	}

public:

	static void ShowTransactionsScreen()
	{
		system("cls");

		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pTransactionsScreen))
			return;
		clsScreen::DrawScreenHeader("Transaction Screen");
		_PrintTransactionsMenu();
		_PerformTransactionsOption(_ReadTransactionsOptions());
	}
};

