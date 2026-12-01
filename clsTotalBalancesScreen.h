#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsBankClient.h"

using namespace std; 

class clsTotalBalancesScreen:protected clsScreen
{
private:



	static void _PrintClientDataForShowTotalBalances(clsBankClient &Client)
	{
		cout << clsUtil::Tabs(4);
		cout<< "| "<<setw(20) <<left << Client.AccountNumber;
		cout <<"| " <<setw(30)<<left<< Client.FullName();
		cout <<"| "<<setw(10) <<left<< fixed << setprecision(2) << Client.AccountBalance << "  $\n";
	
	}


public:

	static void ShowTotalBalancesScreen()
	{
		vector<clsBankClient> _vClients = clsBankClient::GetBankClientsList();
		size_t ClientsSize = _vClients.size();

		clsScreen::DrawScreenHeader("Total Balances Screen",to_string(ClientsSize));
		double TotalBalance = clsBankClient::GetTotalBalances();
		cout<<"\n" << clsUtil::Tabs(4) << "________________________________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(6) << "Balance Client List ( " << ClientsSize << " ) Client(s).\n";
		cout << clsUtil::Tabs(4) << "________________________________________________________________________\n";

		cout << clsUtil::Tabs(4) <<"| "<<setw(20) <<left<< "AccountNumber";
		cout <<"| " << setw(30) << "Full Name";

		cout <<"| "<<setw(10) << "Balance";
		cout <<"\n" << clsUtil::Tabs(4) << "________________________________________________________________________\n";

		if (ClientsSize == 0)
		{
			cout << clsUtil::Tabs(5) << "Sorry There Is No Clients For Now :(\n";
		}
		else
		{
			for (clsBankClient C : _vClients)
			{
				TotalBalance += C.AccountBalance;
				_PrintClientDataForShowTotalBalances(C);
			}
		}
		cout << clsUtil::Tabs(4) << "________________________________________________________________________\n";
		cout << clsUtil::Tabs(5)  << "Total Balance Is " << TotalBalance << " $\n";
		cout << clsUtil::Tabs(5) << "( " << clsUtil::ConvertFromNumToText(TotalBalance) << " )\n";
	}
};
