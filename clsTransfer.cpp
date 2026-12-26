#include<iostream>
#include<fstream>
#include"clsBankClient.cpp"
#include"clsWithdraw.cpp"
#include"clsDeposit.cpp"
#include"clsGlobal.cpp"
#include"clsTranferLog.cpp"
using namespace std;
class clsTransfer:clsScreen
{
private:
	
	static void PrintClientCard(clsBankClient client)
	{
		cout << "Client Card\n\n";
		cout << "Acc . Num: " << client.AccountNumber << "\n";
		cout << "Full Name: " << client.FirstName + " " + client.SecondName << "\n";
		cout << "Balanccce: " << client.Balance << "\n\n";
	}
	
public:
	static void ShowTransferSccreen()
	{
		DrawScreeen("Transfer Sccreen");
	}
	static void Transfer(vector< clsBankClient>&clients)
	{
			
		 int ind;
		 int ind2;
		 double amount;
		 string time;
		do
		{
			string accountnumber = clsBankClient::ReadAccountNumber("Enter Your account Number to transfer from: ");
			 ind = clsBankClient::FindClient(accountnumber, clients);
			 if (ind == -1)
				 cout << "Not Found, Try again\n";
		} while (ind == -1);
		PrintClientCard(clients[ind]);
		do
		{
			string accountnumber = clsBankClient::ReadAccountNumber("Enter account number to transfer to: ");
			 ind2 = clsBankClient::FindClient(accountnumber, clients);
			 if (ind == -1)
				 cout << "Not Found, Try again\n";
		} while (ind2 == -1);
		PrintClientCard(clients[ind2]);
		cout << "Enter amount you want to transfer: ";
		
		cin >> amount;
		if (clients[ind].Balance >= amount)
		{
			cout << "Are you sure you want to perform this operation Y || N: ";
			char answer;
			cin >> answer;
			if (answer == 'y' || answer == 'Y')
			{
				clients[ind2].Balance += amount;
				cout << "Trasfer Done Successfully!\nYour Balance Become " << clients[ind].Balance - amount << "\n";
				clients[ind].Balance -= amount;
				PrintClientCard(clients[ind]);
				PrintClientCard(clients[ind2]);
				time=GetTime();
				clsBankClient::UpdateFile(clients, "Clients.txt");
			clsTransferLog::RegisterTransferLog(ind, ind2, amount, time,clients);
			}
			else
				cout << "OPeration is canselled\n";
		}
		else if (amount < 0)
			cout << "Invalid amount,must be more than zero\n";
		else
			cout << "Amount You want to transfer excceeded balance\n";
	}
	

};