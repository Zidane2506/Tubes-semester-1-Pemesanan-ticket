#include <iostream>
#include "Order.cpp"
#include "PublicFunction.cpp"

using namespace std;

// Pembuatan data akun (user maupun admin)
struct User
{
	string role = "normalUser";
	string username;
	string password;
};

struct Account
{
	int user_id;
	User user;
	vector<Ticket> tiket;
};

// Penggunaan '&' disini untuk memastikan kalau data tidak boleh kosong, jadi lebih aman untuk menggunakan '&' daripada '*'
// Function untuk sign up
void SignUp(Account AkunBuatan[], int &nambah_user, int &user_fn, int &login_y)
{
	// Input untuk Username
	cout << "Masukkan Username anda : ";
	cin >> AkunBuatan[nambah_user].user.username;

	// Input untuk password
	cout << "Masukkan Password anda : ";
	cin >> AkunBuatan[nambah_user].user.password;

	user_fn = nambah_user;
	AkunBuatan[nambah_user].user_id = user_fn; // Untuk menambahkan user_id secara otomatis

	nambah_user++; // Untuk nambah jumlah user_sekarang
	login_y++;	   // Untuk menandai user yang sedang login

	cout << "Register Berhasil" << endl;
}

// Function untuk sign in
void SignIn(Account AkunLu[], int &jumlah_user, int &user_fn, int &login_y)
{
	string nama_user;
	string password_user;

	user_fn = -1;

	while (user_fn == -1)
	{
		// Input untuk username
		cout << "Masukkan Username anda : ";
		cin >> nama_user;

		// Input untuk password
		cout << "Masukkan Password anda : ";
		cin >> password_user;

		for (int y = 0; y < jumlah_user; y++) {
			if (nama_user == AkunLu[y].user.username && password_user == AkunLu[y].user.password) {
				user_fn = y;
				break;
			}
		}

		if (user_fn != -1) {
			cout << "Login Berhasil" << endl;
		} else {
			cout << "Username atau Password mungkin salah" << endl;
		}
	}

	login_y++; // Untuk menandai user yang sedang login
}

int main()
{
	// List akun admin
	const int max_admin = 3;
	Account AkunAdmin[max_admin];
	AkunAdmin[0].user.role = "Admin";
	AkunAdmin[0].user.username = "AdminBadungan";
	AkunAdmin[0].user.password = "AkunAdminWoy";
	AkunAdmin[0].user_id = 0;
	int admin_sekarang = 1;
	int role_admin_used = -1;

	// Buat akun user
	// User
	const int max_user = 10; // Patokan doang, klo banyak berat jir
	Account Akun[max_user];

	Akun[0].user.username = "AkunDummy";
	Akun[0].user.password = "testing1";
	Akun[0].user_id = 1;
	int user_sekarang = 1;
	int role_user_used = -1;
	int is_login = 0;

	// =====================================================

	// Register
	while (is_login == 0) {
		// Milih login register
		int sign_in__or__sign_up;
		cout << "Selamat Datang, Harap daftar atau login terlebih dahulu" << endl;
		cout << "1. Sign Up" << endl;
		cout << "2. Sign In" << endl;
		cin >> sign_in__or__sign_up;

		switch (sign_in__or__sign_up)
		{
		case 1:
			// Milih untuk Register
			SignUp(Akun, user_sekarang, role_user_used, is_login);
			break;
		case 2:
			//	Milih untuk login
			SignIn(Akun, user_sekarang, role_user_used, is_login);
			break;
		case 3:
			// Login khusus admin, hidden
			SignIn(AkunAdmin, admin_sekarang, role_admin_used, is_login);
			break;
		default:
			cout << "Keluar Aplikasi..." << endl;
			is_login = -1; // Untuk keluar dari loop
			break;
		}
	}

	// Ucapan Selamat Datang setelah login
	if (role_admin_used != -1) {
		HeaderMaker(" Selamat Datang, " + AkunAdmin[role_admin_used].user.username + " di PTC 'Pemesanan Tiket Cepat' ");
	}
	else if (role_user_used != -1) {
		HeaderMaker(" Selamat Datang, " + Akun[role_user_used].user.username + " di PTC 'Pemesanan Tiket Cepat' ");
	}
	// Kode pilihan setelahnya

	return 0;
}