#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"
#include<vector>
using namespace std;


class clsTransferScreen:protected clsScreen
{
private:

	static void _PrintClientCard(clsBankClient& Client, string Title = "\nClient Card\n")
	{
		cout << Title;
		cout << "\n_________________________________\n";
		cout << "\nFull Name        : " << Client.FullName();		
		cout << "\nAccount Number   : " << Client.AccountNumber;
		cout << "\nAccount Balance  : " << Client.AccountBalance;
		cout << "\n_________________________________\n";
	}

	static clsBankClient _GetBankClientToTranfer(string Message)
	{
		
		string AccountNumberFrom = "";
		AccountNumberFrom = clsValidateInput::ReadString(4, Message);
		while (!clsBankClient::IsClientExist(AccountNumberFrom))
		{
			cout << "\nClient With AccountNumber [ " << AccountNumberFrom << " ] Does Not Exist\nTry Again\n";
			AccountNumberFrom = clsValidateInput::ReadString(4, Message);
		}

		clsBankClient Client = clsBankClient::Find(AccountNumberFrom);
		return Client;
	}
	
	static void _Transfer()
	{
		clsBankClient SourceClient;
		clsBankClient DestinationClient;
		bool SameClientFalg = false;
		do {
			 SourceClient = _GetBankClientToTranfer("\nEnter The Account Number For The Client That You Want To Transfer From: ");
			_PrintClientCard(SourceClient);

			 DestinationClient = _GetBankClientToTranfer("\nEnter The Account Number For The Client That You Want To Transfer To: ");
			
			 SameClientFalg = SourceClient.AccountNumber == DestinationClient.AccountNumber;
			 if (SameClientFalg)
			 {
				 cout << "\nYou Can Not Transfer From And To The Same Account :(\nTry Again :";
				 continue;
			 }
			 
			 _PrintClientCard(DestinationClient);
		
		} while (SameClientFalg);

		float Amount = clsValidateInput::ReadAPositiveFloat("\nEnter The Amount That You Want To Transfer: ");

		while (Amount > SourceClient.AccountBalance)
		{
			cout << "\nThe Amount You Entered Excceeds " << SourceClient.AccountNumber << " Full Balance \nTry Again";
			Amount = clsValidateInput::ReadAPositiveFloat("\nEnter The Amount That You Want To Transfer: ");
		}

		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Performe This Transaction {Y/N}? : ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\n.....Transfering.....\n";
			//if (ClientToTransferFrom.Withdraw(Amount) && ClientToTransferTo.Deposit(Amount))
			if(SourceClient.Transfer(Amount,DestinationClient))
			{
				cout << "\nTransfer Done Seccessfully :)";
				_PrintClientCard(SourceClient);
				_PrintClientCard(DestinationClient);

			}
			else
			{
				cout << "\nError !!!!!!Transfer Faild :(";
				cout << "\nThe Amount You Entered Excceeds " << SourceClient.AccountNumber << " Full Balance \nTry Again";

			}

		}
		else
		{
			cout << "\nOk Good Bey :(";
		}
	}

public:

	static void ShowTransferScreen()
	{
		clsScreen::DrawScreenHeader("Transfer Screen");
		_Transfer();
	}
};

