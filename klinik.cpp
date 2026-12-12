#include "klinik.h"
#include <cctype>

void createList(ListDokter &L) {
    L.first = NULL;
}

adrDokter createDokter(InfoDokter x) {
    adrDokter P = new Dokter;
    P->info = x;
    P->next = NULL;
    P->pasien.first = NULL;   // dokter baru belum punya pasien
    return P;
}

void insertDokter(ListDokter &L, adrDokter P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrDokter Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrDokter findDokter(ListDokter L, string idDokter) {
    adrDokter P = L.first;
    while (P != NULL) {
        if (P->info.idDokter == idDokter) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void hapusSemuaPasien(adrDokter P) {
    adrPasien C = P->pasien.first;
    while (C != NULL) {
        adrPasien temp = C;
        C = C->next;
        delete temp;
    }
    P->pasien.first = NULL;
}

void deleteDokter(ListDokter &L, string idDokter) {
    if (L.first == NULL) {
        cout << "List dokter kosong.\n";
        return;
    }
    adrDokter P = L.first;
    adrDokter prev = NULL;
    while (P != NULL && P->info.idDokter != idDokter) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        cout << "Dokter dengan ID " << idDokter << " tidak ditemukan.\n";
        return;
    }
    if (prev == NULL) {          // hapus elemen pertama
        L.first = P->next;
    } else {                     // hapus elemen tengah / terakhir
        prev->next = P->next;
    }
    hapusSemuaPasien(P);         // child ikut dihapus
    delete P;
    cout << "Dokter " << idDokter << " beserta pasiennya berhasil dihapus.\n";
}

void printDokter(ListDokter L) {
    if (L.first == NULL) {
        cout << "Belum ada data dokter.\n";
        return;
    }
    adrDokter P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". [" << P->info.idDokter << "] dr. " << P->info.nama
             << " (" << P->info.spesialis << ")\n";
        P = P->next;
    }
}

void hapusSemuaDokter(ListDokter &L) {
    while (L.first != NULL) {
        adrDokter P = L.first;
        L.first = P->next;
        hapusSemuaPasien(P);
        delete P;
    }
}

adrPasien createPasien(InfoPasien x) {
    adrPasien C = new Pasien;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertPasien(adrDokter P, adrPasien C) {
    if (P->pasien.first == NULL) {
        P->pasien.first = C;
    } else {
        adrPasien Q = P->pasien.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrPasien findPasien(ListDokter L, string idPasien, adrDokter &pemilik) {
    adrDokter P = L.first;
    while (P != NULL) {
        adrPasien C = P->pasien.first;
        while (C != NULL) {
            if (C->info.idPasien == idPasien) {
                pemilik = P;
                return C;
            }
            C = C->next;
        }
        P = P->next;
    }
    pemilik = NULL;
    return NULL;
}

void deletePasien(adrDokter P, string idPasien) {
    if (P->pasien.first == NULL) {
        cout << "Dokter ini belum punya pasien.\n";
        return;
    }
    adrPasien C = P->pasien.first;
    adrPasien prev = NULL;
    while (C != NULL && C->info.idPasien != idPasien) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        cout << "Pasien dengan ID " << idPasien << " tidak ditemukan pada dokter ini.\n";
        return;
    }
    if (prev == NULL) {
        P->pasien.first = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    cout << "Pasien " << idPasien << " berhasil dihapus.\n";
}

void printPasien(adrDokter P) {
    if (P->pasien.first == NULL) {
        cout << "   (belum ada pasien)\n";
        return;
    }
    adrPasien C = P->pasien.first;
    int no = 1;
    while (C != NULL) {
        cout << "   " << no++ << ") [" << C->info.idPasien << "] " << C->info.nama
             << " | keluhan: " << C->info.penyakit
             << " | tgl: " << C->info.tanggal << "\n";
        C = C->next;
    }
}

int countPasien(adrDokter P) {
    int n = 0;
    adrPasien C = P->pasien.first;
    while (C != NULL) {
        n++;
        C = C->next;
    }
    return n;
}

void dokterTerbanyak(ListDokter L) {
    if (L.first == NULL) {
        cout << "Belum ada data dokter.\n";
        return;
    }
    adrDokter P = L.first;
    adrDokter best = P;
    while (P != NULL) {
        if (countPasien(P) > countPasien(best)) {
            best = P;
        }
        P = P->next;
    }
    cout << "Dokter dengan pasien terbanyak: dr. " << best->info.nama
         << " (" << countPasien(best) << " pasien)\n";
}

bool namaSebelum(string a, string b) {
    for (size_t i = 0; i < a.size(); i++) {
        a[i] = tolower((unsigned char)a[i]);
    }
    for (size_t i = 0; i < b.size(); i++) {
        b[i] = tolower((unsigned char)b[i]);
    }
    return a < b;
}

void sortDokter(ListDokter &L) {
    if (L.first == NULL || L.first->next == NULL) {
        cout << "Data dokter kurang dari 2, tidak perlu diurutkan.\n";
        return;
    }
    adrDokter sorted = NULL;
    adrDokter P = L.first;
    while (P != NULL) {
        adrDokter nextP = P->next;
        if (sorted == NULL || namaSebelum(P->info.nama, sorted->info.nama)) {
            P->next = sorted;
            sorted = P;
        } else {
            adrDokter Q = sorted;
            while (Q->next != NULL && !namaSebelum(P->info.nama, Q->next->info.nama)) {
                Q = Q->next;
            }
            P->next = Q->next;
            Q->next = P;
        }
        P = nextP;
    }
    L.first = sorted;
    cout << "Dokter berhasil diurutkan berdasarkan nama (A-Z).\n";
}

void sortPasien(adrDokter P) {
    if (P->pasien.first == NULL || P->pasien.first->next == NULL) {
        cout << "Pasien kurang dari 2, tidak perlu diurutkan.\n";
        return;
    }
    adrPasien sorted = NULL;
    adrPasien C = P->pasien.first;
    while (C != NULL) {
        adrPasien nextC = C->next;
        if (sorted == NULL || namaSebelum(C->info.nama, sorted->info.nama)) {
            C->next = sorted;
            sorted = C;
        } else {
            adrPasien Q = sorted;
            while (Q->next != NULL && !namaSebelum(C->info.nama, Q->next->info.nama)) {
                Q = Q->next;
            }
            C->next = Q->next;
            Q->next = C;
        }
        C = nextC;
    }
    P->pasien.first = sorted;
    cout << "Pasien berhasil diurutkan berdasarkan nama (A-Z).\n";
}

void printAll(ListDokter L) {
    if (L.first == NULL) {
        cout << "Data kosong.\n";
        return;
    }
    adrDokter P = L.first;
    while (P != NULL) {
        cout << "\nDokter [" << P->info.idDokter << "] dr. " << P->info.nama
             << " (" << P->info.spesialis << ") - " << countPasien(P) << " pasien\n";
        printPasien(P);
        P = P->next;
    }
}

void isiDataContoh(ListDokter &L) {
    if (findDokter(L, "D01") != NULL || findDokter(L, "D02") != NULL ||
        findDokter(L, "D03") != NULL) {
        cout << "Data contoh tidak dimuat: ID D01/D02/D03 sudah dipakai.\n";
        return;
    }
    insertDokter(L, createDokter({"D01", "Andi", "Umum"}));
    insertDokter(L, createDokter({"D02", "Siti", "Anak"}));
    insertDokter(L, createDokter({"D03", "Budi", "Gigi"}));   // sengaja tanpa pasien

    adrDokter d1 = findDokter(L, "D01");
    adrDokter d2 = findDokter(L, "D02");
    insertPasien(d1, createPasien({"P01", "Rina", "Demam", "17-11-2026"}));
    insertPasien(d1, createPasien({"P02", "Joko", "Batuk", "17-11-2026"}));
    insertPasien(d1, createPasien({"P03", "Dewi", "Pusing", "18-11-2026"}));
    insertPasien(d2, createPasien({"P04", "Bayu", "Flu", "18-11-2026"}));
    insertPasien(d2, createPasien({"P05", "Nina", "Alergi", "19-11-2026"}));
    cout << "Data contoh dimuat (3 dokter, 5 pasien).\n";
}
