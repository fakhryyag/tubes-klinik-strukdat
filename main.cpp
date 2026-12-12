#include "klinik.h"


string baca(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

void menu() {
    cout << "\n=========== KLINIK  ===========\n"
         << "1.  Tambah dokter\n"
         << "2.  Cari dokter\n"
         << "3.  Tampilkan dokter\n"
         << "4.  Hapus dokter\n"
         << "5.  Tambah pasien ke dokter\n"
         << "6.  Cari pasien\n"
         << "7.  Tampilkan pasien milik dokter\n"
         << "8.  Hapus pasien dari dokter\n"
         << "9.  Tampilkan semua data\n"
         << "10. Dokter dengan pasien terbanyak\n"
         << "11. Muat data contoh\n"
         << "12. Urutkan dokter berdasarkan nama\n"
         << "13. Urutkan pasien dokter berdasarkan nama\n"
         << "0.  Keluar\n"
         << "Pilih: ";
}

int main() {
    ListDokter L;
    createList(L);
    string pilih;

    do {
        menu();
        getline(cin, pilih);

        if (pilih == "1") {
            InfoDokter x;
            x.idDokter = baca("ID dokter   : ");
            if (findDokter(L, x.idDokter) != NULL) {
                cout << "ID sudah dipakai.\n";
            } else {
                x.nama = baca("Nama        : ");
                x.spesialis = baca("Spesialis   : ");
                insertDokter(L, createDokter(x));
                cout << "Dokter ditambahkan.\n";
            }
        } else if (pilih == "2") {
            adrDokter P = findDokter(L, baca("ID dokter: "));
            if (P == NULL) cout << "Dokter tidak ditemukan.\n";
            else cout << "Ditemukan: dr. " << P->info.nama << " (" << P->info.spesialis << ")\n";
        } else if (pilih == "3") {
            printDokter(L);
        } else if (pilih == "4") {
            deleteDokter(L, baca("ID dokter yang dihapus: "));
        } else if (pilih == "5") {
            adrDokter P = findDokter(L, baca("ID dokter tujuan: "));
            if (P == NULL) {
                cout << "Dokter tidak ditemukan.\n";
            } else {
                InfoPasien x;
                x.idPasien = baca("ID pasien   : ");
                adrDokter pemilik;
                if (findPasien(L, x.idPasien, pemilik) != NULL) {
                    cout << "ID pasien sudah dipakai.\n";
                } else {
                    x.nama = baca("Nama        : ");
                    x.penyakit = baca("Keluhan     : ");
                    x.tanggal = baca("Tanggal   11(ex: 20-11-2026) : " );
                    insertPasien(P, createPasien(x));
                    cout << "Pasien ditambahkan.\n";
                }
            }
        } else if (pilih == "6") {
            adrDokter pemilik;
            adrPasien C = findPasien(L, baca("ID pasien: "), pemilik);
            if (C == NULL) cout << "Pasien tidak ditemukan.\n";
            else cout << "Ditemukan: " << C->info.nama << " (keluhan: " << C->info.penyakit
                      << ") ditangani dr. " << pemilik->info.nama << "\n";
        } else if (pilih == "7") {
            adrDokter P = findDokter(L, baca("ID dokter: "));
            if (P == NULL) cout << "Dokter tidak ditemukan.\n";
            else {
                cout << "Pasien dr. " << P->info.nama << ":\n";
                printPasien(P);
            }
        } else if (pilih == "8") {
            adrDokter P = findDokter(L, baca("ID dokter: "));
            if (P == NULL) cout << "Dokter tidak ditemukan.\n";
            else deletePasien(P, baca("ID pasien yang dihapus: "));
        } else if (pilih == "9") {
            printAll(L);
        } else if (pilih == "10") {
            dokterTerbanyak(L);
        } else if (pilih == "11") {
            isiDataContoh(L);
        } else if (pilih == "12") {
            sortDokter(L);
            printDokter(L);
        } else if (pilih == "13") {
            adrDokter P = findDokter(L, baca("ID dokter: "));
            if (P == NULL) {
                cout << "Dokter tidak ditemukan.\n";
            } else {
                sortPasien(P);
                cout << "Pasien dr. " << P->info.nama << ":\n";
                printPasien(P);
            }
        } else if (pilih != "0") {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != "0");

    hapusSemuaDokter(L);   // bersihkan memori sebelum keluar
    return 0;
}
