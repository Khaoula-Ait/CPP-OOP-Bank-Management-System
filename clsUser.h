#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include"clsstring.h"
#include"clsPerson.h"
#include"clsDate.h"
#include"clsUtil.h"
using namespace std;

const string UsersFile = "Users.txt";

class clsUser:public clsPerson
{

public:
	struct stLogInRegister
	{
		string SDate;
		string UserName = "";
		string Password = "";
		int Permission = 0;

	};

private:
	enum enMode{eEmpty=1,eUpdate=2,eAddNew=3};
	string _UserName="";
	string _Password = "";
	int _Permissions=0;
	enMode _Mode=enMode::eEmpty;
	bool _MarkForDelete = false;

	static clsUser _ConvertFromLineToRecordUser(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		return clsUser(enMode::eUpdate, vLine[0], vLine[1],vLine[2], vLine[3], vLine[4],clsUtil::DeccryptAText(vLine[5],2), stoi(vLine[6]));
	}

	static string _ConvertFromRecordUserToLine(clsUser User, string Del = "#//#")
	{
		string Line = "";
		Line += User.FirstName + Del;
		Line += User.LastName + Del;
		Line += User.Email + Del;
		Line += User.PhoneNumber + Del;
		Line += User.GetUserName() + Del;
		Line += clsUtil::EncryptAText(User.GetPassword(),2) + Del;
		Line += to_string(User.GetPermmisions());
		return Line;
	}

	

	static vector<clsUser> _LoadUsersDataFromFile(string FileName="Users.txt")
	{
		vector<clsUser>vUsers;
		fstream MyFile;
		MyFile.open(FileName, ios::in);
		if (MyFile.is_open())
		{
			string Line = "";
			
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertFromLineToRecordUser(Line);
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return vUsers;
	}

	static void _SaveDateToFile(vector<clsUser>& vUsers, string FileName = "Users.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsUser User : vUsers)
			{
				if (!User.IsMarkForDelete())
				{
					Line = _ConvertFromRecordUserToLine(User);
					MyFile << Line << "\n";
				}
			}
			MyFile.close();
		}
	}

	static void _AddDataLineToFile(string Line, string FileName = "Users.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::app | ios::out);
		if (MyFile.is_open())
		{
			MyFile << Line<<"\n";
		}
		MyFile.close();
	}
	

	static clsUser _GetEmptyUser()
	{
		return clsUser(enMode::eEmpty,"","","","", "", "", 0);
	}

	void _UpdateClient()
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile(UsersFile);
		for (clsUser &User : vUsers)
		{
			if (User.GetUserName() == this->GetUserName())
			{
				User = *this;
				break;
			}
		}
		_SaveDateToFile(vUsers);
	}

	void _AddNewUser()
	{
		_AddDataLineToFile(_ConvertFromRecordUserToLine(*this));
	}

	bool _DeleteUser()
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile(UsersFile);
		for (clsUser& User : vUsers)
		{
			if (User.GetUserName() == this->GetUserName())
			{
				User._MarkForDelete = true;
				break;
			}
		}
		_SaveDateToFile(vUsers);
		return true;
	}



	/// <summary>
	/// Login Register code
	/// </summary>
	
	stLogInRegister _GetLogInRecord()
	{
		stLogInRegister LoginRecord;
		LoginRecord.SDate = clsDate::GetFullStringDate(clsDate::GetSystemDate(true));
		LoginRecord.UserName = GetUserName();
		LoginRecord.Password = GetPassword();
		LoginRecord.Permission = GetPermmisions();
		return LoginRecord;
	}

	static string _ConvertFromRecordLogInToLine(stLogInRegister Register, string Del = "#//#")
	{
		string Line = "";
		Line += Register.SDate + Del;
		Line += Register.UserName + Del;
		Line += clsUtil::EncryptAText(Register.Password,2) + Del;
		Line += to_string(Register.Permission);
		return Line;
	}

	static stLogInRegister _ConvertFromLineToLogInRecord(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		stLogInRegister LogInRecord;
		LogInRecord.SDate = vLine[0];
		LogInRecord.UserName = vLine[1];
		LogInRecord.Password = clsUtil::DeccryptAText(vLine[2],2);
		LogInRecord.Permission = stoi(vLine[3]);
		return LogInRecord;
	}

	static vector<stLogInRegister> _LoadFromFileLogInRegisterToVector(string FileName = "LoginRegister.txt")
	{
		vector<stLogInRegister>vLogIns;
		fstream MyFile;
		MyFile.open(FileName, ios::in);
		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				vLogIns.push_back(_ConvertFromLineToLogInRecord(Line));
			}
			MyFile.close();
		}
		return vLogIns;

	}

	static void _AddLoginInfoToRegisterLogInFile(string Line, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::app | ios::out);
		if (MyFile.is_open())
		{
			MyFile << Line << "\n";
		}
		MyFile.close();
	}


	
	


public:
	

	enum enPermissions { pShowClientsList = 1, pAddNewClient = 2, pUpdateClient = 4, pDeleteClient = 8
		, pFindClient = 16, pTransactionsScreen = 32, pManageUsersScreen = 64,pShowLoginRegisterScreen=128, pAll = -1, pNone = 0 };

	//clsUser()
	//{

	//}
	clsUser(enMode Mode, string FirstName, string LastName, string Email, string PhoneNumbe, string UserName, string Password, int Permissions)
		:clsPerson(FirstName,LastName,Email,PhoneNumbe)
	{
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
		_Mode = Mode;
	}


	//Getters // Setters

	string GetUserName()
	{
		return _UserName;
	}
	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}
	
	string GetPassword()
	{
		return _Password;
	}
	void SetPassword(string Password)
	{
		_Password = Password;
	}

	int GetPermmisions()
	{
		return _Permissions;
	}
	void SetPermmisions(short Per)
	{
		_Permissions = (enPermissions)Per;
	}

	bool IsEmpty()
	{
		return _Mode == enMode::eEmpty;
	}

	bool IsMarkForDelete()
	{
		return _MarkForDelete;
	}

	

	static clsUser Find(string UserName)
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile(UsersFile);

		for (clsUser& User : vUsers)
		{
			if (User.GetUserName() == UserName)
			{
				return User;
			}
		}
		return _GetEmptyUser();
	}

	static clsUser Find(string UserName,string Password)
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile(UsersFile);

		for (clsUser& User : vUsers)
		{
			if (User.GetUserName() == UserName && User.GetPassword() == Password)
			{
				return User;
			}
		}
		return _GetEmptyUser();
	}

	static bool IsUserExist(string UserName)
	{
		return !(Find(UserName).IsEmpty());
	}

	enum enSaveResult{svSucceeded=1,svFailedCuzEmptyObject=2,svFailedCuzObjectExist=3};


	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::eEmpty:
		{
			return enSaveResult::svFailedCuzEmptyObject;
		}

		case enMode::eUpdate:
		{
			_UpdateClient();
			return svSucceeded;
		}
		case enMode::eAddNew:
		{
			if (IsUserExist(GetUserName()))
				return svFailedCuzObjectExist;
			else
			{
				_AddNewUser();
				this->_Mode = enMode::eUpdate;
				return svSucceeded;
			}
		}

		default:

			break;
		}
	}

	bool Delete()
	{
		/*if (IsUserExist(this->GetUserName()))
		{
			_DeleteUser();
			*this = _GetEmptyUser();
			return true;
		}
		else
			return false;*/

		switch (_Mode)
		{
		case enMode::eEmpty |enMode::eAddNew:
			return false;

		case enMode::eUpdate:
		{
			 _DeleteUser();
			 *this = _GetEmptyUser();
			 return true;
		}
		}

	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::eAddNew, "", "", "", "", UserName, "", 0);
	}

	static vector<clsUser>GetUsersList()
	{
		return _LoadUsersDataFromFile(UsersFile);
	}

	bool CheckScreenAccessPermission(enPermissions ScreenPermission)
	{
		if (this->GetPermmisions() == pAll)
			return true;
		if ((this->GetPermmisions() & ScreenPermission) == ScreenPermission)
			return true;
		else
			return false;
		
	}

	void RegisterLogIn()
	{
	
		_AddLoginInfoToRegisterLogInFile(_ConvertFromRecordLogInToLine(_GetLogInRecord()), "LoginRegister.txt");
	}

	static vector<stLogInRegister> GetLogInRegisterList()
	{
		return _LoadFromFileLogInRegisterToVector();
	}

	
	

};

