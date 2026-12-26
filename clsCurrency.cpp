#include<iostream>
using namespace std;
class clsCurrency
{
private:
	enum enMode
	{
		empty=0,udate=1
	};
	string _country;
	string _currencyCode;
	string _currencyName;
	float _rate;
public:
	clsCurrency(string country, string currencyCode, string currencyName, float rate)
	{
		_country = country;
		_currencyCode = currencyCode;
		_currencyName = currencyName;
		_rate = rate;
	}
	string GetCountry()const
	{
		return _country;
	}
	void SetCountry(string country)
	{
		_country = country;
	}
	__declspec(property(get = GetCountry, put = SetCountry))string Country;
	string GetCurrencyCode()const
	{
		return _currencyCode;
	}
	void SetCurrencyCode(string currencyCode)
	{
		_currencyCode = currencyCode;
	}
	__declspec(property(get = GetCurrencyCode, put = SetCurrencyCode))string CurrencyCode;
	string GetCurrencyName()const
	{
		return _currencyName;
	}
	void SetCurrencyName(string currencyName)
	{
		_currencyName = currencyName;
	}
	__declspec(property(get = GetCurrencyName, put = SetCurrencyName))string CurrencyName;
	float GetRate()const
	{
		return _rate;
	}
	void SetRate(float rate)
	{
		 _rate= rate;
	}
	__declspec(property(get = GetRate, put = SetRate))float Rate;
};