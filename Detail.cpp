#include "Detail.h"
#include "PublicFunction.h"

using namespace std;

extern vector<DetailEvent> event_lengkap;
extern Order order;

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