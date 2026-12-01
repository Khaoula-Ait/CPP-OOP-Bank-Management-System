#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"
using namespace std; 

class clsFindClientScreen:protected clsScreen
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

	static void _FindClient()
	{
		string AccountNumber = "";
		AccountNumber = clsValidateInput::ReadString(4,"\nEnter The Account Number For Client That You Are Looking For: ");
		if (clsBankClient::IsClientExist(AccountNumber))
		{
			clsBankClient Client = clsBankClient::Find(AccountNumber);
			cout << "\nClient Found!";
			_PrintClientCard(Client);
		}
		else
		{
			cout << "\nClient Not Found :(\n";
		}
	}
public:

	static void ShowFindClientScreen()
	{

		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pFindClient))
			return;
		clsScreen::DrawScreenHeader("Find Client Screen");
		_FindClient();
			
	}
};

