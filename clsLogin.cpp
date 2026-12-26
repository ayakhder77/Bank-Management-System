#pragma once
#include<iostream>
#include"CLsScreen.cpp"
#include"clsUser.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsLogin:clsScreen
{
private:
	static string ReadString(string msg)
	{
		cout << msg;
		string s;
		cin >> s;
		return s;
	}
public:
	//inline static clsUser user;
	static void ShowLoginScreen()
	{
		DrawScreeen("Login Screen");
	}
	static bool Login()
	{

		int index;
		int count = 0;
		vector<clsUser>users = clsUser::CopyObjectsToVector();
		do
		{
			string name = ReadString("Enter Your Name: ");
			string password = ReadString("Enter Your Password: ");
			index = clsUser::IsFound2(users, name, password);
			count++;
			if (index == -1)
				cout << "You have " << 3 - count << " trial(s) to login\n\n";
			if (count == 3)
			{
				cout << "You are locked after 3 failed trials\n\n";
				system("pause>0");
				return false;
			}
		} while (index == -1 &&count<3);
		clsGlobal::user1= users[index];
		return true;
	}
	 
};