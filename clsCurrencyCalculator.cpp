#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsFindCurrency.cpp"
using namespace std;
class clsCurrencyCalculator :clsScreen
{
private:
	static string ReadCurrencyCode(string msg)
	{
		string currencycode;
		cout << msg;
		cin >> currencycode;
		return currencycode;
	}
public:
	static void CurrencyCalculatorScreen()
	{
		DrawScreeen("Currency Calculator");
		string currencycode1 = ReadCurrencyCode("Enter currency code you want to convert from: ");
		string currencycode2 = ReadCurrencyCode("Enter currency code you want to convert to: ");
		float amount;
		cout << "Enter amount you want to convert: ";
		cin >> amount;
		vector<clsCurrency> v = clsListCCurrency::vCurrencies();
		int index1 = clsFindCurrency::FindCurrencyByCurrencyCode(currencycode1);
		int index2 = clsFindCurrency::FindCurrencyByCurrencyCode(currencycode2);
		if (index1 != -1 && index2 != -1)
		{
			float rate1 = v[index1].Rate;
			float rate2 = v[index2].Rate;
			float convertedamount = (amount / rate1) *rate2;
			cout << amount << " " << currencycode1 << " = " << convertedamount << " " << currencycode2 << "\n";
		}
		else
		{
			cout << "Invalid currency code(s) entered.\n";
		}
	}

};