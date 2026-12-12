# Sistem Manajemen Dokter dan Pasien Klinik

Tugas Besar Struktur Data, S1 Teknologi Informasi, Telkom University.
Program ditulis dalam C++ dengan struktur data **Multi Linked List (List to List)**.

## Deskripsi Proyek

Program ini mengelola data dokter dan pasien sebuah klinik. Setiap dokter (parent) memiliki daftar pasien (child) sendiri.
Satu dokter bisa menangani nol sampai banyak pasien, dan setiap pasien hanya terhubung ke satu dokter.
Parent dan child sama-sama berupa single linked list, dan keduanya dapat diurutkan berdasarkan abjad nama.

## Fitur

| Menu | Fitur |
|------|-------|
| 1 | Tambah dokter |
| 2 | Cari dokter berdasarkan ID |
| 3 | Tampilkan semua dokter |
| 4 | Hapus dokter (seluruh pasiennya ikut dihapus) |
| 5 | Tambah pasien ke dokter tertentu |
| 6 | Cari pasien berdasarkan ID, sekaligus menampilkan dokter yang menanganinya |
| 7 | Tampilkan pasien milik satu dokter |
| 8 | Hapus pasien |
| 9 | Tampilkan semua dokter beserta pasiennya |
| 10 | Tampilkan dokter dengan pasien terbanyak |
| 11 | Muat data contoh |
| 12 | Urutkan dokter berdasarkan nama (A-Z) |
| 13 | Urutkan pasien milik satu dokter berdasarkan nama (A-Z) |
| 0 | Keluar |

- ID dokter dan ID pasien bersifat unik, jadi data dengan ID yang sama akan ditolak.
- Pengurutan memakai insertion sort dengan memindahkan elemen (relink pointer), sehingga pasien tetap menempel pada dokternya.
  Huruf besar dan kecil dianggap sama, dan nama yang sama tetap berurutan sesuai masuknya.

## Struktur Data

- **Parent:** `Dokter` (ID, nama, spesialis), berisi `ListPasien pasien` untuk menyimpan child-nya.
- **Child:** `Pasien` (ID, nama, penyakit, tanggal).
- Keduanya berupa *single linked list* yang menyimpan alamat elemen pertama (`first`) dan memakai pointer `next`.
- Alamat elemen memakai `typedef`: `adrDokter` dan `adrPasien`.

```
List Dokter:  [D01] -> [D02] -> [D03] -> NULL
                |        |        |
                v        v        v
              [P01]    [P04]    (kosong)
                |        |
              [P02]    [P05]
                |
              [P03]
```

## Struktur File

| File | Isi |
|------|-----|
| `klinik.h` | Definisi ADT dan deklarasi subprogram |
| `klinik.cpp` | Implementasi seluruh operasi |
| `main.cpp` | Menu utama dan program driver |

## Cara Menjalankan

Pastikan sudah ada compiler C++ (misalnya g++), lalu jalankan:

```bash
g++ main.cpp klinik.cpp -o klinik
./klinik
```

Di Windows, jalankan `klinik.exe` setelah proses compile.

Untuk mencoba cepat, pilih menu **11** (muat data contoh), lalu **12** (urutkan dokter) dan **9** (tampilkan semua).

## Anggota Kelompok

| Nama | NIM | Kelas |
|------|-----|-------|
| Muhammad Fakhry Al Gusra | 103032500141 | IT 49-01 |
| Fauji Ibal Hidayat | 103032500126 | IT 49-01 |

Dosen pengampu: Soni Yora, S.Kom., M.Kom.
