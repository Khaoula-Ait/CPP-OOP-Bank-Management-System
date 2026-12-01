#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include"clsString.h"
using namespace std;

const string FileName = "Currencies.txt";

class clsCurrency
{
private:
	enum enMode{eEmpty=1,eUpdate=2};

	enMode _Mode = eEmpty;
	string _CountryName = "";
	string _CurrencyCode = "";
	string _CurrencyName = "";
	float  _Rate = 0;

	static clsCurrency _ConvertFromLineToCurrencyObject(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		return clsCurrency(enMode::eUpdate,vLine[0],vLine[1],vLine[2],stof(vLine[3]));

	}

	static string _ConvertFromCurrencyObjectToLine(clsCurrency Currency, string Del="#//#")
	{
		string Line = "";
		Line += Currency.CountryName + Del;
		Line += Currency.CurrencyCode + Del;
		Line += Currency.CurrencyName + Del;
		Line += to_string(Currency.Rate);
		return Line;
	}

	static vector<clsCurrency>_LoadFromFileToVectorCurrency(string FileName)
	{
		vector<clsCurrency>vCurrencies;
		fstream MyFile;
		MyFile.open(FileName, ios::in);
		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				vCurrencies.push_back(_ConvertFromLineToCurrencyObject(Line));
			}
			MyFile.close();
		}
		return vCurrencies;
	}

	static void _SaveDataToFile(vector<clsCurrency>vCurrencies, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsCurrency Currency : vCurrencies)
			{
				Line = _ConvertFromCurrencyObjectToLine(Currency);
				MyFile << Line << "\n";
			}
			MyFile.close();
		}
	}

	static clsCurrency _GetEmptyCurrency()
	{
		return clsCurrency(enMode::eEmpty, "", "", "", 0);
	}

	void _Update()
	{
		vector<clsCurrency>vCurrencies = _LoadFromFileToVectorCurrency(FileName);
		for (clsCurrency &Currency : vCurrencies)
		{
			if (Currency.CountryName == this->CountryName || Currency.CurrencyCode == this->CurrencyCode)
			{
				Currency = *this;
				break;
			}
		}
		_SaveDataToFile(vCurrencies, FileName);
	}
	
	void _UpdateRate(float UpdatedRate)
	{
		vector<clsCurrency>vCurrencies = _LoadFromFileToVectorCurrency(FileName);
		for (clsCurrency &Currency : vCurrencies)
		{
			if (Currency.CountryName == this->CountryName || Currency.CurrencyCode == this->CurrencyCode)
			{
				Currency._Rate = UpdatedRate;
				break;
			}
		}
		_SaveDataToFile(vCurrencies,FileName);
	}


public:

	clsCurrency(enMode Mode, string CountryName, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_CountryName = CountryName;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	//Getters 
	string GetCountryName()
	{
		return _CountryName;
	}
	__declspec(property(get = GetCountryName))string CountryName;

	string GetCurrencyCode()
	{
		return _CurrencyCode;
	}
	__declspec(property(get = GetCurrencyCode))string CurrencyCode;

	string GetCurrencyName()
	{
		return _CurrencyName;
	}
	__declspec(property(get = GetCurrencyName))string CurrencyName;

	float GetRate()
	{
		return _Rate;
	}
	__declspec(property(get = GetRate))float Rate;

	/*void UpdateRate(float UpdatedRate)
	{
		_Rate = UpdatedRate;
	}*/

	bool IsEmpty()
	{
		return (_Mode == enMode::eEmpty);
	}

	static clsCurrency FindByCountryName(string CountryName)
	{
		CountryName = clsString::UpperAllLettersInString(CountryName);
		vector<clsCurrency>vCurrencies = _LoadFromFileToVectorCurrency(FileName);

		for (clsCurrency C : vCurrencies)
		{
			if (clsString::UpperAllLettersInString(C.CountryName) == CountryName)
			{
				return C;
			}
		}
		return _GetEmptyCurrency();
	}

	static clsCurrency FindByCurrencyCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllLettersInString(CurrencyCode);
		vector<clsCurrency>vCurrencies = _LoadFromFileToVectorCurrency(FileName);

		for (clsCurrency C : vCurrencies)
		{
			if (C.CurrencyCode == CurrencyCode)
			{
				return C;
			}
		}
		return _GetEmptyCurrency();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		return !(FindByCurrencyCode(CurrencyCode).IsEmpty());
	}

	


	bool UpdateRate(float UpdatedRate)
	{
		switch (_Mode)
		{
		case enMode::eEmpty:

			return false;

		case enMode::eUpdate:
		{
			
			//_UpdateRate(UpdatedRate);
			this->_Rate = UpdatedRate;
			_Update();
			return true;
		}
		}
		return false;
	}

	static vector<clsCurrency>GetCurrenciesList()
	{
		return _LoadFromFileToVectorCurrency(FileName);
	}

	float ConvertToUSD(float Amount)
	{
		return (float)(Amount / this->_Rate);
	}

	float ConvertToAnotherCurrency(float Amount, clsCurrency CurrencyTo)
	{
		float AmountInUSD = ConvertToUSD(Amount);
		if (CurrencyTo.CurrencyCode == "USD")
		{
			return AmountInUSD;
		}

		return (float)(AmountInUSD * CurrencyTo.GetRate());
	}

};

