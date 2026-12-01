#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsValidateInput.h"
using namespace std;

class clsFindCurrencyScreen:protected clsScreen
{
private:

	static 	void _PrintCurrencyCard(clsCurrency Currency,string Title = "Currency Card")
	{
		cout << "\n_____________________________\n";
		cout << "    " << Title;
		cout << "\n_____________________________";
		cout << "\nCountry Name      : " << Currency.CountryName;
		cout << "\nCurrency Name     : " << Currency.CurrencyName;
		cout << "\nCurrency Code     : " << Currency.CurrencyCode;
		cout << "\nCurrency Rate(1$) : " << Currency.Rate;
		cout << "\n_____________________________\n";

	}

	static void _ShowResult(clsCurrency Currency)
	{
		if (!clsCurrency::IsCurrencyExist(Currency.CurrencyCode))
		{
			cout << "\nCurrecy Was No Found :(";
		}
		else
		{
			_PrintCurrencyCard(Currency);
		}
	}
	
	static void _FindCurrency()
	{
		short SearchChose = 0;
		SearchChose = clsValidateInput::ReadShortNumberInRange(1, 2, "\nFind By [1]:Code Or [2] Country ??: ");
		if (SearchChose == 1)
		{
			string CurrencyCode = clsValidateInput::ReadString(0, "\nEnter The Code For The Currency That You Are Looking For: ");
			clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
			_ShowResult(Currency);

		}
		else if (SearchChose == 2)
		{

			string CountryName = clsValidateInput::ReadString(0, "\nEnter The Name Of The Country For The Currency That You Are Looking For: ");
			clsCurrency Currency = clsCurrency::FindByCountryName(CountryName);
			_ShowResult(Currency);

		}
	}


public:

	static void ShowFindCurrencyScreen()
	{
		clsScreen::DrawScreenHeader("Find Currency Screen");
		_FindCurrency();
	}

};

