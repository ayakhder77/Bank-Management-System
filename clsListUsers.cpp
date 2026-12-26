#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsUser.cpp"
using namespace std;
class clsListUsers :clsScreen
{
public:
	static void ListUsersScreen()
	{
		DrawScreeen("List Users Screen");
	}
	static void ListUsers()
	{
		
		vector<clsUser>users=clsUser::CopyObjectsToVector();
		if (users.size() == 0)
		{
			cout << "No clients found\n";
			return;
		}
		cout << "________________________________________________________________________________________________________________________\n";
		cout << left << setw(20) << "First Name" << setw(20) << "Second Name" <<setw(15)<<"Phone"<<setw(20)
			<< "Email" << setw(20) << "User Name" << setw(15) << "Password" <<setw(15)<<"Permissions"<< "\n";
		cout << "________________________________________________________________________________________________________________________\n";
		for (int i = 0;i < users.size();i++)
		{

			cout << left << setw(20) << users[i].FirstName << setw(20) << users[i].SecondName 
				<<setw(15)<<users[i].Phone << setw(20) << users[i].Email << setw(20) << 
				users[i].UserName << setw(15) << users[i].Password << setw(15) <<
				users[i].Permissions << "\n";
		}
		
	}
};