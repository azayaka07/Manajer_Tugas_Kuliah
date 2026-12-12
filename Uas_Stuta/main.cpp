#include <iostream>
#include <string>
#include <cstdlib>
#include "Types.h"
#include "Tugas.h"
#include "Mahasiswa.h"
#include "Relasi.h"

int idRelasiBerikut = 1;

// Helper input
string bacaString(string prompt) {
    string s;
    do {
        cout << prompt;
        getline(cin, s);
        if (cin.eof()) exit(0);        // input habis, keluar dengan aman
        if (s.empty()) cout << "Input tidak boleh kosong." << endl;
    } while (s.empty());
    return s;
}

int bacaInt(string prompt, int minVal, int maxVal) {
    int n;
    cout << prompt;
    cin >> n;
    while (cin.fail() || n < minVal || n > maxVal) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Masukkan angka " << minVal << " - " << maxVal << " : ";
        cin >> n;
    }
    cin.ignore(1000, '\n');   // buang sisa enter agar getline aman
    return n;
}

// minta user memilih parent / child; return NULL jika gak ketemu
adrTugas pilihTugas(ListTugas LT) {
    adrTugas t = findTugas(LT, bacaInt("ID Tugas : ", 1, 99999));
    if (t == NULL) cout << "Tugas tidak ditemukan." << endl;
    return t;
}

adrMahasiswa pilihMahasiswa(ListMahasiswa LM, string prompt) {
    adrMahasiswa m = findMahasiswa(LM, bacaString(prompt));
    if (m == NULL) cout << "Mahasiswa tidak ditemukan." << endl;
    return m;
}

// (a) (b) (c) insert
void insertTugas(ListTugas &LT) {
    Tugas t;
    t.idTugas = bacaInt("ID Tugas      : ", 1, 99999);
    if (findTugas(LT, t.idTugas) != NULL) {
        cout << "ID tugas sudah dipakai." << endl;
        return;
    }
    t.judul = bacaString("Judul         : ");
    t.deadline = bacaString("Deadline (YYYY-MM-DD): ");
    t.prioritas = bacaInt("Prioritas (1-3): ", 1, 3);
    t.statusSelesai = false;
    insertLastTugas(LT, newElmTugas(t));
    cout << "Tugas ditambahkan." << endl;
}

void insertMahasiswa(ListMahasiswa &LM) {
    Mahasiswa m;
    m.NIM = bacaString("NIM           : ");
    if (findMahasiswa(LM, m.NIM) != NULL) {
        cout << "NIM sudah terdaftar." << endl;
        return;
    }
    m.nama = bacaString("Nama          : ");
    m.programStudi = bacaString("Program Studi : ");
    m.semester = bacaInt("Semester (1-14): ", 1, 14);
    insertLastMahasiswa(LM, newElmMahasiswa(m));
    cout << "Mahasiswa ditambahkan." << endl;
}

void insertRelasi(ListTugas LT, ListMahasiswa LM, ListRelasi &LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    adrMahasiswa m = pilihMahasiswa(LM, "NIM      : ");
    if (m == NULL) return;
    if (findRelasi(LR, t, m) != NULL) {
        cout << "Relasi sudah ada." << endl;
        return;
    }
    Relasi r;
    r.idRelasi = idRelasiBerikut++;
    r.peran = bacaString("Peran               : ");
    r.kontribusi = bacaString("Kontribusi          : ");
    r.tanggalPenugasan = bacaString("Tanggal (YYYY-MM-DD): ");
    insertLastRelasi(LR, newElmRelasi(r, t, m));
    cout << "Relasi dibuat." << endl;
}

// (d) (e) (f) delete
void deleteTugas(ListTugas &LT, ListRelasi &LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    deleteRelasiByParent(LR, t);      // relasi dihapus dulu
    unlinkDanHapusTugas(LT, t);
    cout << "Tugas dan relasinya dihapus." << endl;
}

void deleteMahasiswa(ListMahasiswa &LM, ListRelasi &LR) {
    adrMahasiswa m = pilihMahasiswa(LM, "NIM : ");
    if (m == NULL) return;
    deleteRelasiByChild(LR, m);       // relasi dihapus dulu
    unlinkDanHapusMahasiswa(LM, m);
    cout << "Mahasiswa dan relasinya dihapus." << endl;
}

void hapusRelasi(ListTugas LT, ListMahasiswa LM, ListRelasi &LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    adrMahasiswa m = pilihMahasiswa(LM, "NIM      : ");
    if (m == NULL) return;
    if (deleteRelasi(LR, t, m)) cout << "Relasi dihapus." << endl;
    else cout << "Relasi tidak ditemukan." << endl;
}

// (g) (h) (i) find
void cariTugas(ListTugas LT) {
    adrTugas t = pilihTugas(LT);
    if (t != NULL) {
        cout << "Ditemukan: ";
        printTugas(t);
        cout << endl;
    }
}

void cariMahasiswa(ListMahasiswa LM) {
    adrMahasiswa m = pilihMahasiswa(LM, "NIM : ");
    if (m != NULL) {
        cout << "Ditemukan: ";
        printMahasiswa(m);
        cout << endl;
    }
}

void cekRelasi(ListTugas LT, ListMahasiswa LM, ListRelasi LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    adrMahasiswa m = pilihMahasiswa(LM, "NIM      : ");
    if (m == NULL) return;
    adrRelasi r = findRelasi(LR, t, m);
    if (r != NULL)
        cout << "Ada relasi: [R" << r->info.idRelasi << "] peran " << r->info.peran << endl;
    else
        cout << "Tidak ada relasi antara tugas dan mahasiswa tersebut." << endl;
}

// (l) (m) show tertentu
void tampilChildDariParent(ListTugas LT, ListRelasi LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    cout << "Mahasiswa pada tugas \"" << t->info.judul << "\":" << endl;
    showChildDariParent(LR, t);
}

void tampilParentDariChild(ListMahasiswa LM, ListRelasi LR) {
    adrMahasiswa m = pilihMahasiswa(LM, "NIM : ");
    if (m == NULL) return;
    cout << "Tugas milik " << m->info.nama << ":" << endl;
    showParentDariChild(LR, m);
}

// (p) (q) count tertentu
void hitungChildParent(ListTugas LT, ListRelasi LR) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    cout << "Jumlah mahasiswa pada tugas tersebut: " << countChildDariParent(LR, t) << endl;
}

void hitungParentChild(ListMahasiswa LM, ListRelasi LR) {
    adrMahasiswa m = pilihMahasiswa(LM, "NIM : ");
    if (m == NULL) return;
    cout << "Jumlah tugas milik mahasiswa tersebut: " << countParentDariChild(LR, m) << endl;
}

// (t) edit relasi
void pesanEdit(int kode) {
    if (kode == 0) cout << "Relasi berhasil diubah." << endl;
    else if (kode == 1) cout << "Relasi lama tidak ditemukan." << endl;
    else cout << "Relasi baru sudah ada, tidak bisa diubah." << endl;
}

void editRelasi(ListTugas LT, ListMahasiswa LM, ListRelasi &LR) {
    cout << "1. Ganti child dari parent tertentu" << endl;
    cout << "2. Ganti parent dari child tertentu" << endl;
    int p = bacaInt("Pilih: ", 1, 2);
    if (p == 1) {
        adrTugas t = pilihTugas(LT);
        if (t == NULL) return;
        adrMahasiswa lama = pilihMahasiswa(LM, "NIM mahasiswa lama : ");
        if (lama == NULL) return;
        adrMahasiswa baru = pilihMahasiswa(LM, "NIM mahasiswa baru : ");
        if (baru == NULL) return;
        pesanEdit(editChildDariParent(LR, t, lama, baru));
    } else {
        adrMahasiswa m = pilihMahasiswa(LM, "NIM mahasiswa : ");
        if (m == NULL) return;
        cout << "Tugas lama -> ";
        adrTugas lama = pilihTugas(LT);
        if (lama == NULL) return;
        cout << "Tugas baru -> ";
        adrTugas baru = pilihTugas(LT);
        if (baru == NULL) return;
        pesanEdit(editParentDariChild(LR, m, lama, baru));
    }
}

void tandaiSelesai(ListTugas LT) {
    adrTugas t = pilihTugas(LT);
    if (t == NULL) return;
    t->info.statusSelesai = true;
    cout << "Tugas ditandai selesai." << endl;
}

// Data contoh untuk demo
void isiDataContoh(ListTugas &LT, ListMahasiswa &LM, ListRelasi &LR) {
    Tugas dt[4] = {
        {1, "Laporan Praktikum Struktur Data", "2026-12-10", 1, false},
        {2, "Presentasi Kelompok RPL", "2026-12-15", 2, false},
        {3, "Tugas Besar Basis Data", "2026-12-20", 1, false},
        {4, "Makalah Etika Profesi", "2026-12-22", 3, false}   // belum punya mahasiswa
    };
    for (int i = 0; i < 4; i++)
        if (findTugas(LT, dt[i].idTugas) == NULL)
            insertLastTugas(LT, newElmTugas(dt[i]));

    Mahasiswa dm[5] = {
        {"1001", "Andi", "Informatika", 3},
        {"1002", "Budi", "Informatika", 3},
        {"1003", "Citra", "Sistem Informasi", 5},
        {"1004", "Dewi", "Informatika", 3},
        {"1005", "Eko", "Informatika", 3}                      // belum punya tugas
    };
    for (int i = 0; i < 5; i++)
        if (findMahasiswa(LM, dm[i].NIM) == NULL)
            insertLastMahasiswa(LM, newElmMahasiswa(dm[i]));

    struct { int t; const char *nim; const char *peran; const char *kon; const char *tgl; } dr[] = {
        {1, "1001", "Ketua", "Menyusun kode", "2026-12-01"},
        {1, "1002", "Anggota", "Menulis laporan", "2026-12-01"},
        {2, "1001", "Anggota", "Membuat slide", "2026-12-02"},
        {2, "1003", "Ketua", "Presenter", "2026-12-02"},
        {3, "1002", "Ketua", "Merancang ERD", "2026-12-03"},
        {3, "1004", "Anggota", "Membuat query", "2026-12-03"}
    };
    for (int i = 0; i < 6; i++) {
        adrTugas t = findTugas(LT, dr[i].t);
        adrMahasiswa m = findMahasiswa(LM, dr[i].nim);
        if (t != NULL && m != NULL && findRelasi(LR, t, m) == NULL) {
            Relasi r = {idRelasiBerikut++, dr[i].peran, dr[i].kon, dr[i].tgl};
            insertLastRelasi(LR, newElmRelasi(r, t, m));
        }
    }
    cout << "Data contoh dimuat." << endl;
}

void tampilMenu() {
    cout << "\n===== MANAJER TUGAS KULIAH (MLL TIPE B) =====" << endl;
    cout << " 1. Insert tugas (parent)" << endl;
    cout << " 2. Insert mahasiswa (child)" << endl;
    cout << " 3. Insert relasi" << endl;
    cout << " 4. Delete tugas" << endl;
    cout << " 5. Delete mahasiswa" << endl;
    cout << " 6. Delete relasi" << endl;
    cout << " 7. Find tugas" << endl;
    cout << " 8. Find mahasiswa" << endl;
    cout << " 9. Cek relasi tugas-mahasiswa" << endl;
    cout << "10. Show semua tugas" << endl;
    cout << "11. Show semua mahasiswa" << endl;
    cout << "12. Show mahasiswa dari tugas tertentu" << endl;
    cout << "13. Show tugas dari mahasiswa tertentu" << endl;
    cout << "14. Show semua tugas beserta mahasiswa (+ info relasi)" << endl;
    cout << "15. Show semua mahasiswa beserta tugas (+ info relasi)" << endl;
    cout << "16. Count mahasiswa pada tugas tertentu" << endl;
    cout << "17. Count tugas milik mahasiswa tertentu" << endl;
    cout << "18. Count mahasiswa tanpa tugas" << endl;
    cout << "19. Count tugas tanpa mahasiswa" << endl;
    cout << "20. Edit relasi" << endl;
    cout << "21. Tandai tugas selesai" << endl;
    cout << "22. Isi data contoh" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListTugas LT;
    ListMahasiswa LM;
    ListRelasi LR;
    createListTugas(LT);
    createListMahasiswa(LM);
    createListRelasi(LR);

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilih menu: ", 0, 22);
        cout << endl;
        switch (pilihan) {
            case 1:  insertTugas(LT); break;
            case 2:  insertMahasiswa(LM); break;
            case 3:  insertRelasi(LT, LM, LR); break;
            case 4:  deleteTugas(LT, LR); break;
            case 5:  deleteMahasiswa(LM, LR); break;
            case 6:  hapusRelasi(LT, LM, LR); break;
            case 7:  cariTugas(LT); break;
            case 8:  cariMahasiswa(LM); break;
            case 9:  cekRelasi(LT, LM, LR); break;
            case 10: showTugas(LT); break;
            case 11: showMahasiswa(LM); break;
            case 12: tampilChildDariParent(LT, LR); break;
            case 13: tampilParentDariChild(LM, LR); break;
            case 14: showParentBesertaChild(LT, LR); break;
            case 15: showChildBesertaParent(LM, LR); break;
            case 16: hitungChildParent(LT, LR); break;
            case 17: hitungParentChild(LM, LR); break;
            case 18: cout << "Mahasiswa tanpa tugas: " << countChildTanpaParent(LM, LR) << endl; break;
            case 19: cout << "Tugas tanpa mahasiswa: " << countParentTanpaChild(LT, LR) << endl; break;
            case 20: editRelasi(LT, LM, LR); break;
            case 21: tandaiSelesai(LT); break;
            case 22: isiDataContoh(LT, LM, LR); break;
            case 0:  cout << "Sampai jumpa!" << endl; break;
        }
    } while (pilihan != 0);

    return 0;
}
