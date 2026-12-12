#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <cstddef>
using namespace std;

// Data info
struct Tugas {
    int idTugas;
    string judul;
    string deadline;
    int prioritas;          // 1 = tinggi, 3 = rendah
    bool statusSelesai;
};

struct Mahasiswa {
    string NIM;
    string nama;
    string programStudi;
    int semester;
};

struct Relasi {
    int idRelasi;
    string peran;
    string kontribusi;
    string tanggalPenugasan;
};

// Pointer
struct ElmTugas;
struct ElmMahasiswa;
struct ElmRelasi;

typedef ElmTugas*      adrTugas;
typedef ElmMahasiswa*  adrMahasiswa;
typedef ElmRelasi*     adrRelasi;

// ===== Elemen =====
struct ElmTugas {           // PARENT
    Tugas info;
    adrTugas next;
};

struct ElmMahasiswa {       // CHILD
    Mahasiswa info;
    adrMahasiswa next;
};

struct ElmRelasi {          // RELASI
    Relasi info;
    adrTugas parent;        // menunjuk ke parent
    adrMahasiswa child;     // menunjuk ke child
    adrRelasi next;
};

// List
struct ListTugas {
    adrTugas first;
};

struct ListMahasiswa {
    adrMahasiswa first;
};

struct ListRelasi {
    adrRelasi first;
};

#endif
