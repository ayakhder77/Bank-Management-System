#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsUser.cpp"
using namespace std;
class clsUpdateUser:clsScreen
{
public:
	static void UpdateUserScreen()
	{
		DrawScreeen("Delate User Screen");
	}
	static void UpdateUser()
	{
		clsUser::enState result = clsUser::_UpdateUser();
		if (result == clsUser::enState::addedsuccessfully)
			cout << "User Updated Successfully\n";
		else if (result == clsUser::enState::failedsaveinfile)
			cout << "Error, Couldn't save in file\n";
		else if (result == clsUser::enState::emptyVector)
			cout << "Error Couldn't save empty users\n";
		else
			cout << "User not exist\n";
	}
};