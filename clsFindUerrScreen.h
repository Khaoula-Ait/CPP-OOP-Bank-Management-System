#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsValidateInput.h"

using namespace std; 

class clsFindUerrScreen:protected clsScreen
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

	static void _FindUser()
	{
		string UserName = "";
		UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Find: ");
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nA User With UserName [ " << UserName << " ] Does Not Exist \nTry Again";
			UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Find: ");
		}
		clsUser User = clsUser::Find(UserName);
		_PrintUserCard(User);
	}
public:

	static void ShowFindUserScreen()
	{
		clsScreen::DrawScreenHeader("Find User Screen");
		_FindUser();
	}

};

