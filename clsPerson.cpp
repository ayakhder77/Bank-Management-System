#pragma once
#include<iostream>
#include<string>
#include"InterfaceCommunication.cpp"
using namespace std;
 class clsPerson:InterfaceCommunication
{
private:
	string _firstname;
	string _secondname;
	string _phone;
	string _email;

public:
	string GetFirstName()const
	{
		return _firstname;
	}
	void SetFirstName(string firstname)
	{
		_firstname = firstname;
	}
		__declspec(property(get =GetFirstName, put = SetFirstName))string FirstName;

		string GetSecondName()const
		{
			return _secondname;
		}
		void SetSecondName(string secondname)
		{
			_secondname = secondname;
		}
		__declspec(property(get = GetSecondName, put = SetSecondName))string SecondName;

		string GetEmail()const
		{
			return _email;
		}
		void SetEmail(string email)
		{
			_email = email;
		}
		__declspec(property(get = GetEmail, put = SetEmail))string Email;

		string GetPhone()const
		{
			return _phone;
		}
		void SetPhone(string phone)
		{
			_phone = phone;
		}
		__declspec(property(get = GetPhone, put = SetPhone))string Phone;
		void SendEmail(string subject, string body)override
		{
			cout << "Subject: " << subject << endl;
			cout << "Body: " << body << endl;
		}
		void SendSMS(string message)override
		{
			cout << "Message: " << message << endl;
		}
		void SendFa(string title, string body)override
		{
			cout << "Title: " << title << endl;
			cout << "Body: " << body << endl;
		}
};
