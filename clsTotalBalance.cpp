#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
class clsTotalBalance:clsScreen
{
public:
	static void TotalBalanceScreen()
	{
		DrawScreeen("Total Balance Screen");
	}
	static void TotalBalance(vector<clsBankClient>&clients)
	{

     {
			double totalbalance = 0;
			cout << "________________________________________________________________________________________________________________________\n";
			cout << left << setw(25) << "Account Number" << setw(25) << "Client Name" << setw(25) << "Balance" << "\n";
			cout << "________________________________________________________________________________________________________________________\n";
			for (int i = 0;i < clients.size();i++)
			{
				totalbalance += clients[i].Balance;
				cout
					<< setw(25) << clients[i].AccountNumber
					<< setw(25) << clients[i].FirstName + " " + clients[i].SecondName
					<< setw(25) << clients[i].Balance << "\n";
			}
			cout << "________________________________________________________________________________________________________________________\n";
			cout << "\t\t\t\tTotal Balances= " << totalbalance << "\n";
			cout << "\t\t\t\t" << clsBankClient::NumberToText(totalbalance);
		}
	}
};