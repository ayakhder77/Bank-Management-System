#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsUser.cpp"
using namespace std;
class clsFindUser:clsScreen
{
public:
	static void FindUserScreen()
	{
		DrawScreeen("Find User Screen");
	}
	static void FindUser()
	{
		vector<clsUser>users = clsUser::CopyObjectsToVector();
		if (!clsUser::_FindUser(users))
			cout << "User you search for not found\n";
	}
};