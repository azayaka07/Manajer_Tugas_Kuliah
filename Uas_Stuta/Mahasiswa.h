#ifndef MAHASISWA_H
#define MAHASISWA_H

#include "Types.h"

void createListMahasiswa(ListMahasiswa &L);
adrMahasiswa newElmMahasiswa(Mahasiswa x);
void insertLastMahasiswa(ListMahasiswa &L, adrMahasiswa p);   // (b) insert child
adrMahasiswa findMahasiswa(ListMahasiswa L, string NIM); // (h) find child
void unlinkDanHapusMahasiswa(ListMahasiswa &L, adrMahasiswa p);
void printMahasiswa(adrMahasiswa p);                          // cetak 1 child
void showMahasiswa(ListMahasiswa L);                          // (k) show all child

#endif
