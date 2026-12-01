#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsValidateInput.h"

using namespace std;

class clsUpdateUserScreen:protected clsScreen
{
private:
	static void _PrintUserCard(clsUser User)
	{
		cout << "\nUser Card\n";
		cout << "\n_____________________________________";
		cout << "\nFirst Name    : " << User.FirstName;
		cout << "\nLast Name    : " << User.LastName;
		cout << "\nEmail        : " << User.Email;
		cout << "\nPhone Number : " << User.PhoneNumber;
		cout << "\nUser Name    : " << User.GetUserName();
		cout << "\nPassword     : " << User.GetPassword();
		cout << "\nPermissions  : " << User.GetPermmisions();
		cout << "\n_____________________________________";
	}
	static int _ReadPermissions()
	{
		char Answer = 'n';
		cout << "\nDo You Want To Give Full Permission: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			return clsUser::enPermissions::pAll;
		}
		int Per = 0;
		cout << "\n\nDo You Want To Give Permission To: ";
		cout << "\nShow List Clients {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pShowClientsList;
		}
		cout << "\nAdd New Clients {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pAddNewClient;
		}
		cout << "\nUpdate Client {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pUpdateClient;
		}
		cout << "\nDelete Client {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pDeleteClient;
		}
		cout << "\nFind Client {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pFindClient;
		}
		cout << "\nTransactions Screen {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pTransactionsScreen;
		}
		cout << "\nManage Users Screen {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pManageUsersScreen;
		}
		cout << "\nShow Register LogIn Screen {Y/N}: ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Per += clsUser::enPermissions::pShowLoginRegisterScreen;
		}
		return Per;
	}
	static void _ReadUserInfo(clsUser& User)
	{
		User.FirstName = clsValidateInput::ReadString(3, "\nEnter Users's First Name: ");
		User.LastName = clsValidateInput::ReadString(3, "\nEnetr User's Last Name : ");
		User.Email = clsValidateInput::ReadString(10, "\nEnter User's Email: ", '@');
		User.PhoneNumber = clsValidateInput::ReadString(10, "\nEnter User's Phone Number: ");
		User.SetPassword(clsValidateInput::ReadString(8, "\nEnter User's Password: "));
		User.SetPermmisions(_ReadPermissions());
	}

	static void _UpdateClient()
	{
		string UserName = "";
		UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Update: ");
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nA User With UserName [ " << UserName << " ] Does Not Exist \nTry Again";
			UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Update: ");
		}
		clsUser User = clsUser::Find(UserName);
		_PrintUserCard(User);
		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Update This User: ");
		if(toupper(MakeSure) == 'Y')
		{
			_ReadUserInfo(User);

			MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Save The Updates You Made To This User: ");
			if (toupper(MakeSure) == 'Y')
			{
				cout << "\n\n\nUpdating The User........\n\n";
				clsUser::enSaveResult SaveResult = User.Save();

				switch (SaveResult)
				{

				case clsUser::svFailedCuzEmptyObject:
				{
					cout << "\nError!! Adding Failed Cuz The object Is Empty:("; 
				}

				case clsUser::enSaveResult::svSucceeded:
				{
					cout << "\nAdding Secceeded :)";
					_PrintUserCard(User);

				}
				}
			}
			else
			{
				cout << "\nYou Piss Me Off :<";
			}
		}
	
		else
		{
			cout << "\nOK Bey Then :)\n";
		}
	}

public:
	static void ShowUpdateUserScreen()
	{
		clsScreen::DrawScreenHeader("Update User Screen");
		_UpdateClient();
	}
};

