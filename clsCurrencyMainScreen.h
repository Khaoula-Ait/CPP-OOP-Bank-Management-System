#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsCurennciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include"clsCurrencyCalculatorScreen.h"
using namespace std;

class clsCurrencyMainScreen:protected clsScreen
{
private:
	enum enCurrencyExchangeMenuOpstions{eShowCurrenciesList=1,eFindCurrency=2,eUpdateCurrencyRate=3,eCurrencyCalaculator=4
	,eGoBackToMainMenu=5};


	static void _GoBackToMainMenu()
	{
		cout << "\nPress Any Key To Go Back To Currency Exchane Menu......";
		system("pause>0");
		ShowCurrencyExchaneScreen();
	}

	static void _PrintCurrencyExchangeMenu()
	{
		cout << "\n\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(7) << "   Main Menu";
		cout << "\n" << clsUtil::Tabs(5) << "================================================\n";
		cout << "\n" << clsUtil::Tabs(5) << " [1] Show Currencies List.";
		cout << "\n" << clsUtil::Tabs(5) << " [2] Find Currency.";
		cout << "\n" << clsUtil::Tabs(5) << " [3] Update Currency Rate.";
		cout << "\n" << clsUtil::Tabs(5) << " [4] Currency Calculator.";
		cout << "\n" << clsUtil::Tabs(5) << " [5] Go Back To Main Menu.";
		cout << "\n\n" << clsUtil::Tabs(5) << "================================================\n";

	}

	static enCurrencyExchangeMenuOpstions _ReadOption()
	{
		short Op = 0;
		Op = clsValidateInput::ReadShortNumberInRange(1, 5, "\n" + clsUtil::Tabs(5) + "Choose What You Want To Do [1 To 5]: ");
		return (enCurrencyExchangeMenuOpstions)Op;
	}

	static void _ShowCurrenciesListScreen()
	{
		//cout << "\nCurrencies List Screen Will Be Here:)";
		clsCurennciesListScreen::ShowCurrenciesListScreen();
	}

	static void _ShowFindCurrencyScreen()
	{
		//cout << "\nFind Currency Screen Will Be Here";
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _ShowUpdateCurrencyRateScreen()
	{
		//cout << "\nUpdate Currecny Rate Screen Will Be Here";
		clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
	}

	static void _ShowCurrencyCalaculatorScreen()
	{
		//cout << "\nCurrency Calculator Screen Will Be Here";
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	static void _PerformeOption(enCurrencyExchangeMenuOpstions Op)
	{
		switch (Op)
		{
		case enCurrencyExchangeMenuOpstions::eShowCurrenciesList:
		{
			system("cls");
			_ShowCurrenciesListScreen();
			_GoBackToMainMenu();
			break;
		}
		case enCurrencyExchangeMenuOpstions::eFindCurrency:
		{
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToMainMenu();
			break;

		}
		case enCurrencyExchangeMenuOpstions::eUpdateCurrencyRate:
		{
			system("cls");
			_ShowUpdateCurrencyRateScreen();
			_GoBackToMainMenu();
			break;

		}

		case enCurrencyExchangeMenuOpstions::eCurrencyCalaculator:
		{
			system("cls");
			_ShowCurrencyCalaculatorScreen();
			_GoBackToMainMenu();
			break;
		}
		case enCurrencyExchangeMenuOpstions::eGoBackToMainMenu:
		{
		}
		}

	
	}

public:

	static void ShowCurrencyExchaneScreen()
	{
		system("cls");
		clsScreen::DrawScreenHeader("Currency Main Screen");
		_PrintCurrencyExchangeMenu();
		_PerformeOption(_ReadOption());
	}

};

