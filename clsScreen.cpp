#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<ctime>
#include"clsGlobal.cpp"
using namespace std;
class clsScreen
{
public:
	static void DrawScreeen(string screenMsg)
	{
		cout << "\t\t\t--------------------------------------------------------------------------\n";
		cout << "\t\t\t\t\t\t\t"<<screenMsg<<"\n";
		cout << "\t\t\t--------------------------------------------------------------------------\n";
	    cout << "\t\t\tUSER: " << clsGlobal::user1.UserName << "\n";
		cout <<"\t\t\t"<< GetTime()<<"\n";
	}
	static string GetTime()
	{
		time_t totalseconds = time(0);
		char buffer[26];
		ctime_s(buffer, sizeof(buffer), &totalseconds);
		buffer[strlen(buffer) - 1] = '\0';
		return buffer;
	}
};