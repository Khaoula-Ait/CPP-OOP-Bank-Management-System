#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"
using namespace std; 

class clsWithdrawScreen:protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient& Client, string Title = "\nClient Card\n")
	{
		cout << Title;
		cout << "\n_________________________________\n";
		cout << "\nFirst Name       : " << Client.FirstName;
		cout << "\nLast Name        : " << Client.LastName;
		cout << "\nFull Name        : " << Client.FullName();
		cout << "\nEmail            : " << Client.Email;
		cout << "\nPhone Number     : " << Client.PhoneNumber;
		cout << "\nAccount Number   : " << Client.AccountNumber;
		cout << "\nPin Code         : " << Client.PinCode;
		cout << "\nAccount Balance  : " << Client.AccountBalance;
		cout << "\n_________________________________\n";
	}

	static void _Withdraw()
	{
		string AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You want to Withdraw From: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient With Account Number [ " << AccountNumber << " ] Does Not Exist \nTry Again\n";
			AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You want to Withdraw From: ");

		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientCard(Client);

		float Amount = 0;
		Amount = clsValidateInput::ReadFloatNumberInRange(0,Client.AccountBalance,"\nEnter The Amount That You Want To Withdraw From Dont Exceed The Balance "+to_string(Client.AccountBalance)+" : ");

		char MakeSure = clsValidateInput::MakeSure();
		if (toupper(MakeSure) == 'Y')
		{
			if (Client.Withdraw(Amount))
			{
				cout << "\nWihhdraw Seccessfull \nThe Balance After Withdrawing " << Amount << " Become: " << Client.AccountBalance << " $";
			}
			else
			{
				cout << "\nError!!!!! Withdraw Failed";
			}

		}
		else
		{
			cout << "\nYou Pissing Me Off\n";
		}
	}
public:

	static void ShowWithdrawScreen()
	{
		clsScreen::DrawScreenHeader("Withdraw Screen");
		_Withdraw();
	}
};

