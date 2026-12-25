#include "Authentication.h"

using namespace std;

// Function untuk sign up
void SignUp(vector<Account>& AkunBuatan, int& nambah_user, int& user_fn, int& login_y)
{
    Account akun_baru;

    // Input username
    cout << "Masukkan Username anda : ";
    cin >> akun_baru.user.username;

    // Input password
    cout << "Masukkan Password anda : ";
    cin >> akun_baru.user.password;

    user_fn = nambah_user;
    akun_baru.user_id = user_fn;

    // Menambahkan akun baru
    AkunBuatan.push_back(akun_baru);

    nambah_user++;
    login_y++;

    cout << "Register Berhasil" << endl;
}

// Function untuk sign in
void SignIn(const vector<Account>& AkunLu, int& jumlah_user, int& user_fn, int& login_y)
{
    string nama_user;
    string password_user;

    user_fn = -1;

    while (user_fn == -1)
    {
        // Input username
        cout << "Masukkan Username anda : ";
        cin >> nama_user;

        // Input password
        cout << "Masukkan Password anda : ";
        cin >> password_user;

        for (int y = 0; y < jumlah_user; y++)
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