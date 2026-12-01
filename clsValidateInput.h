#pragma once
#include<iostream>
#include"clsDate.h"

using namespace std;

class clsValidateInput
{
public:

	int  ReadAPositiveNumber(string Message="Enter A Positive Number: ")
	{
		int Num = 0;
		do{
			Num = ReadANumber(Message);
		} while (Num < 0);
		return Num;
	}

	static bool IsNumberInRange(int Num,int  From,int To)
	{
		return (Num >= From && Num <= To);
	}
	

	static bool IsDateBetween(clsDate Date, clsDate DateFrom, clsDate DateTo)
	{
		return
			(
				(clsDate::CompareDate(Date, DateFrom) == clsDate::eEqual
					||
					clsDate::CompareDate(Date, DateFrom) == clsDate::eAfter
					)
				&&
				(clsDate::CompareDate(Date, DateTo) == clsDate::eEqual
					||
					clsDate::CompareDate(Date, DateTo) == clsDate::eBefore
					)
			);
	}
	
	static char ReadCharacter(string Message = "\nEnter A Character: ")
	{
		char Char = 'c';
		cout << Message;
		while ((cin >> Char).fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
			cout << "\nMake Sure The Input Is One charcter: ";

		}
		return Char;
	}

	static char ReadSpecificCharacters(string Message=" ", char C1 = 'Y', char C2 = 'N',bool MatchCase=false)
	{
		char C = 'c';
		C = ReadCharacter(Message);
		while (C != C1 && C != C2)
		{
			cout << "\nYour Input Need to Be Either " << C1 << " Or " << C2;
			C = ReadCharacter(Message);
		}
		return C;
	}
	
	static int ReadANumber(string Message = "\nEnter A Number: ")
	{
		short Num = 0;
		cout << Message;
		while ((cin >> Num).fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
			cout << "\nMake Sure Your Input Is Short : ";
		}
		return Num;
	}
	
	static short ReadANumberInRange(short From, short To, string Message = "\nEnter A Number : ")
	{
		short Num = 0;
		Num = ReadANumber(Message);
		while (!IsNumberInRange(Num, From, To))
		{
			cout << "\nMake Sure Your Number Is Between " << From << " and " << To << "\n";
			Num = ReadANumber(Message);
		}
		return Num;
	}

	static bool ReadABool(string Message = "\nEnter A Bool Value: ")
	{
		bool B = true;
		cout << Message;
		while ((cin >> B).fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
			cout << "\nBool Is Either 1 or 0 :)\n";
			cout << Message;
		}
		return B;
	}

	static int ReadIntegerNumber(string Message = "\nEnter A whole Number: ")
	{
		int Num = 0;
		cout << Message;
		while ((cin >> Num).fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
			cout << "\nMake Sure Your Input Is Constrains of Digits Only: ";
			cout << Message;
		}
		return Num;
	}
	static int ReadIntegerNumberInRange(int From, int To)
	{
		int Num = ReadIntegerNumber();
		while (!IsNumberInRange(Num,From, To))
		{
			cout << "\nMake Sure The Number Is Betwenn " << From << " and " << To << " : ";
			Num = ReadIntegerNumber();
		}
		return Num;
	}



	static string ReadString(int MinLength,string Message = "\nEnter A String: ",char Contains=' ')
	{
		string Input = "";
		cout << Message;
		if (cin.peek() == '\n')cin.ignore();
		getline(cin, Input);
		while (Input.length() <MinLength || (Contains !=' '&&Input.find(Contains) == std::string::npos))
		{
			while (Input.length() < MinLength)
			{
				cout << "\nMake Sure Your Input is Atleast " << MinLength << " Characters: ";
				cout << Message;
				if (cin.peek() == '\n')cin.ignore();
				getline(cin, Input);
			}
			
			while (Contains != ' ' && Input.find(Contains) == std::string::npos)
			{
				cout << "\nMake Sure It Conatains ' " << Contains << " ' ";
				if (cin.peek() == '\n')cin.ignore();
				getline(cin, Input);
			}
		}
		return Input;
	}

	static bool IsValidDate(clsDate Date)
	{
		return clsDate::IsValid(Date);
	}

	static char MakeSure(string Message = "Are You Sure You Wnat To Performe This Task {Y/N}: ")
	{
		char C = 'c';
		C = ReadSpecificCharacters(Message,'Y','N');
		return C;
	}
};

