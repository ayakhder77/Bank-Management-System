#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsListCCurrency.cpp"
using namespace std;
class clsFindCurrency :public clsScreen
{
private:
	static int ReadChoice()
	{
		int choice;
		do
		{
			cout << "Enter your choice: ";
			cin >> choice;
		} while (choice < 1 || choice>2);
		return choice;
	}
	static int FindCurrencyByCountry(string country)
	{
		vector<clsCurrency> v = clsListCCurrency::vCurrencies();
		for (int i = 0; i < v.size(); i++)
		{
			if (v[i].Country == country)
				return i;
		}
		return -1;
	}
	
public:
	static int FindCurrencyByCurrencyCode(string currencyCode)
	{
		vector<clsCurrency> v = clsListCCurrency::vCurrencies();
		for (int i = 0; i < v.size(); i++)
		{
			if (v[i].CurrencyCode == currencyCode)
				return i;
		}
		return -1;
	}
	static void FindCurrency()
	{
		DrawScreeen("Find Currency");
		cout << "[1]: Find by Country\n";
		cout << "[2]: Find by Currency Code\n";
		int choice = ReadChoice();
		vector<clsCurrency> v = clsListCCurrency::vCurrencies();
		if (choice == 1)
		{
			string country;
			cout << "Enter Country: ";
			cin >> country;
			int index = FindCurrencyByCountry(country);
			if (index != -1)
			{
				cout << "\nCountry: " << v[index].Country << endl;
				cout << "Currency Code: " << v[index].CurrencyCode << endl;
				cout << "Currency Name: " << v[index].CurrencyName << endl;
				cout << "Rate: " << v[index].Rate << endl;
			}
			else
			{
				cout << "Currency not found!" << endl;
			}
		}
		else if (choice == 2)
		{
			string currencyCode;
			cout << "Enter Currency Code: ";
			cin >> currencyCode;
			int index = FindCurrencyByCurrencyCode(currencyCode);
			if (index != -1)
			{
				cout << "Country: " << v[index].Country << endl;
				cout << "Currency Code: " << v[index].CurrencyCode << endl;
				cout << "Currency Name: " << v[index].CurrencyName << endl;
				cout << "Rate: " << v[index].Rate << endl;
			}
			else
			{
				cout << "Currency not found!" << endl;
			}
		}
	}
	

};