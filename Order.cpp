#include<iostream>
#include "StrukturDataEvent.cpp"
using namespace std;

struct Ticket {
    int ticket_id;
    int order_number;
    DetailEvent event;
};

struct Order {
    vector<DetailEvent> event_lengkap;
};