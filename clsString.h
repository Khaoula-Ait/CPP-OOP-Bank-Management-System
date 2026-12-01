#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<cctype>
using namespace std;


class clsString
{
private:

	string _Value = "";

public:

	clsString() {}

	clsString(string Value)
	{
		_Value = Value;
	}


	// Getters   &    Setters
	string GetValue()
	{
		return _Value;
	}
	void SetValue(string Value)
	{
		_Value = Value;
	}
	__declspec(property(get = GetValue, put = SetValue))string Value;


	//   Functions


	//     L  E  N  G  T  H 
	static short KayLength(string S)
	{
		char* P = &S[0];
		short L = 0;
		while (*P != '\0')
		{
			P = &S[++L];

		}
		return L;

	}
	short KayLength()
	{
		return KayLength(_Value);
	}

	static short Length1(string S)
	{
		short L = 0;
		while (S[L] != '\0')
		{
			L++;
		}
		return L;
	}
	short Length1()
	{
		return Length1(_Value);
	}

	static short Length2(string S)
	{
		const char* P = S.c_str();
		short L = 0;

		while (*P != '\0')
		{
			L++;
			P++;
		}
		return L;
	}
	short Length2()
	{
		return Length2(_Value);
	}


	static string ReadString(string Message = "\nEnter A String: ")
	{
		string S = "";
		cout << Message;
		cin.ignore(1, '\n');
		getline(cin, S);
		while (S.empty())
		{
			cout << Message;
			cin.ignore(1, '\n');
			getline(cin, S);
		}
		return S;

	}




	static void PrintFirstLetterOfEachWord(string S)
	{
		bool IsFirstLetter = true;
		cout << "\nThe First Letter Of Each String Is : ";
		for (short i = 0; i < S.length(); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				cout << "  " << S[i];
			}

			IsFirstLetter = (S[i] == ' ');
		}
	}
	void PrintFirstLetterOfEachWord()
	{
		PrintFirstLetterOfEachWord(_Value);
	}

	// Upper   Lower


	static string UpperFirstLetterOfEachWord(string& S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = toupper(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
	string UpperFirstLetterOfEachWord()
	{
		return  UpperFirstLetterOfEachWord(_Value);
	}


	static string LowerFirstLetterOfEachWord(string& S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = tolower(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
	string LowerFirstLetterOfEachWord()
	{
		return  LowerFirstLetterOfEachWord(_Value);
	}

	static string UpperAllLettersInString(string S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = toupper(S[i]);
		}
		return S;
	}
	string UpperAllLettersInString()
	{
		return UpperAllLettersInString(_Value);
	}


	static string LowerAllLettersInString(string& S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = tolower(S[i]);
		}
		return S;
	}
	string LowerAllLettersInString()
	{
		return LowerAllLettersInString(_Value);
	}

	static char InvertCharacterCase(char C)
	{
		return islower(C) ? toupper(C) : tolower(C);
	}

	static string InvertAllCharactersCase(string S)
	{
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (S[i] != ' ')
				S[i] = InvertCharacterCase(S[i]);
		}
		return S;
	}
	string InvertAllCharactersCase()
	{
		return InvertAllCharactersCase(_Value);
	}

	static short CountSmallLetters(string S)
	{
		short SmallLettersCounter = 0;
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (islower(S[i]))
				SmallLettersCounter++;
		}
		return SmallLettersCounter;
	}
	short CountSmallLetters()
	{
		return  CountSmallLetters(_Value);
	}


	static short CountCapitalLetters(string S)
	{
		short CapitalLettersCounter = 0;
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (isupper(S[i]))
				CapitalLettersCounter++;
		}
		return CapitalLettersCounter;
	}
	short CountCapitalLetters()
	{
		return  CountCapitalLetters(_Value);
	}

	static short CountAllLettersInString(string S)
	{
		short LettersCounter = 0;
		for (short i = 0; i < Length2(S); i++)
		{
			if (S[i] != ' ')
				LettersCounter++;
		}
		return LettersCounter;
	}
	short CountAllLettersInString()
	{
		return  CountAllLettersInString(_Value);
	}

	static char ReadCharacter(string Message)
	{
		char C = 'b';
		cout << Message;
		cin >> C;
		return C;
	}

	static short CountLetterInString(string S, char C, bool MatchCase = true)
	{
		short CharacterFrequencyCounter = 0;
		for (short i = 0; i < Length2(S); i++)
		{
			if (MatchCase)
			{
				if (S[i] == C)
					CharacterFrequencyCounter++;
			}
			else
			{
				if (toupper(S[i]) == toupper(C))
					CharacterFrequencyCounter++;
			}

		}
		return CharacterFrequencyCounter;
	}

	static bool IsVowel(char C)
	{
		C = tolower(C);
		/*char Vowels[6] = { 'e','y','u','i','o','a' };
		for (short i = 0; i < 6; i++)
		{
			return C == Vowels[i];
		}*/

		return (C == 'e' || C == 'y' || C == 'u' || C == 'i' || C == 'o' || C == 'a');
	}

	static void PrintAllVowelsInString(string S)
	{
		cout << "\n All Vowels In The String is: ";
		for (short i = 0; i < Length2(S); i++)
		{
			if (IsVowel(S[i]))
				cout << "  " << S[i];
		}
	}
	void PrintAllVowelsInString()
	{
		PrintAllVowelsInString(_Value);
	}

	static short  CountAllVowelsInString(string S)
	{
		short VowelsCounter = 0;
		cout << "\n All Vowels In The String is: ";
		for (short i = 0; i < Length2(S); i++)
		{
			if (IsVowel(S[i]))
				VowelsCounter++;
		}
		return VowelsCounter;
	}
	short CountAllVowelsInString()
	{
		return CountAllVowelsInString(_Value);
	}


	static void PrintEachWordInString(string S)
	{
		string Word = "";
		bool IsFirstLetter = true;
		bool IsLastLetter = false;
		cout << "\nPrinting Each Word In The String: ";

		for (short i = 0; i < clsString::Length2(S); i++)
		{
			while (IsFirstLetter && S[i] != ' ')
			{
				Word += S[i];
				i++;
				if (IsLastLetter = (S[i + 1] == ' ') || i == S.length())
					break;

			}
			if (Word != "")
				cout << "\n" << Word;
			Word = "";
			IsFirstLetter = (S[i] == ' ');
		}
	}
	void PrintEachWordInString()
	{
		PrintEachWordInString(this->_Value);
	}

	static void PrintEachWordInString2(string S, string Del = " ")
	{
		cout << "\nPrinting Each Word In The String: ";

		string Word = "";
		int Pos = 0;

		while ((Pos = S.find(Del)) != std::string::npos)
		{
			Word = S.substr(0, Pos);
			if (Word != "")
				cout << "\n" << Word;

			S.erase(0, Pos + Del.length());
		}
		if (S != "")
			cout << "\n" << S;

	}
	void PrintEachWordInString2(string Del = " ")
	{
		PrintEachWordInString2(_Value, Del);
	}

	static void PrintEachWordInString3(string S, string Del = " ")
	{
		int Start = 0, End = 0;
		string Word = "";
		cout << "\nThe Words In Your String Are: \n";

		while ((End = S.find(Del, Start)) != std::string::npos)
		{
			Word = S.substr(Start, End - Start);
			if (Word != " ")
				cout << "\n" << Word;

			Start = End + Del.length();
		}

		if (Start < S.length())
		{
			Word = S.substr(Start, S.length() - Start);
			cout << Word;
		}

	}

	void PrintEachWordInString3(string Del = " ")
	{
		PrintEachWordInString3(_Value, Del);
	}

	static short CountEachWordInString(string S, string Del = " ")
	{
		short WordCounter = 0;
		string Word = "";
		short Pos = 0;
		while ((Pos = S.find(Del)) != std::string::npos)
		{
			Word = S.substr(0, Pos);
			if (Word != "")
				WordCounter++;

			S.erase(0, Pos + Del.length());
		}
		if (S != "")
			WordCounter++;
		return WordCounter;


	}
	short CountEachWordInString(string Del = " ")
	{
		return CountEachWordInString(_Value, Del);
	}

	static vector<string>Split(string S, string Del = " ")
	{
		string Word = "";
		short Pos = 0;
		vector<string>vWords;
		while ((Pos = S.find(Del)) != std::string::npos)
		{
			Word = S.substr(0, Pos);
			if (Word != "")
				vWords.push_back(Word);
			S.erase(0, Pos + Del.length());
		}
		if (S != "")
			vWords.push_back(S);
		return vWords;
	}
	vector<string>Split(string Del = " ")
	{
		return Split(_Value, Del);
	}

	

	static string TrimLeft(string S)
	{
		for (short i = S.length() - 1; i >= 0; i--)
		{
			if (S[i] != ' ')
				return (S.substr(0, i));
		}
	}
	string TrimLeft()
	{
		return TrimLeft(_Value);
	}

	static string TrimRight(string S)
	{
		for (short i = 0; i < S.length(); i++)
		{
			if (S[i] != ' ')
				return (S.substr(i, S.length()));
		}
	}
	string TrimRight()
	{
		return TrimRight(_Value);
	}

	static string Trim(string S)
	{
		return (TrimLeft(TrimRight(S)));
	}
	string Trim()
	{
		return Trim(_Value);
	}

	static string JoinString(vector<string>vWords, string Del = " ")
	{
		string S = "";
		vector<string>::iterator Iter = vWords.begin();
		bool IsFirstWord = true;
		for (Iter; Iter != vWords.end(); Iter++)
		{
			if (!IsFirstWord)
				S += Del;
			S += *Iter;
			IsFirstWord = false;
		}
		return S;// (S.substr(0, S.length() - Del.length()));
	}

	static string JoinString(string Arr[100], short ArrayLength, string Del = " ")
	{
		string S = "";
		bool IsFirstLetter = true;
		for (short i = 0; i < ArrayLength; i++)
		{
			if (!IsFirstLetter)
				S += Del;
			S += Arr[i];

			IsFirstLetter = false;
		}
		return S;  //.substr(0, S.length() - Del.length());
	}

	static string ReverseString(string S, string Del = " ")
	{
		string Reversed = "";
		vector<string> vS = Split(S, Del);

		bool IsFirstWord = true;

		// Use reverse iterator to avoid pointer math
		for (auto Iter = vS.rbegin(); Iter != vS.rend(); ++Iter)
		{
			if (!IsFirstWord)
				Reversed += Del;

			Reversed += *Iter;
			IsFirstWord = false;
		}

		return Reversed;
	}
	string ReverseString(string Del = " ")
	{
		return ReverseString(_Value, Del);
	}

	static string ReplaceWord(string S, string WordToReplace, string WordToReplaceTo)
	{
		return S.replace(S.find(WordToReplace), WordToReplace.length(), WordToReplaceTo);
	}
	string ReplaceWord(string WordToReplace, string WordToReplaceTo)
	{
		return ReplaceWord(_Value, WordToReplace, WordToReplaceTo);
	}

	static string CostumReplaceWord(string S, string WordToReplace, string WordToReplaceTo, bool MatchCase = true)
	{
		vector<string>vS = Split(S, "#//#");
		for (string& Word : vS)
		{
			if (MatchCase)
			{
				if (Word == WordToReplace)
					Word = WordToReplaceTo;
			}
			else
			{
				if (UpperAllLettersInString(Word) == UpperAllLettersInString(WordToReplace))
					Word = WordToReplaceTo;
			}
		}
		return JoinString(vS, " ");
	}
	string CostumReplaceWord(string WordToReplace, string WordToReplaceTo, bool MatchCase = true)
	{
		return CostumReplaceWord(_Value, WordToReplace, WordToReplaceTo, MatchCase = true);
	}



	static string RemoveAllPunctuation(string S)
	{
		for (short i = 0; i < S.length(); i++)
		{
			if (!ispunct(S[i]))
				S += S[i];
		}
		return S;
	}
	string RemoveAllPunctuation()
	{
		return RemoveAllPunctuation(_Value);
	}

};
