#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
class clsWithdraw:clsScreen
{
public:
	static void WithdrawScreen()
	{
		DrawScreeen("Withdraw Screen");
	}
	static void Withdraw(vector<clsBankClient>&clients)
	{
		int index;
		do
		{
			string accountnumber = clsBankClient::ReadAccountNumber();
			index = clsBankClient::FindClient(accountnumber, clients);
			clsBankClient::enState result = clsBankClient::Withdraw(clients, accountnumber, index);
			if (result == clsBankClient::enState::notfound)
				cout << "\t\t\t\tClient with account number = " << accountnumber << " not found try again..... \n";
			else if (result == clsBankClient::valid)
				cout << "\t\t\t\twithdraw done successfully!\n\t\t\t\tNow  your balance is " << clients[index].Balance << "\n";
			else
				cout << "\t\t\t\tAmount you want to withdraw exceed your balance\n";
		} while (index == -1);
	}
};