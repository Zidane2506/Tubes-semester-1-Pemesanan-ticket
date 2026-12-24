#include <iostream>
#include "StrukturDataEvent.cpp"
#include "PublicFunction.cpp"

using namespace std;

extern vector<DetailEvent> event_lengkap;

void DetailEventPage(DetailEvent event_lengkap)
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
    for (const auto &band : event_lengkap.band)
    {
        cout << "- " << band.nama_band << " (Vokalis: " << band.nama_vokalis << ")" << endl;
    }

    cout << endl;
    cout << "Harga Tiket: Rp" << event_lengkap.harga_tiket << endl;
}

void DetailEventPageFinder(vector<DetailEvent> &event_lengkap, int id)
{
    for (int i = 0; i < event_lengkap.size(); i++)
    {
        if (event_lengkap[i].id == id)
        {
            DetailEventPage(event_lengkap[i]);
            break;
        }
    }
}

int main()
{
    HeaderMaker(" Detail Event Page ");

    int pilih_event;
    cout << "Pilih Event : " << endl;

    for (int i = 0; i < event_lengkap.size(); i++)
    {
        cout << event_lengkap[i].id << ". " << event_lengkap[i].nama_event << endl;
    }

    cout << "Pilihan : ";
    cin >> pilih_event;

    cout << endl;

    DetailEventPageFinder(event_lengkap, pilih_event);
}