#pragma once
#include<iostream>
#include"clsScreen.h"
#include<vector>
#include"clsBankClient.h"
#include"clsUtil.h"
using namespace std;

class clsTransferLogScreen:protected clsScreen
{
private:

	static void _PrintTransferLogLine(clsBankClient::stTransferLog TransferLog)
	{
		cout << "\n" << clsUtil::Tabs(2) << "| " << setw(20) << TransferLog.SDate;
		cout << "| " << setw(10) << TransferLog.ClientSourceAccountNumber;
		cout << "| " << setw(10) << TransferLog.ClientDestinationAccountNumber;
		cout << "| " << setw(8) << TransferLog.Amount;
		cout << "| " << setw(10) << TransferLog.ClientSourceBalanceAfter;
		cout << "| " << setw(10) << TransferLog.ClientDestinationBalanceAfter;
		cout << "| " << setw(10) << TransferLog.UserName;
	}

public:

	static void ShowTransferLogScreen()
	{
		vector<clsBankClient::stTransferLog>vTransferLogs = clsBankClient::GetTransferLogList();
		size_t LogsNumber = vTransferLogs.size();
		string Title = "Transfer Logs Screen";
		string Subtitle = "( " + to_string(LogsNumber) + " ) Transfer(s).";

		clsScreen::DrawScreenHeader(Title, Subtitle);

		cout<<"\n" << clsUtil::Tabs(2) << "__________________________________________________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(2) << "| " << setw(20)<<left << "Date/Time";
		cout << "| " << setw(10) << "S.Account";
		cout << "| " << setw(10) << "D.Account";	
		cout << "| " << setw(8) << "Amount";	
		cout << "| " << setw(10) << "S.Balance";
		cout << "| " << setw(10) << "D.Balance";
		cout << "| " << setw(10) << "UserName";
		cout << "\n" << clsUtil::Tabs(2) << "__________________________________________________________________________________________\n";

		if (LogsNumber == 0)
		{
			cout << "\n" << clsUtil::Tabs(2) << "    Sorry There is No Transfer Logs For Now :(\n";
		}
		else
		{
			for (clsBankClient::stTransferLog TransferLog : vTransferLogs)
			{
				_PrintTransferLogLine(TransferLog);
			}
		}
		cout << "\n" << clsUtil::Tabs(2) << "__________________________________________________________________________________________\n";

	}
};

