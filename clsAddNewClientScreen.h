#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"

using namespace std;

class clsAddNewClientScreen:protected clsScreen
{
private:

	static void _PrintClientCard(clsBankClient &Client,string Title= "\nClient Card\n")
	{
		cout <<Title ;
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

		Client.FirstName = clsValidateInput<string>::ReadString(3, "\nEnter First Name: ");
		Client.LastName = clsValidateInput::ReadString(3, "\nEnter Last Name: ");
		Client.Email = clsValidateInput::ReadString(10, "\nEnter Email: ", '@');
		Client.PhoneNumber = clsValidateInput::ReadString(10, "\nEnter Phone Number: ");
		Client.PinCode = clsValidateInput::ReadString(8, "\nEnter PinCode: ");
		Client.AccountBalance = clsValidateInput::ReadFloatNumber("\nEnter Account Balance: ");
	}
	
	static void _AddNewClient()
	{
		string AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You Want To Add: ");
		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient With Account Number [ " << AccountNumber << " ] Already Exist \nTry Again\n";
			AccountNumber = clsValidateInput::ReadString(4, "\nEnter The Account Number For The Client That You Want To Add: ");
		}

		clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);
		_ReadClientInfo(Client);

		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Add This Client To The Bank: ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\nAdding Your Client........\n";
			clsBankClient::enSaveResult SaveResult = Client.Save();

			switch (SaveResult)
			{
			case clsBankClient::enSaveResult::svFailfCuzEmptyObject:
			{
				cout << "\nAdding Faild Cuz The Object is Empty:(\n";
				break;
			}

			case clsBankClient::enSaveResult::eFaildCuzAccountExist:
			{
				cout << "\nAdding Faild Cus The Object Already Exist :(\n";
				break;
			}

			case clsBankClient::enSaveResult::svSecceeded:
			{
				cout << "\nAdding Secceeded :) You Can Find The Client In The Bank\n";
				_PrintClientCard(Client);
				break;
			}

			}

		}
		else
		{
			cout << "\nSo You Are Wasting My Time Huh???\n";
		}
	}
public:

	static void ShowAddNewClientScreen()
	{
		system("cls");
		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pAddNewClient))
			return;

		clsScreen::DrawScreenHeader("Add New Client Screen");
		_AddNewClient();
	}
};

