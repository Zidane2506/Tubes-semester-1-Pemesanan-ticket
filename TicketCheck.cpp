#include "TicketCheck.h"

int HistoryCounter(const vector<Order> &order, const Account &akun)
{
    int jumlah_history = 0;

    for (int i = 0; i < order.size(); i++)
    {
        if (order[i].user_id == akun.user_id)
        {
            jumlah_history++;
        }
    }

    return jumlah_history;
}

void DetailTicketList(const vector<Order> &order, const Account &akun)
{
    for (int i = 0; i < order.size(); i++)
    {
        if (order[i].user_id == akun.user_id)
        {
            cout << "Pemesanan " << i << endl;
            cout << "---------------------------------------------------" << endl;
            cout << "Order ID : " << order[i].order_id << endl;
            cout << "Nama Event : " << order[i].event_lengkap.nama_event << endl;
            cout << "Status Pembayaran : " << order[i].status_pembayaran << endl;
            cout << "Total Harga : " << order[i].total_harga << endl;
            cout << "---------------------------------------------------" << endl;
        }
    }
}

void PurchaseHistory(vector<Order> &order, const Account &akun)
{
    int total_history = HistoryCounter(order, akun);
    while (true)
    {
        HeaderMaker("# Riwayat Pembelian #");
        cout << "Total Pembelian : " << total_history;
        cout << endl;

        if (total_history == 0)
        {
            HeaderMaker("!!! Anda belum memesan ticket apapun !!!");
        }
        else
        {
            cout << "List pembelian : " << endl;
            DetailTicketList(order, akun);
        }

        int pilihan;
        cout << "Kembali? (1 = Y / 0 = N)";
        cin >> pilihan;

        if (pilihan == 1)
        {
            return;
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}