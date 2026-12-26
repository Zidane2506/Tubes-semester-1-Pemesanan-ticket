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
            // Login khusus admin, hidden
            SignIn(Akunn, user_rn, user_usedd, ist_login);
            break;
        default:
            cout << "Keluar Aplikasi..." << endl;
            ist_login = -1; // Untuk keluar dari loop
            break;
        }
    }
}

// Halaman Main Menu
void MainMenuSection(int& login_y,const Account &akun, vector<DetailEvent> &event_lengkap, vector<Order> &daftar_order) {
    int pilihan;

    while (login_y == 1) {
        HeaderMaker("# Hi, " + akun.user.username + ". Apa yang ini and lakukan sekarang? #");
        cout << "1. Cari event" << endl;
        cout << "2. Cek tiket" << endl;
        cout << "3. Logout" << endl;

        cout << "Pilihan : ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 1 :
            EventMainMenu(event_lengkap, daftar_order, akun);
            break;
        case 2 :
            PurchaseHistory(daftar_order, akun);
            break;
        case 3 :
            cout << "Logout Berhasil" << endl;
            login_y = 0;
            break;
        default:
            cout << "Pilihan tidak valid" << endl;
            break;
        }
    }
}

int main()
{
    // Buat akun user
    vector<Account> Akun{
        {
            0,
            "Admin",
            "AdminBadungan",
            "AkunAdminWoy",
        },
        {
            1,
            "User",
            "AkunDummy",
            "testing1",
        }

    };
    int user_sekarang = 2;
    int user_used = -1;
    int is_login = 0;

    // =====================================================

    while (is_login != -1) {
        AuthenticationSection(Akun, is_login, user_used, user_sekarang);

        while (is_login == 1) {
            MainMenuSection(is_login, Akun[user_used], event_lengkap, order);
        }
    }

    HeaderMaker("***   Sampai Jumpa di lain waktu   ***");
}