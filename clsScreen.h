#pragma once
#include<iostream>
#include"clsUtil.h"
#include"clsGlobale.h"
using namespace std;

class clsScreen
{
public:

	static void DrawScreenHeader(string Title, string SubTitle="")
	{
		cout << "\n" << clsUtil::Tabs(5) << "________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(7) <<Title;
		if(SubTitle!=" ")
			cout << "\n" << clsUtil::Tabs(7) <<"   " << SubTitle;

		cout << "\n" << clsUtil::Tabs(5) << "________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(5) << "User: " << CurrentUser.GetUserName();
		cout << "\n" << clsUtil::Tabs(5) << "Date: "<<clsDate::GetStringDate(clsDate::GetSystemDate());
	}


	static bool DrawPermissionDeniedHeader(clsUser::enPermissions ScreenPermission)
	{
		if (!CurrentUser.CheckScreenAccessPermission(ScreenPermission))
		{
			system("Color 4F");
			cout << "\n" << clsUtil::Tabs(5) << "______________________________________________________\n";
			cout << "\n" << clsUtil::Tabs(6) << "Access Denied Please Contact Your Admin";
			cout << "\n" << clsUtil::Tabs(5) << "______________________________________________________\n";
			return true;
		}
		return false;
	}
};

