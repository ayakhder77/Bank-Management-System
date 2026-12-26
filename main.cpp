#pragma once

#include"clsMainScreen.cpp"
int main()
{

	while (true)
	{
		if (!clsMainScreen::ShowMainMenue())
			break;
	}
}