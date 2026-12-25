#include "Order.h"
#include "PublicFunction.h"

int special_id = 10000;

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

// Halaman pembayaran
void PaymentPage(const Order& order)
{
    cout << "Total Harga: Rp" << order.total_harga << endl;
    cout << "Status Pembayaran: "
         << order.status_pembayaran << endl;
}

// Halaman pemesanan tiket
void OrderPage(Order& order, DetailEvent& event_lengkap)
{
    HeaderMaker(" Pemesanan Tiket = " + event_lengkap.nama_event + " ");

    order.jumlah_tiket = TicketQuantity();

    int kapan_beli = WeekendSelection();

    if (kapan_beli == 1)
    {
        order.total_harga =
            order.jumlah_tiket * event_lengkap.harga_tiket;

        PaymentPage(order);
    }
    else if (kapan_beli == 2)
    {
        order.total_harga =
            order.jumlah_tiket * event_lengkap.harga_tiket * 0.85;

        PaymentPage(order);
    }
}