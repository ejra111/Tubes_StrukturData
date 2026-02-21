#include "tubes.h"
#include <iostream>

using namespace std;

adrParent headParent = Nil;

adrParent createParent(string id, string jenis, int kapasitas, int harga, string status) {
    adrParent newParent = new Parent;
    newParent->idRuangan = id;
    newParent->jenisRuangan = jenis;
    newParent->kapasitas = kapasitas;
    newParent->harga = harga;
    newParent->status = status;
    newParent->next = Nil;
    newParent->child = Nil;
    return newParent;
}

void insertParent(string id, string jenis, int kapasitas, int harga, string status) {
    adrParent newParent = createParent(id, jenis, kapasitas, harga, status);
    if (headParent == Nil) {
        headParent = newParent;
    } else {
        adrParent temp = headParent;
        while (nextParent(temp) != Nil) {
            temp = nextParent(temp);
        }
        nextParent(temp) = newParent;
    }
    cout << "Kamar berhasil ditambahkan.\n";
}

void deleteParentChild(string id) {
    adrParent temp = headParent, prev = Nil;
    while (temp != Nil && temp->idRuangan != id) {
        prev = temp;
        temp = nextParent(temp);
    }
    if (temp == Nil) {
        cout << "Kamar tidak ditemukan.\n";
        return;
    }

    adrChild tempChild = firstChild(temp);
    while (tempChild != Nil) {
        adrChild toDelete = tempChild;
        tempChild = nextChild(tempChild);
        delete toDelete;
    }
    // Hapus parent
    if (prev == Nil) {
        headParent = nextParent(temp);
    } else {
        nextParent(prev) = nextParent(temp);
    }
    delete temp;
    cout << "Kamar dan semua pemesan terkait berhasil dihapus.\n";
}

void showParents() {
    if (headParent == Nil) {
        cout << "Tidak ada data kamar.\n";
        return;
    }
    adrParent temp = headParent;
    while (temp != Nil) {
        cout << "ID Ruangan: " << temp->idRuangan << "\n"
             << "Jenis: " << temp->jenisRuangan << "\n"
             << "Kapasitas: " << temp->kapasitas << "\n"
             << "Harga: " << temp->harga << "\n"
             << "Status: " << temp->status << "\n\n";
        temp = nextParent(temp);
    }
}

adrChild createChild(string idPemesan, string namaPemesan, string checkin, string checkout) {
    adrChild newChild = new Child;
    newChild->idPemesan = idPemesan;
    newChild->namaPemesan = namaPemesan;
    newChild->checkIn = checkin;
    newChild->checkOut = checkout;
    newChild->next = Nil;
    return newChild;
}

void insertChild(Parent* head, string idParent, string idPemesan, string nama, string checkIn, string checkOut) {
    // Cari parent dengan idParent
    Parent* temp = head;
    while (temp != Nil && temp->idRuangan != idParent) {
        temp = temp->next;
    }

    if (temp == Nil) {
        cout << "Parent dengan ID " << idParent << " tidak ditemukan." << endl;
        return;
    }

    // Tambahkan child baru ke parent yang ditemukan
    Child* newChild = createChild(idPemesan, nama, checkIn, checkOut);
    if (temp->firstChild == Nil) {
        temp->firstChild = newChild;
    } else {
        Child* childTemp = temp->firstChild;
        while (childTemp->next != Nil) {
            childTemp = childTemp->next;
        }
        childTemp->next = newChild;
    }
}

void showParentsWithChildren(Parent* head) {
    Parent* temp = head;
    bool found = false; // Flag untuk mengecek apakah ada parent dengan child

    while (temp != Nil) {
        if (temp->firstChild != Nil) {
            found = true;
            cout << "Parent ID: " << temp->idRuangan << endl;

            // Tampilkan semua child dari parent ini
            Child* childTemp = temp->firstChild;
            while (childTemp != Nil) {
                cout << "  Child ID Pemesan: " << childTemp->idPemesan
                     << ", Nama: " << childTemp->namaPemesan
                     << ", CheckIn: " << childTemp->checkIn
                     << ", CheckOut: " << childTemp->checkOut << endl;
                childTemp = childTemp->next;
            }
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "Tidak ada parent dengan child." << endl;
    }
}

