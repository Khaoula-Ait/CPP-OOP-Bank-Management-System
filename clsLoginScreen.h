#pragma once
#include<iostream>
#include<vector>
#include"clsScreen.h"
#include"clsValidateInput.h"
#include"clsUser.h"
#include"clsMainScreen.h"
using namespace std;

class clsLoginScreen:protected clsScreen
{
private:
	static bool _Login()
	{
		short FailerCounter = 0;
		string UserName = "";
		string Password = "";
		bool LoginFaild = false;
		do
		{


			if (LoginFaild)
			{
				FailerCounter++;
				system("cls");
				clsScreen::DrawScreenHeader("Login Screen");
				cout << "\nWrong UserName/Password\n";
				cout << "\nYou Have " << 3-FailerCounter << " Trailes";
				
			}
			
			UserName = clsValidateInput::ReadString(5, "\nEnter UserName: ");
			Password = clsValidateInput::ReadString(0, "\nEnter Password: ");
			
			CurrentUser = clsUser::Find(UserName, Password);
			
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild &&FailerCounter<2);
		
		if (!LoginFaild)
		{
			CurrentUser.RegisterLogIn();
			clsMainScreen::ShowMainMenuScreen();
			return true;
		}
		
		return false;
	}
	
public:

	static bool ShowLoginScreen()
	{
		system("cls");
		clsScreen::DrawScreenHeader("Login Screen");
		if (_Login())
		{
			return true;
		}
		else
		{
			system("cls");
			clsScreen::DrawScreenHeader("Logout Screen Screen");
			cout << "\nYou Are Lock ou after 3 Failed Trailes :<\n";
			return false;
		}
	}

};

