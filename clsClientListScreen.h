#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"

using namespace std;

class clsClientListScreen:protected clsScreen
{
private:
	

	static void _PrintClientLine(clsBankClient Client)
	{
		cout << "\n" << "| " << setw(18) << left << Client.AccountNumber;
		cout << "| " << setw(28) << left << Client.FullName();
		cout << "| " << setw(20) << left << Client.Email;
		cout << "| " << setw(18) << left << Client.PhoneNumber;
		cout << "| " << setw(18) << left << Client.PinCode;
		cout << "| " << setw(10) << left << fixed << setprecision(2) << Client.AccountBalance << "  $";

	}

	

	

public:

	static void ShowClientsListScreen()
	{
		system("cls");
		if (clsScreen::DrawPermissionDeniedHeader(clsUser::pShowClientsList))
			return;

		vector<clsBankClient> _vClients = clsBankClient::GetBankClientsList();
		size_t ClientsSize = _vClients.size();
		string Title = "Client List Screen";
		string SubTitle = "( " + to_string(_vClients.size()) + " ) Client(s).";
		clsScreen::DrawScreenHeader(Title,SubTitle);
		

		cout << "\n_______________________________________________________________________________________________________________________________\n";
		cout << "\n" << setw(20) << left << "| AccountNumber";
		cout << setw(30) << left << "| Full Name";
		cout << setw(22) << left << "| Email";
		cout << setw(20) << left << "| Phone Number";
		cout << setw(20) << left << "| Pin Code";
		cout << setw(10) << left << "| Balance";
		cout << "\n_______________________________________________________________________________________________________________________________\n";

		if (ClientsSize == 0)
		{
			cout << "\n" << setw(20) << "\nSorry There Is No Clients For Now :(\n";
		}
		else
		{
			for (clsBankClient C : _vClients)
				_PrintClientLine(C);
		}

		cout << "\n_______________________________________________________________________________________________________________________________\n";
	}

};



