#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsFindClient:clsScreen
{
public:
	static void FindClientScreen()
	{
		clsScreen::DrawScreeen("Find Client Screen");
		
	}
	static void FindClient()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 16 == 16)
			FindClientScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
		vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
		int index = clsBankClient::FindClient(clsBankClient::ReadAccountNumber
		("Enter account number you search for its client: "), clients);

		if (index == -1)
			cout << "Client  is not exist\n";
		else
			clsBankClient::PrintClient(clients[index]);
	}
};