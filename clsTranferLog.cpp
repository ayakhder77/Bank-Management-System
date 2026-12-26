#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsBankClient.cpp"
using namespace std;
class clsTransferLog:clsScreen
{
private:
	inline static vector<string>transferlogs;
	inline static fstream transferlog;
public:
	static void ShowTransferLogScreen()
	{
		DrawScreeen("Transfer Log Screen");
		
	}
	static void RegisterTransferLog(int ind, int ind2, double amount, string time, vector<clsBankClient>& clients)
	{
		transferlog.open("transferlog.txt", ios::app);
		if (transferlog.is_open())
		{
			if (!time.empty() && time.back() == '\n')
				time.pop_back();

			string line = "";
			time[time.length() - 1] = '\0';
			line += time + "#//#" + clients[ind].AccountNumber + "#//#" + clients[ind2].AccountNumber + "#//#" + to_string(amount) +
				"#//#" + to_string(clients[ind].Balance) + "#//#" + to_string(clients[ind2].Balance) + "#//#" + clsGlobal::user1.UserName + "\n";
			transferlogs.push_back(line);
			transferlog << line;
			transferlog.close();
		}
	}
	static void TransferLog()
	{
		string line;
		cout << left << setw(30) << "Date\\Time" << setw(15) << "s.account" << setw(15) << "d.account" <<
			setw(15) << "Amount" << setw(15) << "s.Balance" << setw(15) << "d.Balance" << setw(15) << "User" << "\n";
		transferlog.open("transferlog.txt", ios::in);
		if (transferlog.is_open())
		{
			while (getline( transferlog,line))
			{
				vector<string>v = clsBankClient::SplitLine(line);
				if (v.size() < 7) continue; 
				cout << left << setw(30) << v[0] << setw(15) << v[1] << setw(15) << v[2] << setw(15) << v[3] << setw(15) << v[4]
					<< setw(15) << v[5] << setw(15) << v[6] << "\n";
			}
			transferlog.close();
		}
	}
};