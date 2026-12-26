#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsAddUser.cpp"
#include"clsFindUser.cpp"
#include"clsUpdateUser.cpp"
#include"clsDeleteUser.cpp"
#include"clsListUsers.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsManageUsers:clsScreen
{
private:
	enum enChoice
	{
		showcuserlist = 1, addcuser = 2, deleteuser = 3, updateuser = 4, findcuser = 5,mainscreen=6
	};
	static enChoice ReadChoice()
	{
		int choice;
		cout << "Choose what do you want from 1 to 6: ";
		cin >> choice;
		while (choice < 1 || choice>6)
		{
			cout << "Invalid choice , try again: ";
			cin >> choice;
		}
		return (enChoice)choice;
	}
	static void GoBackToManageUserScreen()
	{
		cout << "Press any key to go back manage users screen....";
		system("pause>0");
		system("cls");
	}
	static void ManageUsersScreen()
	{
		DrawScreeen("Manage Users Screen");
		cout << "\t\t\t\t[1]: List Users\n";
		cout << "\t\t\t\t[2]: Add New User\n";
		cout << "\t\t\t\t[3]: Delete User\n";
		cout << "\t\t\t\t[4]: Update User\n";
		cout << "\t\t\t\t[5]: Find User\n";
		cout << "\t\t\t\t[6]: Main Menue\n";
		cout << "------------------------------------------------------------------\n";
	}
	
public:
	static void PerformManageUsersOperations()
	{
		enChoice choice;
		vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 64 == 64)
		{
		do
		{
				ManageUsersScreen();
				choice = ReadChoice();
				system("cls");
				switch (choice)
				{
				case enChoice::addcuser:
					clsAddUser::AddUserScreen();
					clsAddUser::AddUser();
					break;
				case enChoice::deleteuser:
					clsDeleteUser::DeleteUserScreen();
					clsDeleteUser::DeleteUser();
					break;
				case enChoice::findcuser:
					clsFindUser::FindUserScreen();
					clsFindUser::FindUser();
					break;
				case enChoice::showcuserlist:
					clsListUsers::ListUsersScreen();
					clsListUsers::ListUsers();
					break;
				case enChoice::updateuser:
					clsUpdateUser::UpdateUserScreen();
					clsUpdateUser::UpdateUser();
					break;
				case enChoice::mainscreen:
					return;
				}
				if (choice != enChoice::mainscreen)
					GoBackToManageUserScreen();
			} while (choice != 6);
		}
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			system("pause>0");
			return;
		}
	}
};