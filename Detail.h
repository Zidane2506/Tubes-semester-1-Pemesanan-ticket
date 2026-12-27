#ifndef DETAIL_H
#define DETAIL_H

#include <iostream>
#include <vector>
#include "StrukturDataEvent.h"
#include "Order.h"
#include "Authentication.h"

using namespace std;

// Deklarasi function
/*
    Akses User
*/
int DetailEventPage(DetailEvent &event_lengkap, vector<Order> &daftar_order, const Account &akun);
int DetailEventPageFinder(vector<DetailEvent>& event_lengkap, int id, vector<Order> &daftar_order, const Account &akun);
void EventMainMenu(vector<DetailEvent>& event_lengkap, vector<Order> &daftar_order, const Account &akun);

/*
    Akses Admin
*/
void ListUser (const vector<Account> &akun);
void ListEvent(const vector<DetailEvent> &event_lengkap);
void BandMaker(Band &band, int id);
void BandMakerPage(vector<Band> &band);
void BandSelector(const vector<Band> &band, vector<Band> &band_event, int jumlah_band);
void EventMaker(vector<DetailEvent> &event_lengkap, const vector<Band> &daftar_band);

#endif