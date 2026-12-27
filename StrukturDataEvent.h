#ifndef STRUKTUR_DATA_EVENT_H
#define STRUKTUR_DATA_EVENT_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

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

// Deklarasi data global
extern vector<Band> band;
extern vector<DetailEvent> event_lengkap;

#endif