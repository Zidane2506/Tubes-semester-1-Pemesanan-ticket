#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <vector>
#include <string>
#include "StrukturDataEvent.h"

using namespace std;

extern int special_id;

// Data tiket
struct Ticket
{
    int ticket_id;
    int event_id;
};

// Data pemesanan
struct Order
{
    int order_id;
    int user_id;
    int jumlah_tiket;
    int total_harga;
    string status_pembayaran;
    vector<Ticket> tiket;
    vector<DetailEvent> event_lengkap;
};

// Function Prototype
int TicketQuantity();
int WeekendSelection();

void PaymentPage(const Order &order);

void OrderPage(Order &order, DetailEvent &event_lengkap);

#endif