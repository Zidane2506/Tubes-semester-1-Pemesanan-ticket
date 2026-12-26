#ifndef TICKET_CHECK_H
#define TICKET_CHECK_H
#include<iostream>
#include "Order.h"
#include "Authentication.h"
#include "PublicFunction.h"
using namespace std;

int HistoryCounter(const vector<Order> &order, const Account &akun);

void DetailTicketList(const vector<Order> &order, const Account &akun);

void PurchaseHistory(vector<Order> &order, const Account &akun);

#endif