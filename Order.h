#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <vector>
#include <string>
#include <variant>
#include "StrukturDataEvent.h"

using namespace std;

extern int special_id;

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

// Data tiket
struct Ticket
{
    string ticket_id;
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
    PaymentMethod metode_pembayaran;
    vector<Ticket> tiket;
    DetailEvent event_lengkap;
};

// Function Prototype
int TicketQuantity();
int WeekendSelection();


bool BankMethod (Order &order);
bool EwalletMethod (Order &order);
bool VirtualAccountMethod (Order &order);

bool PaymentConfirmation(Order &order);
bool PaymentMethodFunction (Order &order);
bool PaymentPage(Order &order);

void OrderPage(Order &order, DetailEvent &event_lengkap, vector<Order> &daftar_order, int user_id);

#endif