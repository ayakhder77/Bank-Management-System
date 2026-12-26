#pragma once
#include<iostream>
#include"clsFindCurrency.cpp"
using namespace std;
class clsUpdateCurrencyRate:clsScreen
{
private:
	static string GetCurrencyCode()
	{
		string currencycode;
		cout << "Enter currency code: ";
		cin >> currencycode;
		return currencycode;
	}

public:
	static void UpdateCurrencyRate()

	{
		DrawScreeen("Update Currency Rate");
		int index = clsFindCurrency::FindCurrencyByCurrencyCode(GetCurrencyCode());
		if (index != -1)
		{

			vector<clsCurrency>v = clsListCCurrency::vCurrencies();
			cout << "Current Rate: " << v[index].Rate << endl;
			cout << "Are you sure you want to update the rate for " << v[index].CurrencyName << " (Y/N): ";
			char choice;
			cin >> choice;
			if (choice == 'Y' || choice == 'y')
			{
				float newrate;
				cout << "Enter new rate: ";
				cin >> newrate;
				v[index].Rate = newrate;
				fstream file;
				file.open("C:\\Users\\DELL\\source\\repos\\Bank_System\\Bank_System\\currency.txt", ios::out);
				if (file.is_open())
				{
					for (int i = 0; i < v.size(); i++)
					{
						string line = v[i].Country + "#//#" + v[i].CurrencyCode + "#//#" + v[i].CurrencyName + "#//#" + to_string(v[i].Rate) + "\n";
						file << line;
					}
					file.close();
					cout << "Currency rate updated successfully!\n";
				}
				else
				{
					cout << "Error opening file!\n";
				}
			}
			else
			{
				cout << "Currency not found!\n";
			}
		}
	}
};
