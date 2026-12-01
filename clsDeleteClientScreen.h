#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"

using namespace std;

class clsDeleteClientScreen:protected clsScreen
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

	static void _DeleteClient()
	{
		string AccountNumber = "";
		AccountNumber = clsValidateInput::ReadString(4, "\nEnter the Account Number For The Client That You Want To Delete: ");
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient With Account Number [ " << AccountNumber << " ] Does Not Exist :(\nTry Again\n";
			AccountNumber = clsValidateInput::ReadString(4, "\nEnter the Account Number For The Client That You Want To Delete: ");
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientCard(Client);
		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Delete This Client {Y,N}:");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\n.....Deleting The Client.....";
			if (Client.Delete())
			{
				cout << "\nClient Deleted Seccessfully :) \n";
				_PrintClientCard(Client);
			}
			else
			{
				cout << "\nDeletion Failed :(";
			}
		}
		else
		{
			cout << "\nYou Bitch Are You Wasting My Time Huh???? *Fist*";
		}
	}
	

public:
	static void ShowDeleteClientScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pDeleteClient))
			return;
		clsScreen::DrawScreenHeader("Delete Client Screen");
		_DeleteClient();
	}
};

