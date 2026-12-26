#pragma once 
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
class clsDeposit:clsScreen
{
public:
	static void DepositScreen()
	{
		DrawScreeen("Deposit Screen");
	}

	static void Deposit(vector<clsBankClient>&clients)
	{
		int index;
		do
		{
			string accountnumber =clsBankClient:: ReadAccountNumber();
			index = clsBankClient::FindClient(accountnumber, clients);
			clsBankClient::enState result = clsBankClient::Deposit(clients, accountnumber, index);
			if (result == clsBankClient::enState::notfound)
				cout << "\t\t\t\tClient with account number = " << accountnumber << " not found try again..... \n";
			else if (result == clsBankClient::valid)
				cout << "\t\t\t\tDeposit done successfully!\n\t\t\t\tNow your balance = " << clients[index].Balance << "\n";
			else
				cout << "\t\t\t\tInvalid Amount: amount must be more than zero\n";
		} while (index == -1);
	}
};