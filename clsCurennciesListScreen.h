#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsUtil.h"
using namespace std;

class clsCurennciesListScreen:protected clsScreen
{
private:

	static void _PrintCurrencyLine(clsCurrency C)
	{
		cout <<"\n" << clsUtil::Tabs(3) << "| " << setw(30) << left << C.CountryName;
		cout << "| " << setw(15) << left << C.CurrencyCode;
		cout << "| " << setw(40) << left << C.CurrencyName;
		cout << "| " << setw(10) << left << C.Rate;
	}

public:

	static void ShowCurrenciesListScreen()
	{
		vector<clsCurrency>vCurrencies = clsCurrency::GetCurrenciesList();
		size_t NumberOfCurrencies = vCurrencies.size();
		string Title = "Currencies List Screen";
		string Subtitle = "( " + to_string(NumberOfCurrencies) + " ) Currencies.";
		clsScreen::DrawScreenHeader(Title, Subtitle);
		cout << "\n" << clsUtil::Tabs(3) << "___________________________________________________________________________________________________________\n";
		cout << clsUtil::Tabs(3) << "| " << setw(30) << left << "Country Name";
		cout << "| " << setw(15) << left << "Curreny Code";
		cout << "| " << setw(40) << left << "Currency Name";
		cout << "| " << setw(10) << left << "Rate/(1$)";
		cout << "\n" << clsUtil::Tabs(3) << "___________________________________________________________________________________________________________\n";

		if (NumberOfCurrencies == 0)
		{
			cout << "\n" << clsUtil::Tabs(5) << "Sorry There Is No Currencies For Now :(";
		}
		else
		{
			for (clsCurrency C : vCurrencies)
			{
				_PrintCurrencyLine(C);
			}
		}
		cout << "\n" << clsUtil::Tabs(3) << "___________________________________________________________________________________________________________\n";

	}
};

