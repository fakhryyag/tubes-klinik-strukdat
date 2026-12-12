#ifndef klinik_h
#define klinik_h

#include <iostream>
#include <string>

using namespace std;

typedef struct Pasien *adrPasien;
typedef struct Dokter *adrDokter;

struct InfoPasien {
    string idPasien;
    string nama;
    string penyakit;
    string tanggal;
};

struct Pasien {
    InfoPasien info;
    adrPasien next;
};

struct ListPasien {
    adrPasien first;
};


struct InfoDokter {
    string idDokter;
    string nama;
    string spesialis;
};

struct Dokter {
    InfoDokter info;
    adrDokter next;
    ListPasien pasien;
};

struct ListDokter {
    adrDokter first;
};

void createList(ListDokter &L);
adrDokter createDokter(InfoDokter x);
void insertDokter(ListDokter &L, adrDokter P);
adrDokter findDokter(ListDokter L, string idDokter);
void deleteDokter(ListDokter &L, string idDokter);
void printDokter(ListDokter L);
void hapusSemuaDokter(ListDokter &L);

adrPasien createPasien(InfoPasien x);
void insertPasien(adrDokter P, adrPasien C);
adrPasien findPasien(ListDokter L, string idPasien, adrDokter &pemilik);
void deletePasien(adrDokter P, string idPasien);
void printPasien(adrDokter P);
void hapusSemuaPasien(adrDokter P);

int countPasien(adrDokter P);
void dokterTerbanyak(ListDokter L);

void sortDokter(ListDokter &L);
void sortPasien(adrDokter P);

void printAll(ListDokter L);
void isiDataContoh(ListDokter &L);

#endif /* klinik_h */
