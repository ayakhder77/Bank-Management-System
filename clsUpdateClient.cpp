#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsGlobal.cpp"
using namespace std;
class clsUpdateClient:clsScreen
{
public:
	static void UpddateClientScreen()
	{
			clsScreen::DrawScreeen("Update Client Screen");
	}
	static void ShowUpdateClient()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 8 == 8)
			UpddateClientScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
	string accountnumber = clsBankClient::ReadAccountNumber("Enter account number you want to update its data: ");
	vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
	 clsBankClient::enUpdateState result = clsBankClient::UpdateClient(accountnumber, clients);
	 if (result == clsBankClient::enUpdateState::successed)
		 cout << "\nclient updated succesfully->\n";
	 else if (result == clsBankClient::enUpdateState::failedInSave)
		 cout << "\nError: Couldn't save the file\n";
	 else if (result == clsBankClient::failedNotFound)
		 cout << "\nClient with account number = " << accountnumber << " is not exist\n";
	}
};