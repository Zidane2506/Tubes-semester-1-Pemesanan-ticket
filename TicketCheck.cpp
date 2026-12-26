#include "TicketCheck.h"

int HistoryCounter(const vector<Order> &daftar_order, const Account &akun)
{
    int jumlah_history = 0;

    for (int i = 0; i < daftar_order.size(); i++)
    {
        if (daftar_order[i].user_id == akun.user_id)
        {
            jumlah_history++;
        }
    }

    return jumlah_history;
}

void DetailTicketList(const vector<Order> &daftar_order, const Account &akun)
{
    int nomor = 1;
    for (int i = 0; i < daftar_order.size(); i++)
    {
        if (daftar_order[i].user_id == akun.user_id)
        {
            cout << "Pemesanan " << nomor << endl;
            cout << "---------------------------------------------------" << endl;
            cout << "Order ID : " << daftar_order[i].order_id << endl;
            cout << "Nama Event : " << daftar_order[i].event_lengkap.nama_event << endl;
            cout << "Status Pembayaran : " << daftar_order[i].status_pembayaran << endl;
            cout << "Total Harga : " << daftar_order[i].total_harga << endl;

            cout << endl;
            cout << "Daftar tiket : " << endl;
            for (int j = 0; j < daftar_order[i].tiket.size(); j++)
            {
                if (j % 2 != 0)
                {
                    cout << "* ";
                }
                cout << "Ticket ID : " << daftar_order[i].tiket[j].ticket_id << endl;
            }

            cout << "---------------------------------------------------" << endl;

            nomor++;
        }
    }
}

void PurchaseHistory(const vector<Order> &order, const Account &akun)
{
    while (true)
    {
        int total_history = HistoryCounter(order, akun);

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
        }
        else if (pilihan == 0)
        {
            return;
        }
        else if (pilihan != 0)
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}