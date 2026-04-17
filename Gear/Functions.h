#pragma once
#include <iostream>
#include <windows.h>
#include <vector>
#include <string.h>
#include <string>
#include <locale.h>
#include <tuple>
using namespace std;

inline int cast_to_int(string input)
{
	int output;
	try { output = stoi(input); }
	catch (exception error)
	{
		cout << "error, " << error.what() << "\n";
		output = -1;
	}
	return output;
}