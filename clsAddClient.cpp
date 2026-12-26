#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsGlobal.cpp"
using namespace std;
class  clsAddClient:clsScreen
{
public:
	static void AddNewClientScreen()
	{
		clsScreen::DrawScreeen("Add New Client Screen");
	}

	static void ReadClientData(clsBankClient& client)
	{
		client.FirstName = clsBankClient:: ReadText("Enter First Name: ");
		client.SecondName = clsBankClient:: ReadText("Enter Second Name: ");
		client.Phone = clsBankClient:: ReadText("Enter Phone: ");
		client.Email = clsBankClient:: ReadText("Enter Email: ");
		client.Pincode = clsBankClient:: ReadText("Enter Pincode: ");
		client.Balance = clsBankClient:: ReadBalance("Enter Balance: ");
	}
	static void AddNewClient(vector<clsBankClient>& clients)
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 2 == 2)
			AddNewClientScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
		string accountnumber = clsBankClient::ReadAccountNumber("Enter account number you want to add: ");
		if (!clsBankClient::IsEmptyClient(clsBankClient::FindClient(accountnumber, clients)))
		{
			cout << "Client already exist\n";
			return;
		}

		clsBankClient client;
		client.AccountNumber = accountnumber;
		ReadClientData(client);

		if (clsBankClient::AppendClientToFile(client))
		{
			cout << "Client is added successfully\n\n";
			clsBankClient::PrintClient(client);
		}
		else
			cout << "Error, couldn't save new client\n";
	}
};