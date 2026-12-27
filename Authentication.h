#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <iostream>
#include <string>
#include <vector>
#include "Order.h"
#include "PublicFunction.h"

using namespace std;

// Struktur data akun
struct User
{
    string role = "User";
    string username;
    string password;
};

struct Account
{
    int user_id;
    User user;
    vector<Ticket> tiket;
};

// Deklarasi function
void SignUp(vector<Account>& AkunBuatan, int& nambah_user, int& user_fn, int& login_y);
void SignIn(const vector<Account>& AkunLu, int& jumlah_user, int& user_fn, int& login_y);

#endif