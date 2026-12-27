#include "Order.h"
#include "PublicFunction.h"
#include <variant>

int special_id = 10001;

vector<PaymentMethod> daftar_pembayaran = {
    // Bagian Bank
    Bank{1, "BCA"},
    Bank{2, "BRI"},
    Bank{3, "BNI"},
    Bank{4, "Mandiri"},
    Bank{5, "BSI"},
    // Bagian Ewallet
    Ewallet{1, "GoPay"},
    Ewallet{2, "DANA"},
    Ewallet{3, "OVO"},
    Ewallet{4, "ShopeePay"},
    Ewallet{5, "LinkAja"},
    // Bagian Virtual Account
    VirtualAccount{1, "BCA"},
    VirtualAccount{2, "BRI"},
    VirtualAccount{3, "BNI"},
    VirtualAccount{4, "Mandiri"},
    VirtualAccount{5, "Permata"},
};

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

// Konfirmasi Pembayaran
bool PaymentConfirmation(Order &order)
{
    int pilihan;

    while (true)
    {
        HeaderMaker("# Konfirmasi Pembayaran #");

        cout << "Total Harga : Rp." << order.total_harga << endl;

        if (get_if<Bank>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<Bank>(order.metode_pembayaran).nama_bank << endl;
        }
        else if (get_if<Ewallet>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<Ewallet>(order.metode_pembayaran).nama_ewallet << endl;
        }
        else if (get_if<VirtualAccount>(&order.metode_pembayaran) != nullptr)
        {
            cout << "Pembayaran via " << get<VirtualAccount>(order.metode_pembayaran).nama_virtual_account << endl;
        }

        cout << endl;
        cout << "1. Konfirmasi pembayaran" << endl;
        cout << "2. Batalkan" << endl;
        cout << "Pilihan : ";

        cin >> pilihan;
        if (pilihan == 1)
        {
            order.status_pembayaran = "Lunas";

            cout << "Pembayaran berhasil dikonfirmasi" << endl;
            return true;
        }
        else if (pilihan == 2)
        {
            order.status_pembayaran = "Di batalkan";

            cout << "Pembayaran dibatalkan" << endl;
            return false;
        }
        else
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}

// Bank
bool BankMethod(Order &order)
{
    HeaderMaker("# Pilih Bank #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Bank>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<Bank>(daftar_pembayaran[i]).bank_id << ". " << get<Bank>(daftar_pembayaran[i]).nama_bank << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Bank>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<Bank>(daftar_pembayaran[i]).bank_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// Ewallet
bool EwalletMethod(Order &order)
{
    HeaderMaker("# Pilih Ewallet #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Ewallet>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<Ewallet>(daftar_pembayaran[i]).ewallet_id << ". " << get<Ewallet>(daftar_pembayaran[i]).nama_ewallet << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<Ewallet>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<Ewallet>(daftar_pembayaran[i]).ewallet_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// Virtual Account
bool VirtualAccountMethod(Order &order)
{
    HeaderMaker("# Pilih Virtual Account #");

    while (true)
    {
        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<VirtualAccount>(&daftar_pembayaran[i]) != nullptr)
            {
                cout << get<VirtualAccount>(daftar_pembayaran[i]).va_id << ". " << get<VirtualAccount>(daftar_pembayaran[i]).nama_virtual_account << endl;
            }
        }

        int pilihan;

        cout << "Pilih bank : " << endl;
        cin >> pilihan;

        for (int i = 0; i < daftar_pembayaran.size(); i++)
        {
            if (get_if<VirtualAccount>(&daftar_pembayaran[i]) != nullptr)
            {
                if (get<VirtualAccount>(daftar_pembayaran[i]).va_id == pilihan)
                {
                    order.metode_pembayaran = daftar_pembayaran[i];

                    cout << "Bank berhasil dipilih" << endl;
                    return true;
                }
            }
        }

        cout << "Pilihan tidak valid" << endl;
    }
}

// PaymentMothodFunction
bool PaymentMethodFunction(Order &order)
{
    int pilihan;

    while (true)
    {
        HeaderMaker("# Pembayaran via #");
        cout << "1. Bank" << endl;
        cout << "2. Ewallet" << endl;
        cout << "3. Virtual Account" << endl;
        cout << "4. Batalkan" << endl;

        cin >> pilihan;

        if (pilihan == 1)
        {
            BankMethod(order);
            return true;
        }
        else if (pilihan == 2)
        {
            EwalletMethod(order);
            return true;
        }
        else if (pilihan == 3)
        {
            VirtualAccountMethod(order);
            return true;
        }
        else if (pilihan == 4)
        {
            cout << "Pemesanan dibatalkan" << endl;
            return false;
        }
        else
        {
            cout << "Pilihan tidak valid" << endl;
        }
    }
}

// Halaman pembayaran
bool PaymentPage(Order &order)
{
    cout << "Total Harga: Rp" << order.total_harga << endl;

    if (PaymentMethodFunction(order))
    {
        return PaymentConfirmation(order);
    }

    return false;
}

// Halaman pemesanan tiket
void OrderPage(Order &order, DetailEvent &event_lengkap, vector<Order> &daftar_order, int user_id)
{
    HeaderMaker(" Pemesanan Tiket = " + event_lengkap.nama_event + " ");

    order.jumlah_tiket = TicketQuantity();

    int kapan_beli = WeekendSelection();

    if (kapan_beli == 1)
    {
        order.total_harga = order.jumlah_tiket * event_lengkap.harga_tiket;
    }
    else if (kapan_beli == 2)
    {
        order.total_harga = order.jumlah_tiket * event_lengkap.harga_tiket * 0.85;
    }

    while (true)
    {
        int pilihan;

        cout << "Lanjut kepembayaran? (1 = Y / 0 = N)";
        cin >> pilihan;

        if (pilihan == 1)
        {
            if (PaymentPage(order))
            {
                order.order_id = daftar_order.size() + 1;
                order.user_id = user_id;
                order.event_lengkap = event_lengkap;

                event_lengkap.jumlah_tiket += order.jumlah_tiket;

                for (int i = 0; i < order.jumlah_tiket; i++) {
                    Ticket tiket_baru;

                    tiket_baru.ticket_id = event_lengkap.base_ticket_id + to_string(special_id);
                    tiket_baru.event_id = event_lengkap.id;

                    order.tiket.push_back(tiket_baru);

                    special_id++;
                }

                daftar_order.push_back(order);

                cout << "Pemesanan berhasil!" << endl;
                return;
            }
        }
        else if (pilihan == 0)
        {
            cout << "Pemesanan dibatalkan." << endl;
            return;
        }
        else
        {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}