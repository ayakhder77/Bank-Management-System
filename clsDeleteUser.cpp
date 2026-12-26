#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsUser.cpp"
using namespace std;
class clsDeleteUser :clsScreen
{
public:
	static void DeleteUserScreen()
	{
		DrawScreeen("Delete User Screen");
	}
	static void DeleteUser()
	{
		clsUser::enState result = clsUser::_DeleteUser();
		if (result == clsUser::enState::addedsuccessfully)
			cout << "User Is ddeleted successfully\n";
		else if (result == clsUser::enState::notexist)
			cout << "User Isn't exist\n";
		else if (result == clsUser::enState::failedsaveinfile)
			cout << "Error, Couldn't save user in file\n";
		else
			cout << "Couldn't save empty users\n";
	}
};