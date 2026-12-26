#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsDeleteClient:clsScreen
{
	public:
		static void DeleteClientScreen()
		{
			clsScreen::DrawScreeen("Delete Client Screen");
		}
	static void ShowDeleteClient()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 8 == 8)
			DeleteClientScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
		string accountnumber =clsBankClient:: ReadAccountNumber("Enter account number you want to delete its data: ");
		vector<clsBankClient>clients=clsBankClient::CopyObjectsToVector();
		int index = clsBankClient::FindClient(accountnumber, clients);
		clsBankClient::enDeleteResults result= clsBankClient::DeleteClient(clients,accountnumber);
		if (result == clsBankClient::enDeleteResults::delcancelled)
		{
			cout << "Delete client is cancelled\n";
		}
		else if (result == clsBankClient::enDeleteResults::delfailedNotfound)
			cout << "Client isn't found\n";
		else if (result == clsBankClient::enDeleteResults::delfailedsave)
		{
			cout << "Error,Couldn't save\n";
		}
		else if (result == clsBankClient::enDeleteResults::delsuccessed)
		{
			cout << "Client is deleted successfully\n";
		}
	}

};