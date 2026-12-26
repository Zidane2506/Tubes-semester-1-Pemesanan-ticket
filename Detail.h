#ifndef DETAIL_H
#define DETAIL_H

#include <iostream>
#include <vector>
#include "StrukturDataEvent.h"
#include "Order.h"
#include "Authentication.h"

using namespace std;

// Deklarasi function
void DetailEventPage(DetailEvent &event_lengkap, vector<Order> &daftar_order, const Account &akun);

void DetailEventPageFinder(vector<DetailEvent>& event_lengkap, int id, vector<Order> &daftar_order, const Account &akun);

void EventMainMenu(vector<DetailEvent>& event_lengkap, vector<Order> &daftar_order, const Account &akun);

#endif