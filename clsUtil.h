#pragma once
#include<iostream>
#include<cstdlib>
#include"clsDate.h"

using namespace std;


class clsUtil
{

public:

	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

	enum enCharacterType { eCapital = 1, eSmall = 2, eDigit = 3, eSpecial = 4, eMix = 5 };

	static short GenerateARandomNumberInRange(short From, short To)
	{
		return ((rand() % (To - From + 1)) + From);
	}

	static char GenerateARandomCharacter(enCharacterType Char)
	{
		if (Char == enCharacterType::eMix)
			Char = enCharacterType(GenerateARandomNumberInRange(1, 4));

		switch (Char)
		{
		case clsUtil::eCapital:
			return char(GenerateARandomNumberInRange(65, 90));
		case clsUtil::eSmall:
			return char(GenerateARandomNumberInRange(97, 122));
		case clsUtil::eDigit:
			return char(GenerateARandomNumberInRange(48, 57));
		case clsUtil::eSpecial:
			return char(GenerateARandomNumberInRange(33, 47));

		default:
			return char(GenerateARandomNumberInRange(33, 122));

		}
	}

	static string GenerateAWord(enCharacterType Char, short Length)
	{
		string Word = "";
		for (short i = 0; i < Length; i++)
		{
			Word += GenerateARandomCharacter(Char);
		}
		return Word;

	}

	static string GenerateAKey(short PartsNumber = 4, enCharacterType Char = enCharacterType::eCapital)
	{
		bool IsFirstPart = true;
		string Key = "";

		for (short i = 0; i < PartsNumber; i++)
		{
			if (!IsFirstPart)
				Key += "-";
			Key += GenerateAWord(Char, 4);
			IsFirstPart = false;
		}
		return Key;
	}

	static void FillArrayWithRandomNumbers(int Arr[100], short Length, int From, int To)
	{
		for (short i = 0; i < Length; i++)
		{
			Arr[i] = GenerateARandomNumberInRange(From, To);
		}
	}

	static void FillArrayWithRandomWords(string Arr[100], short Length, short WordLength, enCharacterType Char = enCharacterType::eCapital)
	{
		for (short i = 0; i < Length; i++)
		{
			Arr[i] = GenerateAWord(Char, WordLength);
		}
	}

	static void FillArrayWithKeys(string Arr[100], short NumberOfKeys, short NumberOfParts, enCharacterType Char = enCharacterType::eCapital)
	{
		for (short i = 0; i < NumberOfKeys; i++)
		{
			Arr[i] = GenerateAKey(NumberOfParts, Char);
		}
	}

	static void GenerateKeys(short NumberOfKeys, short NumberOfParts, enCharacterType Char = enCharacterType::eCapital)
	{
		string Arr[100];
		FillArrayWithKeys(Arr, NumberOfKeys, NumberOfParts, Char);
		for (short i = 0; i < NumberOfKeys; i++)
		{
			cout << "\nKey [ " << i + 1 << "]: " << Arr[i];
		}

	}
	
	static void Swap(int& Num1, int& Num2)
	{
		int Temp = 0;
		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;

	}
	static void Swap(float& Num1, float& Num2)
	{
		float Temp = 0;
		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}
	static void Swap(double& Num1, double& Num2)
	{
		double Temp = 0;
		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}
	static void Swap(bool& B1, bool& B2)
	{
		bool BTemp = false;
		BTemp = B1;
		B1 = B2;
		B2 = B1;
	}
	static void Swap(char& C1, char& C2)
	{
		char CharTemp = 'c';
		CharTemp = C1;
		C1 = C2;
		C2 = CharTemp;
	}
	static void Swap(string& S1, string& S2)
	{
		string STemp = "";
		STemp = S1;
		S1 = S2;
		S2 = STemp;
	}
	static void Swap(clsDate& Date1, clsDate& Date2)
	{
		clsDate::SwapDates(Date1, Date2);
	}

	static void ShuffleAnArray(int Arr[100], short Length)
	{
		for (short i = 0; i < Length; i++)
		{
			Swap(Arr[GenerateARandomNumberInRange(1, Length) - 1], Arr[GenerateARandomNumberInRange(1, Length) - 1]);
		}
	}

	static void ShuffleAnArray(string Arr[100], short Length)
	{
		for (short i = 0; i < Length; i++)
		{
			Swap(Arr[GenerateARandomNumberInRange(1, Length) - 1], Arr[GenerateARandomNumberInRange(1, Length) - 1]);
		}
	}

	static string Tabs(short NumberOfTabs)
	{
		string Tabs= "";
		for (short i = 0; i < NumberOfTabs; i++)
		{
			Tabs = Tabs + "\t";
		}
		return Tabs;
	}

	static string  EncryptAText(string Text, short Key)
	{
		for (short i = 0; i < Text.length(); i++)
		{
			Text[i] = char(int(Text[i]) + Key);
		}
		return Text;
	}

	static string  DeccryptAText(string Text, short Key)
	{
		for (short i = 0; i < Text.length(); i++)
		{
			Text[i] = char(int(Text[i]) - Key);
		}
		return Text;
	}

	static string ConvertFromNumToText(long long  Num)
	{
		int Abs = 0;
		Abs = abs(Num);

		if (Abs == 0)
			return "Zero";

		if (Abs >= 1 && Abs <= 19)
		{
			string SNum[] = { "","One","Tow","Three","Four","Five","Six","Seven","Eight","Nine"
			,"Ten","Eleven","Twelve","Thirteen","Fourteen","Fifteen","Sixteen","SevenTeen","Eighteen","Nineteen" };
			return SNum[Abs] + " ";
		}

		if (Abs >= 20 && Abs <= 99)
		{
			string SNum[] = { "","", "Twenty","Thirty","Fourty","Fifty","Sixty","Seventy","Eighty","Ninty" };
			return SNum[Abs / 10] + " " + ConvertFromNumToText(Num % 10);
		}

		if (Abs >= 100 && Abs <= 999)
		{
			return " One Hundred " + ConvertFromNumToText(Num % 100);
		}

		if (Abs >= 1000 && Abs <= 999999)
			return ConvertFromNumToText(Num / 1000) + " Thousand " + ConvertFromNumToText(Num % 1000);

		if (Abs >= 1000000 && Abs <= 999999999)
			return ConvertFromNumToText(Num / 1000000) + " Million " + ConvertFromNumToText(Num % 1000000);

		if (Abs > 1000000000 && Abs <= 999999999999)
		{
			return ConvertFromNumToText(Num / 1000000000) + " Billion " + ConvertFromNumToText(Num % 1000000000);
		}
	}

};

