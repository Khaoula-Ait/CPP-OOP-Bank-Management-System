#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include"clsString.h"
#include"clsPerson.h"
#include"clsDate.h"
#include"clsGlobale.h"
#include"clsUtil.h"

using namespace std;

const string ClientFileName = "Clients.txt";

class clsBankClient:public clsPerson
{
public:
	struct stTransferLog
	{
		string SDate = "";
		string ClientSourceAccountNumber= "";
		string ClientDestinationAccountNumber = "";
		float Amount = 0;
		float ClientSourceBalanceAfter = 0;
		float ClientDestinationBalanceAfter = 0;
		string UserName = "";
	};
private:
	enum enMode { eEmptyMode = 0, eUpdateMode = 1, eAddNew=2};
	
	enMode _Mode;
	string _AccountNumber = "";
	string _PinCode = "";
	float _AccountBalance = 0;
	bool _MarkForDelete = false;

	static clsBankClient _ConvertFromLineToRecordBankClient(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		return clsBankClient (enMode::eUpdateMode, vLine[0], vLine[1], vLine[2], vLine[3], vLine[4], clsUtil::DeccryptAText(vLine[5],2), stof(vLine[6]));
	}

	static string _ConvertFromClientRecordToLine(clsBankClient Client, string Del = "#//#")
	{
		string Line = "";
		Line += Client.FirstName + Del;
		Line += Client.LastName + Del;
		Line += Client.Email + Del;
		Line += Client.PhoneNumber + Del;
		Line += Client.AccountNumber + Del;
		Line += clsUtil::EncryptAText(Client.PinCode,2) + Del;
		Line += to_string(Client.AccountBalance);
		return Line;
	}

	static vector<clsBankClient> _LoadClientsDataFromFile(string FileName = "Clients.txt")
	{
		vector<clsBankClient>_vClients;
		fstream MyFile;
		MyFile.open(FileName, ios::in);
		if (MyFile.is_open())
		{
			string Line = "Line";
			clsBankClient Client;
			while (getline(MyFile,Line))
			{
				Client = _ConvertFromLineToRecordBankClient(Line);
				_vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _vClients;
 }

	static void _SaveDataClientToFile(vector<clsBankClient> _vClients)
	{
		fstream MyFile;
		MyFile.open(ClientFileName,ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsBankClient  C : _vClients)
			{
				if (!(C.MarkForDelete()))
				{
					Line = _ConvertFromClientRecordToLine(C);
					MyFile << Line << "\n";
				}
			}
			MyFile.close();
		}
	}

	static void _AddDataToFile(clsBankClient C,string FileName="Clients.txt")
	{
		fstream MyFile;
		MyFile.open(ClientFileName, ios::app | ios::out);
		if (MyFile.is_open())
		{
			string Line = _ConvertFromClientRecordToLine(C);
			MyFile << Line << "\n";
		}
		MyFile.close();
	}

	static void _AddDataLineToFile(string Line, string FileName = "Clients.txt")
	{

		fstream MyFile;
		MyFile.open(ClientFileName, ios::app | ios::out);
		if (MyFile.is_open())
		{
			MyFile << Line << "\n";
		}
		MyFile.close();
	}

	static void _DeleteDataFromFile(clsBankClient Client, string FileName = "Clients.txt")
	{
		vector<clsBankClient>_vClients = _LoadClientsDataFromFile(FileName);

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber == Client.AccountNumber)
			{
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveDataClientToFile(_vClients);
	}

	void _UpdateClient()
	{
		vector<clsBankClient>_vClients = _LoadClientsDataFromFile();
		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber == this->AccountNumber)
			{
				C =*this;
				break;
			}
		}
		_SaveDataClientToFile(_vClients);
	}

	void _AddNewClient()
	{
		//_AddDataToFile(*this);
		_AddDataLineToFile(_ConvertFromClientRecordToLine(*this));
	}

	void _DeleteClient()
	{
		_DeleteDataFromFile(*this);
	}

	static clsBankClient _GetEmptyBankClient()
	{
		return clsBankClient(enMode::eEmptyMode, "", "", "", "", "", "", 0);
	}

/// <summary>
/// Transfer Registration code
/// </summary>
 
	stTransferLog _TransferRecord;

	stTransferLog _GetTransferRecord(string ClientSourceAccountNumber, string ClientDestinationAccountNumber,
		float Amout, float ClientSourceBalanceAfter, float ClientDestinationBalanceAfter)
	{
		stTransferLog TransferRecord;
		TransferRecord.SDate = clsDate::GetFullStringDate(clsDate::GetSystemDate(true));
		TransferRecord.ClientSourceAccountNumber = ClientSourceAccountNumber;
		TransferRecord.ClientDestinationAccountNumber = ClientDestinationAccountNumber;
		TransferRecord.ClientSourceBalanceAfter = ClientSourceBalanceAfter;
		TransferRecord.ClientDestinationBalanceAfter = ClientDestinationBalanceAfter;
		TransferRecord.Amount = Amout;
		TransferRecord.UserName = CurrentUser.GetUserName();
		return TransferRecord;
	}

	static string _ConvertFromTransferRecordToLine(stTransferLog TransferRecord, string Del = "#//#")
	{
		string Line = "";
		Line += TransferRecord.SDate + Del;
		Line += TransferRecord.ClientSourceAccountNumber + Del;
		Line += TransferRecord.ClientDestinationAccountNumber + Del;
		Line += to_string(TransferRecord.Amount)+ Del;
		Line += to_string(TransferRecord.ClientSourceBalanceAfter) + Del;
		Line += to_string(TransferRecord.ClientDestinationBalanceAfter) + Del;
		Line += TransferRecord.UserName;
		return Line;
	}

	static stTransferLog _ConvertFromLineToTransferLogRecord(string Line, string Del = "#//#")
	{
		stTransferLog TransferRecord;
		vector<string>vLine = clsString::Split(Line, Del);
		TransferRecord.SDate = vLine[0];
		TransferRecord.ClientSourceAccountNumber = vLine[1];
		TransferRecord.ClientDestinationAccountNumber = vLine[2];
		TransferRecord.Amount = stof(vLine[3]);
		TransferRecord.ClientSourceBalanceAfter = stof(vLine[4]);
		TransferRecord.ClientDestinationBalanceAfter = stof(vLine[5]);
		TransferRecord.UserName= vLine[6];
		return TransferRecord;
	}

	static void _AddDataLineToFileTransferLogs(string Line, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::app | ios::out);
		if (MyFile.is_open())
		{
			MyFile << Line << "\n";
			MyFile.close();
		}

	}
	
	static vector<stTransferLog>_LoadFromTransferLogFileToVector(string FileName)
	{
		vector<stTransferLog>vTransferLogs;

		fstream MyFile;
		MyFile.open(FileName, ios::in);
		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				vTransferLogs.push_back(_ConvertFromLineToTransferLogRecord(Line));
			}
			MyFile.close();
		}
		return vTransferLogs;
	}

	void _RegisterTransferLogIns()
	{

		_AddDataLineToFileTransferLogs(_ConvertFromTransferRecordToLine(_TransferRecord), "RegisterTransfers.txt");
	}
	
public:

	clsBankClient()
	{
		_Mode = enMode::eEmptyMode;
	}
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string PhoneNumber, string AccountNumber, string PinCode, float AccountBalance)
		:clsPerson(FirstName, LastName, Email, PhoneNumber)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	// Getters   Setters

	string GetAccountNumber()
	{
	return _AccountNumber;
	}
	__declspec(property(get = GetAccountNumber))string AccountNumber;

	string GetPinCode()
	{
		return _PinCode;
	}
	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode))string PinCode;

	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance))float AccountBalance;

	bool MarkForDelete()
	{
		return _MarkForDelete;
	}

	bool IsEmpty()
	{
		return _Mode == enMode::eEmptyMode;
	}

	

	static clsBankClient Find(string AccountNumber)
	{
		
		fstream MyFile;
		MyFile.open(ClientFileName, ios::in);
		if (MyFile.is_open())
		{
			string Line;
			clsBankClient Client;
			while (getline(MyFile, Line))
			{
				Client = _ConvertFromLineToRecordBankClient(Line);
				if (Client.AccountNumber == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}
		}

		return _GetEmptyBankClient();
		
	}

	static clsBankClient Find(string AccountNumber,string PinCode)
	{
		fstream MyFile;
		MyFile.open(ClientFileName, ios::in);
		if (MyFile.is_open())
		{
			string Line;
			clsBankClient Client;
			while (getline(MyFile, Line))
			{
				Client = _ConvertFromLineToRecordBankClient(Line);
				if (Client.AccountNumber == AccountNumber && Client.PinCode==PinCode)
				{
					MyFile.close();
					return Client;
				}
			}
		}

		return _GetEmptyBankClient();

	}


	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::eAddNew, "", "", "", "", AccountNumber, "", 0);
	}


	enum enSaveResult{svFailfCuzEmptyObject=0,svSecceeded=1,eFaildCuzAccountExist=2};
	enSaveResult Save()
	{
		switch (this->_Mode)
		{
		case enMode::eEmptyMode:
			return enSaveResult::svFailfCuzEmptyObject;

		case enMode::eUpdateMode:
		{
			_UpdateClient();
			return enSaveResult::svSecceeded;
		}
		case enMode::eAddNew:
		{
			if (clsBankClient::IsClientExist(AccountNumber))
			{
				return enSaveResult::eFaildCuzAccountExist;
			}
			else
			{
				_AddNewClient();
				this->_Mode = enMode::eUpdateMode;
				return enSaveResult::svSecceeded;
			}
		}
		}
	}

	bool Delete()
	{
		if (IsClientExist(AccountNumber))
		{
			_DeleteClient();
			*this = _GetEmptyBankClient();
			return true;
		}
		else
		{
			return false;
		}
	}

	static bool IsClientExist(string AccountNumber)
	{
		return !(Find(AccountNumber).IsEmpty());
	}

	static vector<clsBankClient> GetBankClientsList()
	{
		return _LoadClientsDataFromFile(ClientFileName);
	}

	static float GetTotalBalances()
	{
		double TotalBalances = 0.f;
		vector<clsBankClient>vClient = _LoadClientsDataFromFile();
		for (clsBankClient C : vClient)
		{
			TotalBalances += C.AccountBalance;
		}
		return TotalBalances;
	}

	 bool _Deposit(float Amount)
	{
		 if (Amount >= 0)
		 {
			 this->AccountBalance += Amount;
			 Save();
			 return true;
		 }
		 else
			 return false;

	}

	 bool Withdraw(float Amount)
	 {
		 if (Amount<=0||Amount > AccountBalance)
			 return false;

		 else
		 {
			 this->AccountBalance -= Amount;
			 Save();
			 return true;
		 }
	}

	 bool Transfer(float Amount, clsBankClient &ClientDestination)
	 {
		 if (Amount > this->AccountBalance)
		 {
			 return false;
		 }

		 this->Withdraw(Amount);
		 ClientDestination._Deposit(Amount);
		_TransferRecord=_GetTransferRecord(this->AccountNumber, ClientDestination.AccountNumber, Amount, this->AccountBalance, ClientDestination.AccountBalance);
		_RegisterTransferLogIns();
		 return true;
	 }

	 static vector<stTransferLog>GetTransferLogList()
	 {
		 return _LoadFromTransferLogFileToVector("RegisterTransfers.txt");
	 }

	/* static void EncruptFile()
	 {
		 vector<clsBankClient>vClients = _LoadClientsDataFromFile();
		 fstream MyFile;
		 MyFile.open("Clients.txt", ios::out);
		 if (MyFile.is_open())
		 {
			 string Line = "";
			 for (clsBankClient Client : vClients)
			 {
				 Client.PinCode = clsUtil::EncryptAText(Client.PinCode, 2);
				 Line = _ConvertFromClientRecordToLine(Client);
				 MyFile << Line << "\n";
			 }
			 MyFile.close();
		 }
	 }*/
};

