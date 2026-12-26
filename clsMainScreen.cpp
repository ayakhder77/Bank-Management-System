#pragma once
#include<iostream>
#include"clsBankClient.cpp"
#include"clsScreen.cpp"
#include"clsDeleteClient.cpp"
#include"clsAddClient.cpp"
#include"clsShowClients.cpp"
#include"clsUpdateClient.cpp"
#include"clsFindClient.cpp"
#include"clsTransactionScreen.cpp"
#include"clsManageUsers.cpp"
#include"clsLogin.cpp"
#include"clsGlobal.cpp"
#include"clsUsersregister.cpp"
#include"clsMainCurrencyScreen.cpp"
using namespace std;
class clsMainScreen: public clsScreen
{
private:
	enum enChoice
	{
		showclientlist = 1, addclient = 2, deleteclient = 3, updateclient = 4, findclient = 5,
		transaction = 6, manageusers = 7,loginregisterscreen=8, currencyexchange=9, logout = 10

	};
	
	static int ReadChoice()
	{
		int choice;
		do
		{
			cin >> choice;
			
		} while (choice < 1 || choice>10);
		return choice;
	}
	static void PerformMainMenueScreenOperation(int choice, vector<clsBankClient>& clients)
	{
		
		switch(choice)
		{
		case enChoice::showclientlist:
			system("cls");
			clsShowClients::ListClients();
			break;
		case enChoice::addclient:
			system("cls");
			clsAddClient::AddNewClient(clients);
			break;
		case enChoice::deleteclient:
			system("cls");
			clsDeleteClient::ShowDeleteClient();
			break;
		case enChoice::updateclient:
			system("cls");
			clsUpdateClient::ShowUpdateClient();
			break;
		case enChoice:: findclient:
			system("cls");
			clsFindClient::FindClient();
			break;
		case enChoice::transaction:
			clsTransactionScreen::PerformTransactionOp();
			break;
		case enChoice::manageusers:
			system("cls");
			clsManageUsers::PerformManageUsersOperations();
		case enChoice::loginregisterscreen:
			system("cls");
			clsUsersregister::PrintUsersRegisters();
			break;
		case enChoice::currencyexchange:
			system("cls");
			clsMainCurrencyScreen::PerformCurrencyExchangeOperations();
			break;	
		case enChoice::logout:
			clsGlobal::user1.UserName = "";
			system("cls");
			return;
		}
	}
	static void MainMenue()
	{
		clsScreen::DrawScreeen("Main Screen");
		cout << "\t\t\t\t[1]: Show client list\n";
		cout << "\t\t\t\t[2]: Add New client\n";
		cout << "\t\t\t\t[3]: Delete client\n";
		cout << "\t\t\t\t[4]: Update client\n";
		cout << "\t\t\t\t[5]: Find client\n";
		cout << "\t\t\t\t[6]: Transaction\n";
		cout << "\t\t\t\t[7]: Manage users\n";
		cout << "\t\t\t\t[8]: Log in Register Screen\n";
		cout << "\t\t\t\t[9]: Currency Exchange\n";
		cout << "\t\t\t\t[10]: Log out\n";
		cout << "\t\t\t--------------------------------------------------------------------------\n";
		cout << "\t\t\t\tChoose what do you want from 1 to 10: ";
		
	}
	static void BackToMainScreen()
	{
		cout << "Press any key to go back main menue....";
		system("pause>0");
		system("cls");
	}
public:
	inline static bool loginsuccessed;
	static bool ShowMainMenue()
	{
		bool loggedin = false;
		
		 if (!loggedin)
		 {
			 clsLogin::ShowLoginScreen();
			loginsuccessed= clsLogin::Login();
			 system("cls");
			 loggedin = true;
		 }
		 if (!loginsuccessed)
			 return false;
		 else
			 clsUsersregister::WriteCurrentUser();
		enChoice choice;
		do
		{
			MainMenue();
			 choice = (enChoice)ReadChoice();
			vector<clsBankClient>clients = clsBankClient::CopyObjectsToVector();
			PerformMainMenueScreenOperation(choice, clients);
			if(choice!=10)
			BackToMainScreen();
		} while (choice != 10);
		return true;
	}
};
