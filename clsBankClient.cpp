#pragma once
#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>
#include "clsPerson.cpp"
using namespace std;
class clsBankClient: public clsPerson
{
private:
	inline static bool _flag = false;
	string _pincode;
	string _accountnumber;
	double _balance;
	
	static clsBankClient CopyValuesToObject(vector<string>& v)
	{
		clsBankClient client;
		if (v.size() == 7)
		{
			client.SetFirstName(v[0]);
			client.SetSecondName(v[1]);
			client.SetPhone(v[2]);
			client.SetEmail(v[3]);
			client.SetPincode(v[4]);
			client.SetAccountNumber(v[5]);
			client.SetBalance(stod(v[6]));
		}
		return client;
	}
	
	static string ConvertRecordToLine(clsBankClient client,string separator="#//#")
	{
		string line = "";
		line += client.FirstName + separator;
		line += client.SecondName + separator;
		line += client.Phone + separator;
		line += client.Email + separator;
		line += client.Pincode + separator;
		line += client.AccountNumber + separator;
		line +=to_string( client.Balance);
		return line;
	}
	
	static bool AreYouSure()
	{
		cout << "Are You sure to delete this client Y||N: ";
		char c;
		cin >> c;
		if (toupper(c) == 'Y')
			return true;
		return false;
	}
public:
	static vector<string> SplitLine(string line, string separator = "#//#")
	{
		int pos;
		vector<string>v;
		while ((pos = line.find(separator)) != string::npos)
		{

			v.push_back(line.substr(0, pos));
			line.erase(0, pos + separator.length());
		}
		v.push_back(line);
		return v;
	}
	static bool UpdateFile(vector<clsBankClient>& clients, string filename)
	{

		fstream clientsdata;
		if (_flag)
		{
			clientsdata.open(filename, ios::out);
			if (clientsdata.is_open())
			{
				for (int i = 0;i < clients.size();i++)
					clientsdata << ConvertRecordToLine(clients[i]) << "\n";
				return true;
			}
			return false;
		}
		else
		{
			cout << "Error,couldn't save empty clients\n";
			return false;
		}
	}
	static string ReadAccountNumber()
	{
		cout << "\t\t\t\tEnter Account Number: ";
		string acccountnumber;
		cin >> acccountnumber;
		return acccountnumber;
	}
	static string ReadAccountNumber(string msg)
	{
		cout << "\t\t\t\t"<<msg;
		string acccountnumber;
		cin >> acccountnumber;
		return acccountnumber;
	}
	string GetPincode()const
	{
		return _pincode;
	}
	void SetPincode(string pincode)
	{
		_pincode = pincode;

	}
	_declspec(property(get = GetPincode, put = SetPincode))string Pincode;
	string GetAccountNumber()const
	{
		return _accountnumber;
	}
	void SetAccountNumber(string accountnumber)
	{
		_accountnumber = accountnumber;

	}
	_declspec(property(get = GetAccountNumber, put = SetAccountNumber))string AccountNumber;
	double GetBalance()const
	{
		return _balance;
	}
	void SetBalance(double balance)
	{
		_balance = balance;

	}
	_declspec(property(get = GetBalance, put = SetBalance))double Balance;
	static vector<clsBankClient> CopyObjectsToVector()
	{
		fstream Clients;
		vector<clsBankClient>clients;
		string line;
		 _flag = false;
		Clients.open("Clients.txt", ios::in);
		if (Clients.is_open())
		{
			while (getline(Clients, line))
			{
				vector<string>splitted = SplitLine(line);
				if (splitted.size() == 7)
					clients.push_back(CopyValuesToObject(splitted));
			}
			_flag = true;
		}
		else
			_flag = false;
		Clients.close();
		return clients;
	}
	static int FindClient(string accountnumber,vector<clsBankClient>&clients)
	{
		 
		for (int i = 0;i < clients.size();i++)
		{
			if (clients[i].GetAccountNumber() == accountnumber)
			{
				
				return i;
			}
		}
		return -1;
	}
	static bool IsEmptyClient(int index)
	{
		if (index==-1)
			return true;
		return false;
	}
	static void PrintClient(clsBankClient client)
	{
		
		cout << "__________________________________________________\n";
		cout << "Firest Name: " << client.GetFirstName()<<"\n";
		cout << "Second Name: " << client.GetSecondName()<<"\n";
		cout << "Phone: " << client.GetPhone()<<"\n";
		cout << "Email: " << client.GetEmail()<<"\n";
		cout << "Pincode: " << client.GetPincode()<<"\n";
		cout << "Account Number: " << client.GetAccountNumber()<<"\n";
		cout << "Balance: " << client.GetBalance()<<"\n";
		cout << "__________________________________________________\n";
	 }
	 static void ReadNewData(int index,vector<clsBankClient>&clients)
	{
		 cout << "Enter  Data\n";

		 cout << "Enter First Name: ";
		 string firstname;
		 cin >> firstname;
		 clients[index].FirstName = firstname;
		 cout << "Enter Second Name: ";
		 string secondname;
		 cin >> secondname;
		 clients[index].SecondName = secondname;
		 cout << "Enter Phone: ";
		 string phone;
		 cin >> phone;
		 clients[index].Phone = phone;
		 cout << "Enter Email: ";
		 string email;
		 cin >> email;
		 clients[index].Email = email;
		 cout << "Enter Pincode: ";
		 string pincode;
		 cin >> pincode;
		 clients[index].Pincode = pincode;
		 cout << "Enter Balance: ";
		 double balance;
		 cin >> balance;
		 clients[index].Balance = balance;
		 
	}
	 enum enUpdateState
	 {
		 successed,failedInSave,failedNotFound,
	 };
	static enUpdateState UpdateClient(string accountnumber, vector<clsBankClient>&clients)
	{
		int index = clsBankClient::FindClient(accountnumber,clients);
		if (!clsBankClient::IsEmptyClient(index))
		{
			clsBankClient::PrintClient(clients[index]);
			clsBankClient::ReadNewData(index, clients);

			if (clsBankClient::UpdateFile(clients, "Clients.txt"))
				return enUpdateState::successed;
			else
				return enUpdateState::failedInSave;

		}
		else
			return enUpdateState::failedNotFound;
			

	}
	static bool AppendClientToFile(const clsBankClient& client)
	{
		fstream file;
		file.open("Clients.txt", ios::out | ios::app);
		if (!file.is_open())
			return false;

		file << ConvertRecordToLine(client) << "\n";
		file.close();
		return true;
	}
	static string ReadText(string msg)
	{
		cout << msg;

		while (true)
		{
			string s;
			getline(cin >> ws, s);
			if (s.find("#//#") != string::npos)
			{
				cout << "Invalid input,try again\n";
				continue;
			}
			return s;
		}
	}
	static double ReadBalance(const string& msg)
	{
		double value;
		cout << msg;
		while (!(cin >> value) || value < 0)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid number, try again: ";
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return value;
	}
	enum enDeleteResults
	{
		delsuccessed, delfailedsave, delcancelled, delfailedNotfound
	};
		static enDeleteResults DeleteClient(vector<clsBankClient>& clients,string accountnumber)
		{
			
			int index = FindClient(accountnumber, clients);
			
			if (index != -1)
			{
				clsBankClient::PrintClient(clients[index]);
				bool sure = AreYouSure();
				if (sure)
				{
					clsBankClient deleted = clients[index];
					clients.erase(clients.begin() + index);
					if (UpdateFile(clients, "Clients.txt"))
					{

						return enDeleteResults::delsuccessed;
					}
					else
					{
						clients.insert(clients.begin() + index, deleted);
						return enDeleteResults::delfailedsave;
					}
				}
				else
					enDeleteResults::delcancelled;

			}
			else
				return enDeleteResults::delfailedNotfound;
		}
		enum enState
		{
			notfound,valid,notvalid,
		};
		static enState Withdraw(vector<clsBankClient>&clients,string accountnumber,int index)
		{
			double amount;
				if (index == -1)
					return enState::notfound;
				else
				{
					PrintClient(clients[index]);
					amount = ReadBalance("\t\t\t\tEnter amount you want to withdraw: ");
					if (amount < clients[index].Balance)
					{
						clients[index].Balance -= amount;
						UpdateFile(clients, "Clients.txt");
						return enState::valid;
					}
					return enState::notvalid;
				}
			} 
		static enState Deposit(vector<clsBankClient>&clients, string accountnumber,int index)
		{
			double amount;
			if (index == -1)
				return enState::notfound;
			else 
			{
				PrintClient(clients[index]);
				amount = ReadBalance("\t\t\t\tEnter amount you want to deposit: ");
				if (amount > 0)
				{
					clients[index].Balance += amount;
					UpdateFile(clients, "Clients.txt");
					return enState::valid;
				}
				else
					return enState::notvalid;
			}
			
		}
		static enState TotalBalance(vector<clsBankClient>clients, string accountnumber,int index)
		{
			if (index == -1)
				return enState::notfound;
			else
				return enState::valid;
		}
		static string NumberToText(int number)
		{
			string arr[] = { "","one","two","three","four","five","six","seven","eight","nine","ten","eleven"
				,"twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eightteen","nineteen" };
			string arr2[] = { "","Twinty","Thirty","Fourty","Fivety","Sixty","Seventy","Eighty","Ninety" };
			if (number == 0)
				return "zero";
			else if (number < 20)
				return arr[number];
			else if (number < 100)
			{
				if (number % 10 != 0)
					return arr2[(number / 10) - 1] + " " + arr[number % 10];
				else
					return arr2[(number / 10) - 1];
			}
			else if (number < 1000)
			{
				if (number % 100 != 0)
					return arr[number / 100] + " hundred " + NumberToText(number % 100);
				else
					return arr[number / 100] + " hundred ";
			}
			else if (number < 1000000)
			{
				if (number % 1000 != 0)
					return NumberToText(number / 1000) + " thousand "+NumberToText(number%1000) ;
				else
					return NumberToText(number / 1000) + " thousand ";
			}
			else if (number < 10000000)
			{
				if (number % 1000000 != 0 )
					return arr[number / 1000000] + " million " + NumberToText(number % 1000000) ;
				else
					return arr[number / 1000000] + " million ";
			}
		}
	
};


