#ifndef RELASI_H
#define RELASI_H

#include "Types.h"

void createListRelasi(ListRelasi &L);
adrRelasi newElmRelasi(Relasi x, adrTugas parent, adrMahasiswa child);

// (c) insert relation, (f) delete relation, (i) find relasi parent-child
void insertLastRelasi(ListRelasi &L, adrRelasi r);
bool deleteRelasi(ListRelasi &L, adrTugas parent, adrMahasiswa child);
adrRelasi findRelasi(ListRelasi L, adrTugas parent, adrMahasiswa child);

// Dipakai saat delete parent (d) dan delete child (e)
void deleteRelasiByParent(ListRelasi &L, adrTugas parent);
void deleteRelasiByChild(ListRelasi &L, adrMahasiswa child);

// (l) (m) (n) (o) show
void showChildDariParent(ListRelasi L, adrTugas parent);
void showParentDariChild(ListRelasi L, adrMahasiswa child);
void showParentBesertaChild(ListTugas LT, ListRelasi LR);
void showChildBesertaParent(ListMahasiswa LM, ListRelasi LR);

// (p) (q) (r) (s) count
int countChildDariParent(ListRelasi L, adrTugas parent);
int countParentDariChild(ListRelasi L, adrMahasiswa child);
int countChildTanpaParent(ListMahasiswa LM, ListRelasi LR);
int countParentTanpaChild(ListTugas LT, ListRelasi LR);

// (t) edit relasi. Return: 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada
int editChildDariParent(ListRelasi &L, adrTugas parent, adrMahasiswa lama, adrMahasiswa baru);
int editParentDariChild(ListRelasi &L, adrMahasiswa child, adrTugas lama, adrTugas baru);

#endif
