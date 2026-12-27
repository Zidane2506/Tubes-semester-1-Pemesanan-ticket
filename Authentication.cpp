#include "Authentication.h"

using namespace std;

// Function untuk sign up
void SignUp(vector<Account> &Akun, int &nambah_user, int &user_fn, int &login_y)
{
    Account akun_baru;

    while (true)
    {
        // Input username
        cout << "Masukkan Username anda : ";
        getline(cin >> ws, akun_baru.user.username);

        // Input password
        cout << "Masukkan Password anda : ";
        getline(cin >> ws, akun_baru.user.password);

        int kesamaan = 0;
        for (int i = 0; i < Akun.size(); i++)
        {
            if (akun_baru.user.username == Akun[i].user.username)
            {
                kesamaan++;
            }
        }

        if (kesamaan > 0) {
            HeaderMaker("!!!  Username sudah dipakai  !!!");
            continue;
        }

        akun_baru.user_id = Akun.size();
        user_fn = akun_baru.user_id;

        // Menambahkan akun baru
        Akun.push_back(akun_baru);

        nambah_user++;
        login_y++;

        cout << "Register Berhasil" << endl;
        break;
    }
}

// Function untuk sign in
void SignIn(const vector<Account> &AkunLu, int &jumlah_user, int &user_fn, int &login_y)
{
    string nama_user;
    string password_user;

    user_fn = -1;

    while (user_fn == -1)
    {
        // Input username
        cout << "Masukkan Username anda : ";
        getline(cin >> ws, nama_user);

        // Input password
        cout << "Masukkan Password anda : ";
        getline(cin >> ws, password_user);

        for (int y = 0; y < AkunLu.size(); y++)
        {
            if (nama_user == AkunLu[y].user.username &&
                password_user == AkunLu[y].user.password)
            {
                user_fn = y;
                break;
            }
        }

        if (user_fn != -1)
        {
            cout << "Login Berhasil" << endl;
        }
        else
        {
            cout << "Username atau Password mungkin salah" << endl;
        }
    }

    login_y++;
}