#pragma once
#include<iostream>
#include"clsScreen.cpp"
#include"clsCurrency.cpp"
#include<fstream>
using namespace std;
class clsListCCurrency:clsScreen
{
	static vector<string>Split(string line, string separator = "#//#")
	{
		vector<string>v;
		size_t pos = 0;
		while ((pos = line.find(separator)) != string::npos)
		{
			v.push_back(line.substr(0, pos));
			line.erase(0, pos + separator.length());
		}
		v.push_back(line);
		return v;
	}
	static clsCurrency _GetCurrencyFromLine(string line)
	{
		vector<string> v = Split(line, "#//#");
		return clsCurrency(v[0], v[1], v[2], stof(v[3]));
	}
public:
	static vector<clsCurrency> vCurrencies()
	{
		vector<clsCurrency> v;
		fstream file;
		file.open("C:\\Users\\DELL\\source\\repos\\Bank_System\\Bank_System\\currency.txt", ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				v.push_back(_GetCurrencyFromLine(line));
			}
			if (v.size() == 0)
			{
				cout << "Empty file!" << endl;
				return v;
			}
			file.close();
		}
		else
		{
			cout << "Error opening file!" << endl;
		}
		return v;
	}

	static void ShowCurrencyList()
	{
		DrawScreeen("Currency List");
		cout << "\n\n_____________________________________________________________________________________________________\n";
		cout << left<<setw(35)<<"Country"<<setw(20)<<"Currency Code"<<setw(30)<<"Currency Name"<<setw(15)<<"Rate"<<"\n";
		cout << "______________________________________________________________________________________________________\n";
		vector<clsCurrency> v = vCurrencies();
		for (auto& currency : v)
		{
			cout << left<<setw(35) << currency.Country << setw(20) << currency.CurrencyCode << setw(30) << currency.CurrencyName << setw(15) << currency.Rate << endl;
		}
	}
};