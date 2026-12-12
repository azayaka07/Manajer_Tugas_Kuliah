#include <iostream>
#include "Tugas.h"

void createListTugas(ListTugas &L) {
    L.first = NULL;
}

adrTugas newElmTugas(Tugas x) {
    adrTugas p = new ElmTugas;
    p->info = x;
    p->next = NULL;
    return p;
}

void insertLastTugas(ListTugas &L, adrTugas p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrTugas q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

adrTugas findTugas(ListTugas L, int idTugas) {
    adrTugas p = L.first;
    while (p != NULL && p->info.idTugas != idTugas) p = p->next;
    return p;
}

// hanya melepas dan menghapus elemen parent.
// relasi yang menunjuk ke parent ini harus dihapus lebih dulu (lihat deleteTugas di main/relasi).
void unlinkDanHapusTugas(ListTugas &L, adrTugas p) {
    if (L.first == p) {
        L.first = p->next;
    } else {
        adrTugas q = L.first;
        while (q->next != p) q = q->next;
        q->next = p->next;
    }
    delete p;
}

void printTugas(adrTugas p) {
    cout << "[T" << p->info.idTugas << "] " << p->info.judul
         << " | Deadline: " << p->info.deadline
         << " | Prioritas: " << p->info.prioritas
         << " | " << (p->info.statusSelesai ? "Selesai" : "Belum selesai");
}

void showTugas(ListTugas L) {
    if (L.first == NULL) {
        cout << "Belum ada tugas." << endl;
        return;
    }
    for (adrTugas p = L.first; p != NULL; p = p->next) {
        printTugas(p);
        cout << endl;
    }
}

void printKodeTugas(adrTugas p) {
    cout << "T";
    if (p->info.idTugas < 10) cout << "00";
    else if (p->info.idTugas < 100) cout << "0";
    cout << p->info.idTugas;
}
