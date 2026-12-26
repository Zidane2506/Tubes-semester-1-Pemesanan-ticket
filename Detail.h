#ifndef DETAIL_H
#define DETAIL_H

#include <iostream>
#include <vector>
#include "StrukturDataEvent.h"
#include "Order.h"

using namespace std;

// Deklarasi function
void DetailEventPage(DetailEvent &event_lengkap);

void DetailEventPageFinder(vector<DetailEvent>& event_lengkap, int id);

void EventMainMenu(vector<DetailEvent>& event_lengkap);

#endif