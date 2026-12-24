#include<iostream>
using namespace std;

// Function permbuat '==='
void HeaderMaker(string teks)
{
	string garis(teks.length(), '=');

	cout << garis << endl;
	cout << teks << endl;
	cout << garis << endl;
}