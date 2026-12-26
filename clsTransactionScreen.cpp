#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsBankClient.cpp"
#include"clsDeposit.cpp"
#include"clsWithdraw.cpp"
#include"clsTotalBalance.cpp"
#include"clsGlobal.cpp"
#include"clsTransfer.cpp"
#include"clsTranferLog.cpp"
using namespace std;
class clsTransactionScreen :clsScreen
{
private:
	
	
	static void DrawTransactionmenue()
	{
			system("cls");
			clsScreen::DrawScreeen("Transaction Screen");
			cout << "\t\t\t\t[1]: Deposit\n";
			cout << "\t\t\t\t[2]: Withddraw\n";
			cout << "\t\t\t\t[3]: Total Balances\n";
			cout << "\t\t\t\t[4]: Transfer \n";
			cout << "\t\t\t\t[5]: Transfer Log\n";
			cout << "\t\t\t\t[6]: Main Menue\n";
			cout << "\t\t\t--------------------------------------------------------------------------\n";
	}
	static void GoBackToTransactionscreen()
	{
		cout << "Press any key to go back transaction screen......";
		system("pause>0");
		system("cls");
		DrawTransactionmenue();
	}
	enum enChoice
	{
		deposit = 1, withdraw = 2, totalbalance = 3,transfer=4,transferlogscreen=5, mainmenue = 6
	};
	static enChoice ReadChoice()
	{
		cout << "\t\t\t\tEnter choice from 1 to 6: ";
		int choice;
		cin >> choice;
		return (enChoice)choice;
	}
	
public:
	inline static vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
	static void PerformTransactionOp()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 32 == 32)
		{
			DrawTransactionmenue();
			enChoice choice;
			do
			{

				choice = ReadChoice();
				switch (choice)
				{
				case enChoice::deposit:
					system("cls");
					clsDeposit::DepositScreen();
					clsDeposit::Deposit(clients);
					GoBackToTransactionscreen();
					break;
				case enChoice::withdraw:
					system("cls");
					clsWithdraw::WithdrawScreen();
					clsWithdraw::Withdraw(clients);
					GoBackToTransactionscreen();
					break;
				case enChoice::totalbalance:
					system("cls");
					clsTotalBalance::TotalBalanceScreen();
					clsTotalBalance::TotalBalance(clients);
					GoBackToTransactionscreen();
					break;
				case enChoice::transfer:
					system("cls");
					clsTransfer::ShowTransferSccreen();
					clsTransfer::Transfer(clients);
					GoBackToTransactionscreen();
					break;
				case enChoice::transferlogscreen:
					system("cls");
					clsTransferLog::ShowTransferLogScreen();
					clsTransferLog::TransferLog();
					GoBackToTransactionscreen();
					break;
				case enChoice::mainmenue:
					return;

				}
			} while (choice != enChoice::mainmenue);
		}
		else
		{
			system("cls");
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
	}
};