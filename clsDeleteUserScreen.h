#pragma once
#include<iostream>
#include"clsScreen.h"
using namespace std;

class clsDeleteUserScreen:protected clsScreen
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


	static void _DeleteUser()
	{
		string UserName = "";
		UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Delete: ");
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nA User With UserName [ " << UserName << " ] Does Not Exist \nTry Again";
			UserName = clsValidateInput::ReadString(4, "\nEnter A UserName For The User That You Want To Delete: ");
		}
		clsUser User = clsUser::Find(UserName);
		_PrintUserCard(User);
		char MakeSure = clsValidateInput::MakeSure("\nAre You Sure You Want To Delete This User: ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\n\n....Deleting The User.....\n";

			if (User.Delete())
			{
				cout << "\nUser Deleted Seccessfully \n";
				_PrintUserCard(User);
			}
			else
			{
				cout << "\nError !! Could Not Delete User :(";
			}
		}
		else
		{
			cout << "\nhmmmmm You Bitch";
		}
	}
public:

	static void ShowDeleteUserScreen()
	{
		clsScreen::DrawScreenHeader("Delete User Screen");
		_DeleteUser();
	}
};

