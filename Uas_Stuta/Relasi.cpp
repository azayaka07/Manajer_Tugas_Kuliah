#include <iostream>
#include "Relasi.h"
#include "Tugas.h"
#include "Mahasiswa.h"

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi newElmRelasi(Relasi x, adrTugas parent, adrMahasiswa child) {
    adrRelasi r = new ElmRelasi;
    r->info = x;
    r->parent = parent;
    r->child = child;
    r->next = NULL;
    return r;
}

void insertLastRelasi(ListRelasi &L, adrRelasi r) {
    if (L.first == NULL) {
        L.first = r;
    } else {
        adrRelasi q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

adrRelasi findRelasi(ListRelasi L, adrTugas parent, adrMahasiswa child) {
    adrRelasi p = L.first;
    while (p != NULL && !(p->parent == parent && p->child == child)) p = p->next;
    return p;
}

bool deleteRelasi(ListRelasi &L, adrTugas parent, adrMahasiswa child) {
    adrRelasi prev = NULL, p = L.first;
    while (p != NULL && !(p->parent == parent && p->child == child)) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;
    if (prev == NULL) L.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

void deleteRelasiByParent(ListRelasi &L, adrTugas parent) {
    adrRelasi prev = NULL, p = L.first;
    while (p != NULL) {
        adrRelasi next = p->next;
        if (p->parent == parent) {
            if (prev == NULL) L.first = next;
            else prev->next = next;
            delete p;
        } else {
            prev = p;
        }
        p = next;
    }
}

void deleteRelasiByChild(ListRelasi &L, adrMahasiswa child) {
    adrRelasi prev = NULL, p = L.first;
    while (p != NULL) {
        adrRelasi next = p->next;
        if (p->child == child) {
            if (prev == NULL) L.first = next;
            else prev->next = next;
            delete p;
        } else {
            prev = p;
        }
        p = next;
    }
}

// (l)
void showChildDariParent(ListRelasi L, adrTugas parent) {
    bool ada = false;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->parent == parent) {
            ada = true;
            cout << "  - ";
            printMahasiswa(r->child);
            cout << endl;
        }
    }
    if (!ada) cout << "  (belum punya mahasiswa)" << endl;
}

// (m)
void showParentDariChild(ListRelasi L, adrMahasiswa child) {
    bool ada = false;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->child == child) {
            ada = true;
            cout << "  - ";
            printTugas(r->parent);
            cout << endl;
        }
    }
    if (!ada) cout << "  (belum punya tugas)" << endl;
}

void printGaris() {
    cout << "==================================" << endl;
}

// (n) parent beserta child + info relasi
void showParentBesertaChild(ListTugas LT, ListRelasi LR) {
    if (LT.first == NULL) {
        cout << "Belum ada tugas." << endl;
        return;
    }
    for (adrTugas t = LT.first; t != NULL; t = t->next) {
        printGaris();
        cout << "TUGAS: ";
        printKodeTugas(t);
        cout << endl;
        cout << "Judul: " << t->info.judul << endl;
        printGaris();
        cout << endl << "Mahasiswa:" << endl;
        bool ada = false;
        for (adrRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->parent == t) {
                ada = true;
                cout << "- NIM: " << r->child->info.NIM << endl;
                cout << "  Nama: " << r->child->info.nama << endl;
                cout << "  Peran: " << r->info.peran << endl;
                cout << "  Kontribusi: " << r->info.kontribusi << endl << endl;
            }
        }
        if (!ada) cout << "(belum ada mahasiswa)" << endl << endl;
        cout << endl;
    }
}

// (o) child beserta parent + info relasi
void showChildBesertaParent(ListMahasiswa LM, ListRelasi LR) {
    if (LM.first == NULL) {
        cout << "Belum ada mahasiswa." << endl;
        return;
    }
    for (adrMahasiswa m = LM.first; m != NULL; m = m->next) {
        printGaris();
        cout << "MAHASISWA: " << m->info.NIM << endl;
        cout << "Nama: " << m->info.nama << endl;
        printGaris();
        cout << endl << "Tugas:" << endl;
        bool ada = false;
        for (adrRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->child == m) {
                ada = true;
                cout << "- ID: ";
                printKodeTugas(r->parent);
                cout << endl;
                cout << "  Judul: " << r->parent->info.judul << endl;
                cout << "  Peran: " << r->info.peran << endl;
                cout << "  Kontribusi: " << r->info.kontribusi << endl << endl;
            }
        }
        if (!ada) cout << "(belum punya tugas)" << endl << endl;
        cout << endl;
    }
}

// (p)
int countChildDariParent(ListRelasi L, adrTugas parent) {
    int n = 0;
    for (adrRelasi r = L.first; r != NULL; r = r->next)
        if (r->parent == parent) n++;
    return n;
}

// (q)
int countParentDariChild(ListRelasi L, adrMahasiswa child) {
    int n = 0;
    for (adrRelasi r = L.first; r != NULL; r = r->next)
        if (r->child == child) n++;
    return n;
}

// (r)
int countChildTanpaParent(ListMahasiswa LM, ListRelasi LR) {
    int n = 0;
    for (adrMahasiswa m = LM.first; m != NULL; m = m->next)
        if (countParentDariChild(LR, m) == 0) n++;
    return n;
}

// (s)
int countParentTanpaChild(ListTugas LT, ListRelasi LR) {
    int n = 0;
    for (adrTugas t = LT.first; t != NULL; t = t->next)
        if (countChildDariParent(LR, t) == 0) n++;
    return n;
}

// (t) ganti child pada relasi parent tertentu
int editChildDariParent(ListRelasi &L, adrTugas parent, adrMahasiswa lama, adrMahasiswa baru) {
    adrRelasi r = findRelasi(L, parent, lama);
    if (r == NULL) return 1;
    if (findRelasi(L, parent, baru) != NULL) return 2;
    r->child = baru;
    return 0;
}

// (t) ganti parent pada relasi child tertentu
int editParentDariChild(ListRelasi &L, adrMahasiswa child, adrTugas lama, adrTugas baru) {
    adrRelasi r = findRelasi(L, lama, child);
    if (r == NULL) return 1;
    if (findRelasi(L, baru, child) != NULL) return 2;
    r->parent = baru;
    return 0;
}
