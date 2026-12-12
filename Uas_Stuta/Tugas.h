#ifndef TUGAS_H
#define TUGAS_H

#include "Types.h"

void createListTugas(ListTugas &L);
adrTugas newElmTugas(Tugas x);
void insertLastTugas(ListTugas &L, adrTugas p);          // (a) insert parent
adrTugas findTugas(ListTugas L, int idTugas);            // (g) find parent
void unlinkDanHapusTugas(ListTugas &L, adrTugas p);      // lepas p dari list lalu delete
void printTugas(adrTugas p);                             // cetak 1 parent
void printKodeTugas(adrTugas p);                         // cetak kode, contoh: T001
void showTugas(ListTugas L);                             // (j) show all parent

#endif
