#pragma once
using namespace std;
#include<fstream>
#include"clsGlobal.cpp"
#include"clsScreen.cpp"
#include"clsUser.cpp"
class clsUsersregister:clsScreen
{
private:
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
public:
	static void ShowUsersRegisterScreen()
	{
		DrawScreeen("Users Register Screen");
	}
	inline static fstream usersregisterd;
	static void WriteCurrentUser()
	{
		usersregisterd.open("usersregisterd.txt", ios::app);
		if (usersregisterd.is_open())

		{
			usersregisterd << clsScreen::GetTime()<< "#//#" << clsGlobal::user1.UserName
				<< "#//#" <<clsUser::Encrypt( clsGlobal::user1.Password) << "#//#" << clsGlobal::user1.Permissions<<"\n";
			
			usersregisterd.close();

		}	
	}
	
	static void PrintUsersRegisters()
	{
		if (clsGlobal::user1.Permissions == -1 || clsGlobal::user1.Permissions & 128 == 128)
			ShowUsersRegisterScreen();
		else
		{
			DrawScreeen("Access Denied! Contact your admin");
			return;
		}
		cout << "_________________________________________________________________________________________________________\n";
		cout << left << setw(30) << "Date\\time" << setw(15) << "Username" << setw(15) << "Password" << setw(15) << "Permissions" << "\n";
		usersregisterd.open("usersregisterd.txt", ios::in);
		cout << "_________________________________________________________________________________________________________\n";
		string line;
		if (usersregisterd.is_open())
		{
			while (getline(usersregisterd, line))
			{
				vector<string>v = SplitLine(line);
				cout << left << setw(30) << v[0] << setw(15) << v[1]
					<< setw(15) << v[2] << setw(15) << v[3] << "\n";

			}
		}
	}

};