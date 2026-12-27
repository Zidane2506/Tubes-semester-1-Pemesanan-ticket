#include<iostream>
#include<vector>
#include <variant>

using namespace std;

// Data tiket
struct Ticket
{
    string ticket_id;
    int event_id;
};

// Struktur data akun
struct User
{
    string role = "User";
    string username;
    string password;
};

// Struktur akun
struct Account
{
    int user_id;
    User user;
    vector<Ticket> tiket;
};

// Data untuk band
struct Band
{
    int id;
    string nama_band;
    string nama_vokalis;
};

// Data untuk event
struct DetailEvent
{
    string base_ticket_id;
    int jumlah_tiket = 0;
    int quota_tiket;
    int id;
    int tanggal, bulan, tahun;
    string nama_event;
    int jam;
    int menit;
    string tentang_acara;
    int harga_tiket;
    int jumlah_band;
    vector<Band> band;
};

// List data band
vector<Band> band = {
    {0, "Hindia", "Baskara Putra"},
    {1, ".Feast", "Baskara Putra"},
    {2, "Lomba Sihir", "Baskara Putra dan Natasha Udu"},
    {3, "Perunggu", "Maul Ibrahim"},
    {4, "Barasuara", "Iga Massardi"},
    {5, "Efek Rumah Kaca", "Cholil Mahmud"},
};

// List data event
vector<DetailEvent> event_lengkap = {
    {"EW3T20F", 0, 2000, 0, 20, 6, 2026,
     "We The Fest", 19, 30,
     "We The Fest adalah festival musik tahunan yang menghadirkan perpaduan musisi lokal dan internasional dalam satu panggung megah. Nikmati suasana malam yang penuh energi, area kuliner, dan berbagai instalasi seni.",
     100000, 3, {band[0], band[1], band[2]}},

    {"EJ2F6", 0, 2000, 1, 25, 7, 2026,
     "Joyland Festival", 19, 0,
     "Joyland Festival adalah festival musik yang menampilkan berbagai band lokal dan internasional dalam satu panggung yang penuh energi.",
     250000, 2, {band[5], band[4]}},

    {"EL2F6", 0, 2000, 2, 25, 7, 2026,
     "LaLaLa Festival", 17, 50,
     "LaLaLa Festival adalah event musik yang menghadirkan perpaduan suara dan ritme yang unik dan menyenangkan.",
     250000, 4, {band[1], band[4], band[2], band[0]}},

    {"EB2F6", 0, 2000, 3, 25, 7, 2026,
     "Bigu Festival", 13, 45,
     "Bigu Festival adalah festival musik yang menampilkan berbagai genre musik dari berbagai negara.",
     250000, 3, {band[5], band[4], band[2]}},

    {"EP3L12F6", 0, 2000, 4, 25, 7, 2026,
     "Playlist Live Festival", 12, 5,
     "Playlist Live Festival adalah event musik yang menghadirkan perpaduan antara musisi lokal dan internasional dalam satu panggung yang penuh energi.",
     250000, 5, {band[5], band[4], band[2], band[1], band[0]}}
};

int special_id = 10001;

struct Bank {
    int bank_id;
    string nama_bank;
    string nomor_rekening = "";
};

struct Ewallet {
    int ewallet_id;
    string nama_ewallet;
    string nomor_telepon = "";
};

struct VirtualAccount {
    int va_id;
    string nama_virtual_account;
    string nomor_telepon = "";
};

using PaymentMethod = variant<Bank, Ewallet, VirtualAccount>;

// Data pemesanan
struct Order
{
    int order_id;
    int user_id;
    int jumlah_tiket;
    int total_harga;
    string status_pembayaran;
    PaymentMethod metode_pembayaran;
    vector<Ticket> tiket;
    DetailEvent event_lengkap;
};

vector<Order> order;
vector<Order> daftar_order;

void HeaderMaker(const string& teks)
{
    string garis(teks.length(), '=');

    cout << garis << endl;
    cout << teks << endl;
    cout << garis << endl;
}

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

/*

Section untuk admin

*/

// Nampilin Semua User
void ListUser(const vector<Account> &akun)
{
    int pilihan, jumlah_user = 0;

    HeaderMaker("#  LIST USER  #");

    if (akun.size() != 1)
    {
        for (int i = 0; i < akun.size(); i++)
        {
            if (akun[i].user.role == "User")
            {
                jumlah_user++;
            }
        }

        cout << "Jumlah User : " << jumlah_user << endl;

        for (int j = 0; j < akun.size(); j++)
        {
            if (akun[j].user.role == "User")
            {
                cout << "User ID : " << akun[j].user_id << endl;
                cout << "Username : " << akun[j].user.username << endl;
            }
            cout << "----------------------------------------------------" << endl;
        }
    }
    else
    {
        HeaderMaker("#  Tidak ada akun Tersedia  #");
    }

    cout << "Kembali (1 = Y)" << endl;
    cout << "Pilihan ";
    cin >> pilihan;

    if (pilihan == 1)
    {
        return;
    }
}

// Nampilin Semua Event
void ListEvent(const vector<DetailEvent> &event_lengkap)
{
    int pilihan, jumlah_event;

    HeaderMaker("#  LIST EVENT  #");

    cout << "Total Event : " << event_lengkap.size() << endl;

    if (event_lengkap.size() != 0)
    {
        for (int i = 0; i < event_lengkap.size(); i++)
        {
            cout << "----------------------------------------------------" << endl;
            cout << "Event ID : " << event_lengkap[i].id << endl;
            cout << "Nama Event : " << event_lengkap[i].nama_event << endl;
            cout << "Tanggal : " << event_lengkap[i].tanggal << "/" << event_lengkap[i].bulan << "/" << event_lengkap[i].tahun << endl;
            cout << "Ticket Terbeli : " << event_lengkap[i].jumlah_tiket << " / " << event_lengkap[i].quota_tiket << endl;
        }
        cout << "----------------------------------------------------" << endl;
    }
    else
    {
        HeaderMaker("#  Tidak ada event tersedia untuk sekarang  #");
    }

    cout << "Kembali (1 = Y)" << endl;
    cout << "Pilihan ";
    cin >> pilihan;

    if (pilihan == 1)
    {
        return;
    }
}

void BandMaker(Band &band, int id)
{
    HeaderMaker("#  PEMBUATAN BAND  #");

    band.id = id;

    cout << "Nama Band : ";
    getline(cin >> ws, band.nama_band);

    cout << "Nama Vokalis : ";
    getline(cin >> ws, band.nama_vokalis);
}

void BandMakerPage(vector<Band> &band)
{
    Band band_baru;
    int kesamaan = 0;

    BandMaker(band_baru, band.size());

    for (int i = 0; i < band.size(); i++)
    {
        if (band_baru.nama_band == band[i].nama_band)
        {
            kesamaan++;
            cout << "Nama band sudah terpakai" << endl;
        }
    }

    if (kesamaan > 0)
    {
        return;
    }

    band.push_back(band_baru);

    cout << "Band berhasil dibuat" << endl;
    return;
}

// Dropdown Band
void BandSelector(const vector<Band> &band, vector<Band> &band_event, int jumlah_band)
{
    for (int i = 0; i < jumlah_band; i++)
    {
        HeaderMaker("#  PILIH BAND " + to_string(i + 1) + "  #");

        for (int j = 0; j < band.size(); j++)
        {
            cout << band[j].id << ". " << band[j].nama_band << endl;
        }

        int pilihan;

        cout << "Pilih band : ";
        cin >> pilihan;
        bool ditemukan = false;

        for (int j = 0; j < band.size(); j++)
        {
            if (band[j].id == pilihan)
            {
                band_event.push_back(band[j]);
                ditemukan = true;
                break;
            }
        }

        if (!ditemukan)
        {
            HeaderMaker("!!!  Band tidak ditemukan  !!!");
            i--;
        }
    }
}

// Buat Event
void EventMaker(vector<DetailEvent> &event_lengkap, const vector<Band> &daftar_band)
{
    DetailEvent event_baru;

    HeaderMaker("#  PEMBUATAN EVENT  #");

    while (true)
    {
        event_baru.id = event_lengkap.size();
        // Input Nama Event
        cout << "Nama Event : ";
        getline(cin >> ws, event_baru.nama_event);

        // Input Quota Ticket Event
        cout << "Quota Ticket : ";
        cin >> event_baru.quota_tiket;

        // Input Tanggal Event
        cout << "Tanggal Event : ";
        cin >> event_baru.tanggal;

        // Input Bulan Event
        cout << "Bulan Event : ";
        cin >> event_baru.bulan;

        // Input Tahun Event
        cout << "Tahun Event : ";
        cin >> event_baru.tahun;

        // Input Jam Event
        cout << "Jam Event : ";
        cin >> event_baru.jam;

        // Input Menit Event
        cout << "Menit Event : ";
        cin >> event_baru.menit;

        // Input Deskripsi Event
        cout << "Deskripsi Ticket : ";
        getline(cin >> ws, event_baru.tentang_acara);

        // Input Harga Event
        cout << "Harga Event : ";
        cin >> event_baru.harga_tiket;

        // Input Jumlah Band
        cout << "Jumlah Band : ";
        cin >> event_baru.jumlah_band;

        // Pemilihan Band untuk Event
        HeaderMaker("Jumlah band tersedia: " + daftar_band.size());
        cout << "Pilih Band : " << endl;
        BandSelector(daftar_band, event_baru.band, event_baru.jumlah_band);

        event_lengkap.push_back(event_baru);
        return;
    }
}

vector<PaymentMethod> daftar_pembayaran = {
    // Bagian Bank
    Bank{1, "BCA"},
    Bank{2, "BRI"},
    Bank{3, "BNI"},
    Bank{4, "Mandiri"},
    Bank{5, "BSI"},
    // Bagian Ewallet
    Ewallet{1, "GoPay"},
    Ewallet{2, "DANA"},
    Ewallet{3, "OVO"},
    Ewallet{4, "ShopeePay"},
    Ewallet{5, "LinkAja"},
    // Bagian Virtual Account
    VirtualAccount{1, "BCA"},
    VirtualAccount{2, "BRI"},
    VirtualAccount{3, "BNI"},
    VirtualAccount{4, "Mandiri"},
    VirtualAccount{5, "Permata"},
};

// Input jumlah tiket
int TicketQuantity()
{
    int total_ticket;

    while (true)
    {
        cout << "Jumlah ticket : ";
        cin >> total_ticket;

        if (total_ticket <= 0)
        {
            HeaderMaker("!!! Jumlah ticket tidak valid !!!");
        }
        else
        {
            return total_ticket;
        }
    }
}

// Pemilihan weekdays atau weekend
int WeekendSelection()
{
    int pilihan;

    while (true)
    {
        cout << "Waktu beli tiket :" << endl;
        cout << "1. WeekDays" << endl;
        cout << "2. WeekEnd" << endl;
        cout << "Pilihan : ";
        cin >> pilihan;

        if (pilihan == 1 || pilihan == 2)
        {
            return pilihan;
        }

        HeaderMaker("!!! Pilihan tidak valid. Silakan pilih 1 atau 2 !!!");
    }
}

// Konfirmasi Pembayaran
bool PaymentConfirmation(Order &order)
{
    int pilihan;

    while (true)
    {
        HeaderMaker("# Konfirmasi Pembayaran #");

        cout << "Total Harga : Rp." << order.total_harga << endl;

        if (get_if<Bank>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<Bank>(order.metode_pembayaran).nama_bank << endl;
        }
        else if (get_if<Ewallet>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<Ewallet>(order.metode_pembayaran).nama_ewallet << endl;
        }
        else if (get_if<VirtualAccount>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<VirtualAccount>(order.metode_pembayaran).nama_virtual_account << endl;
        }

        cout << endl;
        cout << "1. Konfirmasi pembayaran" << endl;
        cout << "2. Batalkan" << endl;
        cout << "Pilihan : ";

        cin >> pilihan;
        if (pilihan == 1)
        {
            order.status_pembayaran = "Lunas";

            cout << "Pembayaran berhasil dikonfirmasi" << endl;
            return true;
        }
        else if (pilihan == 2)
        {
            order.status_pembayaran = "Di batalkan";

            cout << "Pembayaran dibatalkan" << endl;
            return false;
        }
        else
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}

// Bank
bool BankMethod(Order &order)
{
    HeaderMaker("# Pilih Bank #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Bank>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<Bank>(daftar_pembayaran[i]).bank_id << ". " << get<Bank>(daftar_pembayaran[i]).nama_bank << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Bank>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<Bank>(daftar_pembayaran[i]).bank_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// Ewallet
bool EwalletMethod(Order &order)
{
    HeaderMaker("# Pilih Ewallet #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Ewallet>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<Ewallet>(daftar_pembayaran[i]).ewallet_id << ". " << get<Ewallet>(daftar_pembayaran[i]).nama_ewallet << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Ewallet>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<Ewallet>(daftar_pembayaran[i]).ewallet_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// Virtual Account
bool VirtualAccountMethod(Order &order)
{
    HeaderMaker("# Pilih Virtual Account #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<VirtualAccount>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<VirtualAccount>(daftar_pembayaran[i]).va_id << ". " << get<VirtualAccount>(daftar_pembayaran[i]).nama_virtual_account << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<VirtualAccount>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<VirtualAccount>(daftar_pembayaran[i]).va_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// PaymentMothodFunction
bool PaymentMethodFunction(Order &order)
{
    int pilihan;

    while (true)
    {
        HeaderMaker("# Pembayaran via #");
        cout << "1. Bank" << endl;
        cout << "2. Ewallet" << endl;
        cout << "3. Virtual Account" << endl;
        cout << "4. Batalkan" << endl;

        cin >> pilihan;

        if (pilihan == 1)
        {
            BankMethod(order);
            return true;
        }
        else if (pilihan == 2)
        {
            EwalletMethod(order);
            return true;
        }
        else if (pilihan == 3)
        {
            VirtualAccountMethod(order);
            return true;
        }
        else if (pilihan == 4)
        {
            cout << "Pemesanan dibatalkan" << endl;
            return false;
        }
        else
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}

// Halaman pembayaran
bool PaymentPage(Order &order)
{
    cout << "Total Harga: Rp" << order.total_harga << endl;

    if (PaymentMethodFunction(order))
    {
        return PaymentConfirmation(order);
    }

    return false;
}

// Halaman pemesanan tiket
void OrderPage(Order &order, DetailEvent &event_lengkap, vector<Order> &daftar_order, int user_id)
{
    HeaderMaker(" Pemesanan Tiket = " + event_lengkap.nama_event + " ");

    order.jumlah_tiket = TicketQuantity();

    int kapan_beli = WeekendSelection();

    if (kapan_beli == 1)
    {
        order.total_harga = order.jumlah_tiket * event_lengkap.harga_tiket;
    }
    else if (kapan_beli == 2)
    {
        order.total_harga = order.jumlah_tiket * event_lengkap.harga_tiket * 0.85;
    }

    while (true)
    {
        int pilihan;

        cout << "Lanjut kepembayaran? (1 = Y / 0 = N)";
        cin >> pilihan;

        if (pilihan == 1)
        {
            if (PaymentPage(order))
            {
                order.order_id = daftar_order.size() + 1;
                order.user_id = user_id;
                order.event_lengkap = event_lengkap;

                event_lengkap.jumlah_tiket += order.jumlah_tiket;

                for (int i = 0; i < order.jumlah_tiket; i++) {
                    Ticket tiket_baru;

                    tiket_baru.ticket_id = event_lengkap.base_ticket_id + to_string(special_id);
                    tiket_baru.event_id = event_lengkap.id;

                    order.tiket.push_back(tiket_baru);

                    special_id++;
                }

                daftar_order.push_back(order);

                cout << "Pemesanan berhasil!" << endl;
                return;
            }
        }
        else if (pilihan == 0)
        {
            cout << "Pemesanan dibatalkan." << endl;
            return;
        }
        else
        {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}

int HistoryCounter(const vector<Order> &daftar_order, const Account &akun)
{
    int jumlah_history = 0;

    for (int i = 0; i < daftar_order.size(); i++)
    {
        if (daftar_order[i].user_id == akun.user_id)
        {
            jumlah_history++;
        }
    }

    return jumlah_history;
}

void DetailTicketList(const vector<Order> &daftar_order, const Account &akun)
{
    int nomor = 1;
    for (int i = 0; i < daftar_order.size(); i++)
    {
        if (daftar_order[i].user_id == akun.user_id)
        {
            cout << "Pemesanan " << nomor << endl;
            cout << "---------------------------------------------------" << endl;
            cout << "Order ID : " << daftar_order[i].order_id << endl;
            cout << "Nama Event : " << daftar_order[i].event_lengkap.nama_event << endl;
            cout << "Status Pembayaran : " << daftar_order[i].status_pembayaran << endl;
            cout << "Total Harga : " << daftar_order[i].total_harga << endl;

            cout << endl;
            cout << "Daftar tiket : " << endl;

            for (int j = 0; j < daftar_order[i].tiket.size(); j++)
            {
                if (j % 2 != 0)
                {
                    cout << "* ";
                }
                cout << "Ticket ID : " << daftar_order[i].tiket[j].ticket_id << endl;
            }

            cout << "---------------------------------------------------" << endl;

            nomor++;
        }
    }
}

// History Pemesanan
void PurchaseHistory(const vector<Order> &order, const Account &akun)
{
    while (true)
    {
        int total_history = HistoryCounter(order, akun);

        HeaderMaker("# Riwayat Pembelian #");
        cout << "Total Pembelian : " << total_history;
        cout << endl;

        if (total_history == 0)
        {
            HeaderMaker("!!! Anda belum memesan ticket apapun !!!");
        }
        else
        {
            cout << "List pembelian : " << endl;
            DetailTicketList(order, akun);
        }

        int pilihan;
        cout << "Kembali? (1 = Y)";
        cin >> pilihan;

        if (pilihan == 1)
        {
            return;
        }
        else if (pilihan != 0)
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}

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

/*
Halaman bagian detail event, supaya user bisa melihat keseluruhan detail dari event tertentu.
Setelah melihat detail event, user bisa melanjutkan ke pemesanan tiket tersebut.
*/
int DetailEventPage(DetailEvent &event_lengkap, vector<Order> &daftar_order, const Account &akun)
{
    while (true)
    {
        HeaderMaker(" " + event_lengkap.nama_event + " ");
        cout << "Tanggal: " << event_lengkap.tanggal << "/" << event_lengkap.bulan << "/" << event_lengkap.tahun << endl;
        cout << "Waktu: " << event_lengkap.jam << ":" << event_lengkap.menit << endl;
        cout << endl;

        cout << event_lengkap.jumlah_tiket << " / " << event_lengkap.quota_tiket << endl;
        cout << endl;

        HeaderMaker(" Tentang Acara ");
        cout << event_lengkap.tentang_acara << endl;
        cout << endl;

        cout << "Jumlah Band: " << event_lengkap.jumlah_band << endl;
        cout << "Daftar Band:" << endl;
        for (int i = 0; i < event_lengkap.band.size(); i++)
        {
            cout << "- " << event_lengkap.band[i].nama_band << " (Vokalis: " << event_lengkap.band[i].nama_vokalis << ")" << endl;
        }

        cout << endl;
        cout << "Harga Tiket: Rp" << event_lengkap.harga_tiket << endl;
        cout << endl;
        cout << endl;

        int pilihan;
        if (event_lengkap.jumlah_tiket < event_lengkap.quota_tiket)
        {
            cout << "1. Pesan Tiket" << endl;
        }
        else
        {
            cout << "Maaf, tiket untuk event ini sudah habis." << endl;
        }
        cout << "2. Kembali ke pencarianmu" << endl;
        cout << "Pilihan : ";
        cin >> pilihan;

        if (pilihan == 1 && event_lengkap.jumlah_tiket < event_lengkap.quota_tiket)
        {
            Order order_baru;
            OrderPage(order_baru, event_lengkap, daftar_order, akun.user_id);
            return 1;
        }
        else if (pilihan == 2)
        {
            return 0;
        }
        else
        {
            cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
        }
    }
}

// Sebagai pencari event sesuai id yang dipilih oleh user.
int DetailEventPageFinder(vector<DetailEvent> &event_lengkap, int id, vector<Order> &daftar_order, const Account &akun)
{
    for (int i = 0; i < event_lengkap.size(); i++)
    {
        if (event_lengkap[i].id == id)
        {
            return DetailEventPage(event_lengkap[i], daftar_order, akun);
        }
    }

    return 0;
}

/*
Halaman bagian pencarian detail event berdasarkan ID,
supaya user bisa memilih event yang diinginakan.
*/
void EventMainMenu(vector<DetailEvent> &event_lengkap, vector<Order> &daftar_order, const Account &akun)
{
    while (true)
    {
        HeaderMaker(" Pencarian Event ");
        cout << "Jumlah Event: " << event_lengkap.size() << endl;
        cout << "Daftar Event:" << endl;
        for (int i = 0; i < event_lengkap.size(); i++)
        {
            cout << event_lengkap[i].id << ". " << event_lengkap[i].nama_event << endl;
        }
        cout << endl;

        cout << "-1 untuk kembali" << endl;

        int pilih_event;
        cout << "Pilih Event : ";
        cin >> pilih_event;

        if (pilih_event == -1)
        {
            return;
        }

        int status = DetailEventPageFinder(event_lengkap, pilih_event, daftar_order, akun);

        if (status == 1)
        {
            return;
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

/*
Bagian Utama Jalannya program
*/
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