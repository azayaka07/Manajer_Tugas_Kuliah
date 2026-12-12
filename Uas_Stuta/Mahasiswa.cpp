#include <iostream>
#include "Mahasiswa.h"

void createListMahasiswa(ListMahasiswa &L) {
    L.first = NULL;
}

adrMahasiswa newElmMahasiswa(Mahasiswa x) {
    adrMahasiswa p = new ElmMahasiswa;
    p->info = x;
    p->next = NULL;
    return p;
}

void insertLastMahasiswa(ListMahasiswa &L, adrMahasiswa p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrMahasiswa q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

adrMahasiswa findMahasiswa(ListMahasiswa L, string NIM) {
    adrMahasiswa p = L.first;
    while (p != NULL && p->info.NIM != NIM) p = p->next;
    return p;
}

// Relasi yang menunjuk ke child harus dihapus lebih dulu
void unlinkDanHapusMahasiswa(ListMahasiswa &L, adrMahasiswa p) {
    if (L.first == p) {
        L.first = p->next;
    } else {
        adrMahasiswa q = L.first;
        while (q->next != p) q = q->next;
        q->next = p->next;
    }
    delete p;
}

void printMahasiswa(adrMahasiswa p) {
    cout << p->info.NIM << " | " << p->info.nama
         << " | " << p->info.programStudi
         << " | Semester " << p->info.semester;
}

void showMahasiswa(ListMahasiswa L) {
    if (L.first == NULL) {
        cout << "Belum ada mahasiswa." << endl;
        return;
    }
    for (adrMahasiswa p = L.first; p != NULL; p = p->next) {
        printMahasiswa(p);
        cout << endl;
    }
}
