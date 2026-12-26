#include<iostream>
#include<string>
using namespace std;
class InterfaceCommunication
{
public:
	virtual void SendEmail(string title, string body)=0;
	virtual void SendFa(string title, string body)=0;
	virtual void SendSMS(string message)=0;
};