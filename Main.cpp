#include <iostream>
#include "Authentication.h"
#include "Order.h"
#include "PublicFunction.h"
#include "StrukturDataEvent.h"
#include "Detail.h"
#include "TicketCheck.h"
using namespace std;

vector<Order> order;
vector<Order> daftar_order;

// Halaman Login Register
void AuthenticationSection(vector<Account> &Akunn, int &ist_login, int &user_usedd, int &user_rn)
{
    while (ist_login == 0)
    {
        // Milih login register
        int sign_in__or__sign_up;
        cout << "Selamat Datang, Harap daftar atau login terlebih dahulu" << endl;
        cout << "1. Sign Up" << endl;
        cout << "2. Sign In" << endl;
        cout << "3. Keluar" << endl;

        cout << "Pilihan : ";
        cin >> sign_in__or__sign_up;

        switch (sign_in__or__sign_up)
        {
        case 1:
            // Milih untuk Register
            SignUp(Akunn, user_rn, user_usedd, ist_login);
            break;
        case 2:
            //	Milih untuk login
            SignIn(Akunn, user_rn, user_usedd, ist_login);
            break;
        case 3:
            cout << "Keluar Aplikasi..." << endl;
            ist_login = -1; // Untuk keluar dari loop
            break;
        default:
            HeaderMaker("!!! Pilihan tidak valid !!!");
        }
    }
}

// Halaman Main Menu
void MainMenuSection(int &login_y, const Account &akun, const vector<Account> &daftar_akun, vector<DetailEvent> &event_lengkap, vector<Order> &daftar_order, vector<Band> &band)
{
    int pilihan;

    while (login_y == 1)
    {
        HeaderMaker("# Hi, " + akun.user.username + ". Apa yang ini and lakukan sekarang? #");
        if (akun.user.role == "User")
        {

            cout << "1. Cari event" << endl;
            cout << "2. Cek tiket" << endl;
            cout << "3. Logout" << endl;
        }
        else if (akun.user.role == "Admin")
        {
            cout << "1. Buat Band" << endl;
            cout << "2. Buat event" << endl;
            cout << "3. Cek event" << endl;
            cout << "4. Cek list user" << endl;
            cout << "5. Logout" << endl;
        }

        if (akun.user.role == "User")
        {
            cout << "Pilihan : ";
            cin >> pilihan;

            switch (pilihan)
            {
            case 1:
                EventMainMenu(event_lengkap, daftar_order, akun);
                break;
            case 2:
                PurchaseHistory(daftar_order, akun);
                break;
            case 3:
                cout << "Logout Berhasil" << endl;
                login_y = 0;
                break;
            default:
                cout << "Pilihan tidak valid" << endl;
                break;
            }
        }
        else if (akun.user.role == "Admin")
        {
            cout << "Pilihan : ";
            cin >> pilihan;

            switch (pilihan)
            {
            case 1:
                BandMakerPage(band);
                break;
            case 2:
                EventMaker(event_lengkap, band);
                break;
            case 3:
                ListEvent(event_lengkap);
                break;
            case 4:
                ListUser(daftar_akun);
                break;
            case 5:
                cout << "Logout Berhasil" << endl;
                login_y = 0;
                break;
            default:
                cout << "Pilihan tidak valid" << endl;
                break;
            }
        }
    }
}

int main()
{
    // Buat akun user
    vector<Account> Akun{
        {
            // User_id
            0,
            // User user
            {
                // Role
                "Admin",
                // Username
                "Admin",
                // Password
                "Admin123",
            },
        },
    };
    // jumlah user
    int user_sekarang = 1;
    // User digunakan
    int user_used = -1;
    // Indikator apakah sedang login
    int is_login = 0;

    // =====================================================

    while (is_login != -1)
    {
        AuthenticationSection(Akun, is_login, user_used, user_sekarang);

        while (is_login == 1)
        {
            MainMenuSection(is_login, Akun[user_used], Akun, event_lengkap, order, band);
        }
    }

    HeaderMaker("***   Sampai Jumpa di lain waktu   ***");
}