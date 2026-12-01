#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"
using namespace std;

class clsDepositScreen:protected clsScreen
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

	static void _Deposit()
	{
		string AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You want to Depsoit To: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient With Account Number [ " << AccountNumber << " ] Does Not Exist \nTry Again\n";
			AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You want to Depsoit To: ");

		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientCard(Client);
		
		float Amount = 0;
		Amount = clsValidateInput::ReadAPositiveFloat("\nEnter The Amount That You Want To Deposit: ");

		char MakeSure = clsValidateInput::MakeSure();
		if (toupper(MakeSure) == 'Y')
		{
			if (Client._Deposit(Amount))
			{
				cout << "\nDeposit Seccessfull \nThe Balance After Depositing " << Amount << " Become: " << Client.AccountBalance<<" $";
			}
			else
			{
				cout << "\nError!!!!! Deposit Failed";
			}

		}
		else
		{
			cout << "\nYou Pissing Me Off\n";
		}
	}

public:

	static void ShowDepositScreen()
	{
		clsScreen::DrawScreenHeader("Deposit Screen");
		_Deposit();
	}
};

