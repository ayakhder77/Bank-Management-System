#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsShowClients:public clsScreen
{
public:
	static void ShowClientScreen()
	{
		DrawScreeen(" Show Client list Screen");
		
	}
	static void ListClients()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 1 == 1)
			ShowClientScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}

		vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
		cout << "________________________________________________________________________________________________________________________\n";
		cout << left << setw(20) << "Account Number" << setw(30) << "Client Name" << setw(20) << "Phone" <<
			setw(25) << "Email" << setw(17) << "Pincode" << setw(18) << "Balance" << "\n";
		cout << "________________________________________________________________________________________________________________________\n";
		for (int i = 0;i < clients.size();i++)
		{

			cout << left << setw(20) << clients[i].AccountNumber << setw(30) << clients[i].FirstName + " " + clients[i].SecondName
				<< setw(20) << clients[i].Phone << setw(25) << clients[i].Email << setw(17) << clients[i].Pincode << setw(18) <<
				clients[i].Balance << "\n";
		}
		if (clients.size() == 0)
			cout << "No clients founddd\n";

	}
};