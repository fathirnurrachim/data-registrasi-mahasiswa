#ifndef REGISTRASI_H
#define REGISTRASI_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_SKS = 24;       // batas total SKS per mahasiswa
const int MIN_SKS_MK = 1;     // SKS min satu mata kuliah
const int MAX_SKS_MK = 6;     // SKS max satu mata kuliah
const int MIN_TINGKAT = 1;
const int MAX_TINGKAT = 6;


enum { REL_OK, REL_NOT_FOUND, REL_DUPLIKAT, REL_TINGKAT, REL_SKS };

struct MataKuliah {
    string kodeMK;
    string namaMK;
    int sks;
    int tingkat;
};
typedef MataKuliah infotypeM;
typedef struct elmM *adrM;
struct elmM {
    infotypeM info;
    adrM next;
};
struct ListM {
    adrM first;
};

typedef struct elmRelasi *adrRelasi;
struct elmRelasi {
    adrM mk;
    adrRelasi next;
};

struct Mahasiswa {
    string nim;
    string nama;
    string prodi;
    int tingkat;
};
typedef Mahasiswa infotypeD;
typedef struct elmD *adrD;
struct elmD {
    infotypeD info;
    adrD next;
    adrRelasi child;
};
struct ListD {
    adrD first;
};

bool isValidSKS(int sks);
bool isValidTingkat(int tingkat);

void createListD(ListD &L);
void createListM(ListM &L);
adrD alokasiD(infotypeD x);
adrM alokasiM(infotypeM x);
adrRelasi alokasiRelasi(adrM p);

void insertLastD(ListD &L, adrD p);
void insertLastM(ListM &L, adrM p);
int insertRelasi(ListD &L, string nim, adrM mk);


adrD findD(ListD L, string nim);
adrM findM(ListM L, string kode);

void deleteD(ListD &L, string nim);
bool deleteRelasi(ListD &L, string nim, string kode);
void deleteM(ListD &LD, ListM &LM, string kode);

void showD(ListD L);
void showM(ListM L);
void showAll(ListD L);
void showMahasiswaByMK(ListD L, string kode);
int countRelasi(ListD L, string nim);
int totalSKS(ListD L, string nim);

#endif
