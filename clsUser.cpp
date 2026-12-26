#pragma once
#include<iostream>
#include<string>
#include"clsBankClient.cpp"
#include"clsPerson.cpp"
using namespace std;
class clsUser:public clsPerson
{
private:
	inline static bool _flag2;
	string _username;
	string _password;
	int _permissions;
	enum enPermissions
	{
		eAll = -1,
		pListClients = 1,        
		pAddNewClient = 2,       
		pDeleteClient = 4,       
		pUpdateClients = 8,      
		pFindClient = 16,        
		pTranactions = 32,       
		pManageUsers = 64,
		pUsersRegister=128
	};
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
	
	static string ConvertRecordToLine(clsUser user, string separator = "#//#")
	{
		string line = "";
		line += user.FirstName + separator;
		line += user.SecondName + separator;
		line += user.Phone + separator;
		line += user.Email + separator;
		string pass = user.GetPassword();
		line += user.UserName + separator;
		line += Encrypt(pass) + separator;
		line += to_string(user.GetPermissions());
		return line;
	}
	
	static clsUser CopyValuesToObject(vector<string>& v)
	{
		clsUser user;
		if (v.size() == 7)
		{
			user.SetFirstName(v[0]);
			user.SetSecondName(v[1]);
			user.SetPhone(v[2]);
			user.SetEmail(v[3]);
			user.SetUserName(v[4]);
			v[5] = Decrypt(v[5]);
			user.SetPassword (v[5]);
			user.SetPermissions(stod(v[6]));
		}
		return user;
	}
	
public:
	static string Encrypt(string password)
	{
		for (int i = 0;i < password.length();i++)
		{
			password[i] = char(int(password[i]) + 2);
		}
		return password;
	}
	static string Decrypt(string password)
	{
		for (int i = 0;i < password.length();i++)
		{
			password[i] = char(int(password[i]) - 2);
		}
		return password;
	}
	static int ReadPermissionsToSet()
	{
		int Permissions = 0;
		char Answer;

		cout << "Do you want to give full access? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			return -1;

		cout << "Show Client List? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pListClients;

		cout << "Add New Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pAddNewClient;

		cout << "Delete Client ? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pDeleteClient;
		cout << "Update Client ? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pUpdateClients;

		cout << "Find Client ? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pFindClient;

		cout << "Transaction List ? y / n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pTranactions;

		cout << "Manage users List? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pManageUsers;

		cout << "Users Register? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions += enPermissions::pUsersRegister;
		return Permissions;
	}
	string GetUsrname()
	{
		return _username;
	}
	void SetUserName(string username)
	{
		_username = username;
	}
		_declspec(property(get = GetUsrname, put = SetUserName))string UserName;
	string GetPassword()
	{
		return _password;
	}
	void SetPassword(string password)
	{
		_password = password;
	}
	_declspec(property(get = GetPassword, put = SetPassword))string Password;
	int GetPermissions()
	{
		return _permissions;
	}
	void SetPermissions(int permissions)
	{
		_permissions = permissions;
	}
	_declspec(property(get = GetPermissions, put = SetPermissions))int Permissions;
	enum enState
	{
		addedsuccessfully = 1, alreadyexist = 2, notexist = 3, failedsaveinfile = 4, emptyVector = 5
	};
	static enState UpdateFile(vector<clsUser>& users)
	{
		if (users.size() == 0)
			return enState::emptyVector;
		else
		{

		fstream clientsdata;
			clientsdata.open("users.txt", ios::out);
			if (clientsdata.is_open())
			{
				for (int i = 0;i < users.size();i++)
				{
		
					clientsdata << ConvertRecordToLine(users[i]) << "\n";
				}
				return enState::addedsuccessfully;
			}
			return enState::failedsaveinfile;
		}
			
	}
	static string ReadUserName()
	{
		cout << "Enter User Name: ";
		string s;
		cin >> s;
		return s;
	}
	static vector<clsUser> CopyObjectsToVector()
	{
		fstream Users;
		vector<clsUser>users;
		string line;
		Users.open("users.txt", ios::in);
		if (Users.is_open())
		{
			while (getline(Users, line))
			{
				vector<string>splitted = SplitLine(line);
				if (splitted.size() == 7)
					users.push_back(CopyValuesToObject(splitted));
			}
		}
		Users.close();
		return users;
	}
	

	static clsUser IsFound(vector<clsUser>users ,string username)
	{

		for (int i = 0;i < users.size();i++)
		{
			if (users[i].UserName == username)
				return users[i];
		}
		clsUser user;
		user.UserName = "";
		return user;
	}
	static int IsFound2(vector<clsUser>users, string username)
	{

		for (int i = 0;i < users.size();i++)
		{
			if (users[i].UserName == username)
				return i;
		}
		return -1;
	}
	static int IsFound2(vector<clsUser>users, string username,string password)
	{

		for (int i = 0;i < users.size();i++)
		{
			if (users[i].UserName == username && users[i].Password==password)
				return i;
		}
		return -1;
	}
	static bool IsEmpty(clsUser user)
	{
		if (user.UserName == "")
			return true;
		return false;
	}
	static clsUser ReadUserData()
	{
		clsUser user;
		string firstname;
		cout << "Enter first name: ";
		cin >> firstname;
		user.FirstName = firstname;
		string secondname;
		cout << "Enter second name: ";
		cin >>secondname;
		user.SecondName = secondname;
		string phone;
		cout << "Enter phone: ";
		cin >> phone;
		user.Phone = phone;
		string email;
		cout << "Enter email: ";
		cin >> email;
		user.Email = email;
		string password;
		cout << "Enter password: ";
		cin >> password;
		user.Password = password;
		int permissions=ReadPermissionsToSet();
		user.Permissions = permissions;
		return user;
	}
	static void PrintUserData(clsUser user)
	{
		cout << "\t\t\t\tUser Details\n";
		cout << "First Name: " << user.FirstName << "\n";
		cout << "Second Name: " << user.SecondName << "\n";
		cout << "Email: " << user.Email << "\n";
		cout << "Phone: " << user.Phone << "\n";
		cout << "User Name: " << user.UserName << "\n";
		cout << "Password: " << user.Password << "\n";
		cout << "Permissions: " << user.Permissions << "\n";
	}
	
	static enState _AddUser(vector<clsUser>&users)
	{
		string username = ReadUserName();
		clsUser user = IsFound(users, username);
		if (IsEmpty(user))
		{
			user = ReadUserData();
			user.UserName = username;
			return AppendClientToFile(user);
		}
		else
			return enState::alreadyexist;
		}
	static enState AppendClientToFile(const clsUser& user)
	{
		fstream file;
		file.open("users.txt", ios::out | ios::app);
		if (file.is_open())
		{
			file << ConvertRecordToLine(user) << "\n";
			file.close();
			return enState::addedsuccessfully;
		}
		return enState::failedsaveinfile;
	}
	static bool _FindUser(vector<clsUser>users)
	{
		string username=ReadUserName();
		clsUser user = IsFound(users, username);
		if (IsEmpty(user))
			return false;
		else
		{
			PrintUserData(user);
			return true;
		}
	}
	static enState _UpdateUser()
	{
		vector<clsUser>users = CopyObjectsToVector();
		string username = ReadUserName();
		int index = IsFound2(users,username);
		if (index==-1)
			return enState::notexist;
		else 
		{ 
			PrintUserData(users[index]);
			users[index]=ReadUserData();
			users[index].UserName = username;
			return UpdateFile(users);
		}
			 
	}
	static enState _DeleteUser()
	{
		vector<clsUser>users = CopyObjectsToVector();
		string username = ReadUserName();
		int  index= IsFound2(users, username);
		if (index==-1)
			return enState::notexist;
		else
		{
			PrintUserData(users[index]);
			users.erase(users.begin() + index);
				return UpdateFile(users);
		}
	}
	
};