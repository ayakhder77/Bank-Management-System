#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsListCCurrency.cpp"
#include"clsFindCurrency.cpp"
#include"clsUpdateCurrencyRate.cpp"
#include"clsCurrencyCalculator.cpp"
using namespace std;
class clsMainCurrencyScreen :public clsScreen
{
	enum enChoice
	{
		showcurrencylist = 1, findcurrency = 2, currencycalculator = 3, updatecurrency = 4, mainmenu = 5
	};
	static void GoBackToMainScreen()
	{
		cout << "Press any key to go back to main currency menu....";
		system("pause>0");
		system("cls");

	}



	static void _ShowCurrencyList()
	{
		clsListCCurrency::ShowCurrencyList();
	}
	static void _FindCurrency()
	{
		clsFindCurrency::FindCurrency();
	}
	static void _CurrencyCalculator()
	{
		clsCurrencyCalculator::CurrencyCalculatorScreen();
	}
	static void _UpdateCurrency()
	{
		clsUpdateCurrencyRate::UpdateCurrencyRate();
	}
	static enChoice  ReadChoice()
	{
		int choice;
		do
		{
			cin >> choice;
		} while (choice < 1 || choice>5);
		return (enChoice)choice;
	}

public:
	static void MainMenue()
	{
		clsScreen::DrawScreeen("Currency Exchange Screen");
		cout << "\t\t\t\t[1]: Show Currency List\n";
		cout << "\t\t\t\t[2]: Find Currency\n";
		cout << "\t\t\t\t[3]: Currency Calculator\n";
		cout << "\t\t\t\t[4]: Update Currency\n";
		cout << "\t\t\t\t[5]: Main Menu\n";
		cout << "\t\t\t--------------------------------------------------------------------------\n";
		cout << "\t\t\t\tChoose what do you want from 1 to 5: ";

	}
	static void PerformCurrencyExchangeOperations()
	{
		enChoice choice;

		do
		{
			MainMenue();
			choice = ReadChoice();
			switch (choice)
			{
			case enChoice::showcurrencylist:
				system("cls");
				_ShowCurrencyList();
				break;
			case enChoice::findcurrency:
				system("cls");
				_FindCurrency();
				break;
			case enChoice::currencycalculator:
				system("cls");
				_CurrencyCalculator();
				break;
			case enChoice::updatecurrency:
				system("cls");
				_UpdateCurrency();
				break;
			case enChoice::mainmenu:
				system("cls");
				return;
			}
			if (choice != enChoice::mainmenu)
			{
				GoBackToMainScreen();
			}
		} while (choice != enChoice::mainmenu);

	}

};