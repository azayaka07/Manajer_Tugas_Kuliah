# Manajer Tugas Kuliah (Multi Linked List Tipe B)

Aplikasi console berbahasa C++ untuk mencatat **tugas kuliah**, **mahasiswa**, dan **penugasan** yang menghubungkan keduanya. Dibuat untuk Tugas Besar Mata Kuliah Struktur Data, Telkom University, dengan Multi Linked List Tipe B.

## Deskripsi Proyek

Satu tugas dapat dikerjakan oleh banyak mahasiswa dan satu mahasiswa dapat memiliki banyak tugas (hubungan M ke N). Setiap pasangan tugas dan mahasiswa menyimpan info penugasan: peran, kontribusi, dan tanggal penugasan.

Data disimpan di memori selama program berjalan. Pengguna berinteraksi lewat menu bernomor di console. Semua list dibuat manual dengan pointer, tanpa library container siap pakai.

## Struktur Data

Program memakai tiga Single Linked List yang digabung menjadi Multi Linked List Tipe B:

| List | Peran | Isi data |
|---|---|---|
| List Tugas | Parent | idTugas, judul, deadline, prioritas, statusSelesai |
| List Mahasiswa | Child | NIM, nama, programStudi, semester |
| List Relasi | Penghubung | idRelasi, peran, kontribusi, tanggalPenugasan, pointer ke tugas dan mahasiswa |

Alasan pemilihan: jumlah data berubah-ubah sehingga linked list lebih cocok daripada array, dan hubungan tugas dengan mahasiswa M ke N sehingga dibutuhkan list relasi tersendiri yang bisa ditelusuri dari dua arah.

## Fitur

| Menu | Fitur |
|---|---|
| 1 | Insert tugas |
| 2 | Insert mahasiswa |
| 3 | Insert relasi tugas dan mahasiswa |
| 4 | Delete tugas (relasinya ikut dihapus) |
| 5 | Delete mahasiswa (relasinya ikut dihapus) |
| 6 | Delete relasi |
| 7 | Find tugas berdasarkan ID |
| 8 | Find mahasiswa berdasarkan NIM |
| 9 | Cek relasi tugas dan mahasiswa tertentu |
| 10 | Show semua tugas |
| 11 | Show semua mahasiswa |
| 12 | Show mahasiswa dari tugas tertentu |
| 13 | Show tugas dari mahasiswa tertentu |
| 14 | Show tugas beserta mahasiswa dan info relasi |
| 15 | Show mahasiswa beserta tugas dan info relasi |
| 16 | Count mahasiswa pada tugas tertentu |
| 17 | Count tugas milik mahasiswa tertentu |
| 18 | Count mahasiswa tanpa tugas |
| 19 | Count tugas tanpa mahasiswa |
| 20 | Edit relasi (ganti mahasiswa atau ganti tugas) |
| 21 | Tandai tugas selesai |
| 22 | Isi data contoh (untuk demo cepat) |

Fitur pendukung: validasi input, pencegahan data kembar (ID tugas, NIM, dan relasi), dan penghapusan yang menjaga konsistensi data.

## Struktur Folder

```
Manajer_Tugas_Kuliah/
└── Uas_Stuta/
    ├── Types.h                    tipe bentukan, element, pointer, dan list
    ├── Tugas.h / Tugas.cpp        ADT List Tugas (parent)
    ├── Mahasiswa.h / Mahasiswa.cpp ADT List Mahasiswa (child)
    ├── Relasi.h / Relasi.cpp      ADT List Relasi, show, count, dan edit
    ├── main.cpp                   menu, input, dan data contoh
    └── Uas_Stuta.cbp              file project Code::Blocks
```

## Cara Menjalankan

Prasyarat: compiler C++ (misalnya g++ atau MinGW) atau Code::Blocks.

**Dengan Code::Blocks**
1. Clone atau download repository ini.
2. Buka `Uas_Stuta/Uas_Stuta.cbp` di Code::Blocks.
3. Tekan **F9** (Build and run).

**Dengan terminal (g++)**
```
cd Uas_Stuta
g++ -std=c++98 main.cpp Tugas.cpp Mahasiswa.cpp Relasi.cpp -o app
./app          # Linux atau Mac
app.exe        # Windows
```

## Cara Penggunaan

1. Jalankan program, lalu pilih **22** untuk memuat data contoh.
2. Pilih **14** untuk melihat setiap tugas beserta mahasiswa dan info relasinya.
3. Coba menu lain (tambah, hapus, cari, hitung, edit relasi) sesuai tabel fitur di atas.
4. Pilih **0** untuk keluar.

Contoh keluaran menu 14:

```
==================================
TUGAS: T001
Judul: Laporan Praktikum Struktur Data
==================================

Mahasiswa:
- NIM: 1001
  Nama: Andi
  Peran: Ketua
  Kontribusi: Menyusun kode
```

## Aturan Data

- ID tugas dan NIM mahasiswa harus unik.
- Pasangan tugas dan mahasiswa yang sama hanya boleh direlasikan satu kali.
- Menghapus tugas atau mahasiswa akan menghapus relasinya terlebih dahulu.

## Anggota Kelompok

| Nama | NIM | Bagian |

| Azayaka Valyandra Bakhi | 103062500097 | Penanggung jawab List Tugas dan relasi |

| Sech Achmad Nahdi | 103062500171 | Penanggung jawab List Mahasiswa dan relasi |
