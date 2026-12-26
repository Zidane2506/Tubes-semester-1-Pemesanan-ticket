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
        if (event_lengkap.jumlah_tiket < event_lengkap.quota_tiket) {
            cout << "1. Pesan Tiket" << endl;
        } else {
            cout << "Maaf, tiket untuk event ini sudah habis." << endl;
        }
        cout << "2. Kembali ke pencarianmu" << endl;
        cin >> pilihan;

        if (pilihan == 1 && event_lengkap.jumlah_tiket < event_lengkap.quota_tiket) {
            Order order_baru;
            OrderPage(order_baru, event_lengkap, daftar_order, akun.user_id);
            return 1;
        } else if (pilihan == 2) {
            return 0;
        } else {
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
        
        if (pilih_event == -1) {
            return;
        }

        int status = DetailEventPageFinder(event_lengkap, pilih_event,daftar_order, akun);

        if (status == 1) {
            return;
        }

        DetailEventPageFinder(event_lengkap, pilih_event, daftar_order, akun);
    }
}