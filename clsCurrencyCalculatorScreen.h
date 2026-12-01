#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsCurrency.h"
using namespace std;

class clsCurrencyCalculatorScreen:protected clsScreen
{
private:
	static 	void _PrintCurrencyCard(clsCurrency Currency, string Title = "")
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

	static clsCurrency _GetCurrency(string Message)
	{
		string CurrencyCode = clsValidateInput::ReadString(0, Message);
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrecy With Code [ " << CurrencyCode << " ] Does Not Exist\nTry Again \n";
			CurrencyCode = clsValidateInput::ReadString(0, Message);
		}
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
		return Currency;
	}

	static void _PrintCalculationResult(clsCurrency CurrencyFrom, clsCurrency CurrencyTo, float Amount)
	{
		
		_PrintCurrencyCard(CurrencyFrom,"\nConvert From: ");
		float AmounInDolors = CurrencyFrom.ConvertToUSD(Amount);

		cout<<"\n"<<Amount<<" "<<CurrencyFrom.CurrencyCode<<" = "<<AmounInDolors<<" USD.";

		if (CurrencyTo.CurrencyCode == "USD")
		{
			return ;
		}
		
		
		_PrintCurrencyCard(CurrencyTo, "Convert To: ");
		float AmountInCurrencyTo = CurrencyFrom.ConvertToAnotherCurrency(Amount, CurrencyTo);

		cout << "\n" << AmounInDolors << " USD " << " = " << AmountInCurrencyTo << CurrencyTo.CurrencyCode;
		
		

	}

	static void _CurrencyCalculator()
	{
		clsCurrency CurrencyFrom = _GetCurrency("\nEnter The Currency Code That You Want To Convert From:  ");
		clsCurrency CurrencyTo = _GetCurrency("\nEnter The Currency Code That You Want To Convert To:  ");
		float Amount = clsValidateInput::ReadAPositiveFloat("\nEnter The Amount That You Want To Convert : ");
		_PrintCalculationResult(CurrencyFrom, CurrencyTo, Amount);
	}


public:

	static void ShowCurrencyCalculatorScreen()
	{
		char Continue = 'Y';
		do {
			system("cls");
			clsScreen::DrawScreenHeader("Currency Calculator Screen");
			_CurrencyCalculator();

			Continue = clsValidateInput::ReadSpecificCharacters("\nDo You Want To Do Another Conversion: ", 'Y', 'N');
		} while (toupper(Continue) == 'Y');

	}

};

