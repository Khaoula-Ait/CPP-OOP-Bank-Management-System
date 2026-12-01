#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"
using namespace std;

class clsUpdateClientScreen:protected clsScreen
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

	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nOk Lets Read The New Info: \n";

		Client.FirstName = clsValidateInput::ReadString(3, "\nEnter First Name: ");
		Client.LastName = clsValidateInput::ReadString(3, "\nEnter Last Name: ");
		Client.Email = clsValidateInput::ReadString(10, "\nEnter Email: ", '@');
		Client.PhoneNumber = clsValidateInput::ReadString(10, "\nEnter Phone Number: ");
		Client.PinCode = clsValidateInput::ReadString(8, "\nEnter PinCode: ");
		Client.AccountBalance = clsValidateInput::ReadFloatNumber("\nEnter Account Balance: ");
	}


	static void _UpdateClient()
	{
		string AccountNumber = "";
		AccountNumber = clsValidateInput::ReadString(4,"\nEnter The Account Number For The Client That You Want To Update: ");
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient With Account Number [ " << AccountNumber << " ] Does Not Exist \nTry Again\n";
			AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You Want To Update: ");
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientCard(Client);

		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Update This Client : ");
		if (toupper(MakeSure) == 'Y')
		{
			_ReadClientInfo(Client);
			MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Apply This Changes : ");
			
			if (toupper(MakeSure) == 'Y')
			{
				cout << "\n......Updating Your Client's Info.......\n\n";
				clsBankClient::enSaveResult SaveResult = Client.Save();
				switch (SaveResult)
				{
				case clsBankClient::svFailfCuzEmptyObject:
					cout << "\nError Update Faild Because The Object Is Empty :(\n";
					break;
				case clsBankClient::svSecceeded:
				{
					cout << "\nUpdate Succeeded :)\n";
					_PrintClientCard(Client);
					break;
				}
				}
			}
			else
			{
				cout << "\nBitch Are You Wasting My Time :< *Fist*\n";
			}

		}
		else
		{
			cout << "\nBitch Are You Wasting My Time :< *Fist*\n";
		}
	}

public:

	static void ShowUpdateClientScreen()
	{
		clsScreen::DrawScreenHeader("Update Client Screen");
		_UpdateClient();
	}

};

