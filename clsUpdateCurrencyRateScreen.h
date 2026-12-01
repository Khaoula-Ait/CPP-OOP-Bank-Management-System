#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsValidateInput.h"

using namespace std;

class clsUpdateCurrencyRateScreen:protected clsScreen
{
private:
	static 	void _PrintCurrencyCard(clsCurrency Currency, string Title = "Currency Card")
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

	static float _ReadRate()
	{
		float NewRate = clsValidateInput::ReadAPositiveFloat("\nEnter The New Rate: ");
		return NewRate;
	}

	static void _UpdateCurrencyRate()
	{
		string CurrencyCode = clsValidateInput::ReadString(0, "\nEnter The Code For The Currecny That You Want To Update: ");
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrecy With Code [ " << CurrencyCode << " ] Does Not Exist\nTry Again \n";
			CurrencyCode = clsValidateInput::ReadString(0, "\nEnter The Code For The Currecny That You Want To Update: ");
		}
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
		_PrintCurrencyCard(Currency);
		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Update The Rate: ");
		if (toupper(MakeSure) == 'Y')
		{
			float NewRate = _ReadRate();
			cout << "\n.......Updating The Rate.....\n";
	
			if (Currency.UpdateRate(NewRate))
			{
				cout << "\nRate Updated Seccussefully :)";
				cout << "\nCurrecy Info After Update Become : \n";
				_PrintCurrencyCard(Currency);
			}
			else
			{
				cout << "\nError!!!Updating Rate Failed :(";
			}

		}
		else
		{
			cout << "\nOk Good Bey Then:(";
		}

	}

public:

	static void ShowUpdateCurrencyRateScreen()
	{
		clsScreen::DrawScreenHeader("Update Currency Screen");
		_UpdateCurrencyRate();
	}
};

