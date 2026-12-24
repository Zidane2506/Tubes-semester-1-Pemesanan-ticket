#include <iostream>
#include <vector>

using namespace std;

struct Band
{
    int id;
    string nama_band;
    string nama_vokalis;
};

struct DetailEvent
{
    string base_ticket_id;
    int jumlah_tiket;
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

vector<Band> band = {
    {0, "Hindia", "Baskara Putra"},
    {1, ".Feast", "Baskara Putra"},
    {2, "Lomba Sihir", "Baskara Putra dan Natasha Udu"},
    {3, "Perunggu", "Maul Ibrahim"},
    {4, "Barasuara", "Iga Massardi"},
    {5, "Efek Rumah Kaca", "Cholil Mahmud"}
};

vector<DetailEvent> event_lengkap = {
    {"EW3T20F", 0, 2000, 0, 20, 6, 2026, "We The Fest", 19, 30, "We The Fest adalah festival musik tahunan yang menghadirkan perpaduan musisi lokal dan internasional dalam satu panggung megah. Nikmati suasana malam yang penuh energi, area kuliner, dan berbagai instalasi seni.", 100000, 3, {band[0], band[1], band[2]}},
    {"EJ2F6", 0, 2000, 1, 25, 7, 2026, "Joyland Festival", 19, 0, "Joyland Festival adalah festival musik yang menampilkan berbagai band lokal dan internasional dalam satu panggung yang penuh energi.", 250000, 2, {band[5], band[4]}},
    {"EL2F6", 0, 2000, 2, 25, 7, 2026, "LaLaLa Festival", 17, 50, "LaLaLa Festival adalah event musik yang menghadirkan perpaduan suara dan ritme yang unik dan menyenangkan.", 250000, 4, {band[1], band[4], band[2], band[0]}},
    {"EB2F6", 0, 2000, 3, 25, 7, 2026, "Bigu Festival", 13, 45, "Bigu Festival adalah festival musik yang menampilkan berbagai genre musik dari berbagai negara.", 250000, 3, {band[5], band[4], band[2]}},
    {"EP3L12F6", 0, 2000, 4, 25, 7, 2026, "Playlist Live Festival", 12, 5, "Playlist Live Festival adalah event musik yang menghadirkan perpaduan antara musisi lokal dan internasional dalam satu panggung yang penuh energi.", 250000, 5, {band[5], band[4], band[2], band[1], band[0]}}
};