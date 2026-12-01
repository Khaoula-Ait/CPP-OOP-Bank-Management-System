#pragma once
#include<iostream>
using namespace std;

class Interfacecommunication
{
public:

	virtual void SendEmail(string Title, string Subject) = 0;
	virtual void SendSMS(string Message) = 0;
	virtual void SendFax(string Message) = 0;
};

