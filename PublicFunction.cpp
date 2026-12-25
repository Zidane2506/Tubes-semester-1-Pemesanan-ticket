#include "PublicFunction.h"

void HeaderMaker(const string& teks)
{
    string garis(teks.length(), '=');

    cout << garis << endl;
    cout << teks << endl;
    cout << garis << endl;
}