#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsUser.cpp"
using namespace std;
class clsAddUser: clsScreen
{
public:
	static void AddUserScreen()
	{
		
		DrawScreeen("Add User Screen");
		
	}
	static void AddUser()
	{
		vector<clsUser>users = clsUser::CopyObjectsToVector();
		clsUser::enState result = clsUser::_AddUser(users);
		if (result == clsUser::enState::addedsuccessfully)
		{
			cout << "User is added successfully\n";
		}
		else if (result == clsUser::enState::failedsaveinfile)
			cout << "Couldn't save new user data\n";
		else if (result == clsUser::enState::alreadyexist)
			cout << "User already exist\n";
	}
};