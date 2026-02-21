#ifndef HOTEL_H_INCLUDED
#define HOTEL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL
#define infoParent(P) (P)->info
#define nextParent(P) (P)->next
#define firstChild(P) (P)->child
#define prevChild(C) (C)->prev
#define nextChild(C) (C)->next

typedef struct Parent *adrParent;
typedef struct Child *adrChild;

struct Child {
    string idPemesan, namaPemesan, checkIn, checkOut;
    adrChild prev, next;
};

struct Parent {
    string idRuangan, jenisRuangan, status;
    int kapasitas, harga;
    adrParent next;
    adrChild child;
    adrChild firstChild;
};

adrParent createParent(string id, string jenis, int kapasitas, int harga, string status);
adrChild createChild(string idPemesan, string namaPemesan, string checkin, string checkout);
void insertParent(string id, string jenis, int kapasitas, int harga, string status);
void deleteParentChild(string id);
void showParents();
void insertChild(Parent* head, string idPemesan, string nama, string checkIn, string checkOut);
void showParentsWithChildren(Parent* head);

#endif // HOTEL_H_INCLUDED
