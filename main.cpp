// =====================================================================
//  main.cpp
//  Program utama: menu registrasi mahasiswa (Multi Linked List Model 1)
//  Kompilasi: g++ main.cpp registrasi.cpp -o registrasi
// =====================================================================
#include <iostream>
#include <sstream>
#include <string>
#include "registrasi.h"

using namespace std;

// ---------------------- helper input ----------------------
static string bacaBaris(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    // buang spasi di awal & akhir
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// mengembalikan -999 bila input bukan angka bulat
static int bacaInt(const string &prompt) {
    string s = bacaBaris(prompt);
    istringstream iss(s);
    int x;
    char sisa;
    if (!(iss >> x) || (iss >> sisa)) return -999;
    return x;
}

static void lapor(Hasil h) { cout << pesanHasil(h) << '\n'; }

// ---------------------- data contoh ----------------------
static void isiDataContoh(ListMahasiswa &L1, ListMK &L2) {
    tambahMK(L2, "IF101", "Algoritma Pemrograman", 3, 1, false);
    tambahMK(L2, "IF102", "Struktur Data",         3, 2, false);
    tambahMK(L2, "IF201", "Basis Data",            3, 2, false);
    tambahMK(L2, "IF301", "Sistem Multimedia",     3, 3, false);
    tambahMK(L2, "IF401", "Kecerdasan Buatan",     3, 4, false);

    tambahMahasiswa(L1, "1001", "Andi",  false);
    tambahMahasiswa(L1, "1002", "Budi",  false);
    tambahMahasiswa(L1, "1003", "Citra", false);

    tambahRelasi(L1, L2, "1001", "IF101");
    tambahRelasi(L1, L2, "1001", "IF102");
    tambahRelasi(L1, L2, "1001", "IF201");
    tambahRelasi(L1, L2, "1002", "IF101");
    tambahRelasi(L1, L2, "1002", "IF102");
    tambahRelasi(L1, L2, "1003", "IF102");
    // IF401 sengaja tanpa peminat (kasus batas)
    cout << "Data contoh dimuat (3 mahasiswa, 5 mata kuliah).\n";
}

static void tampilMenu() {
    cout << "\n=========== REGISTRASI MAHASISWA (Multi Linked List) ===========\n"
         << " 1. Tambah mahasiswa\n"
         << " 2. Tambah mata kuliah\n"
         << " 3. Mahasiswa mengambil mata kuliah\n"
         << " 4. Mahasiswa membatalkan mata kuliah\n"
         << " 5. Hapus mata kuliah\n"
         << " 6. Hapus mahasiswa\n"
         << " 7. Tampilkan data keseluruhan\n"
         << " 8. Tampilkan per mahasiswa\n"
         << " 9. Tampilkan peminat per mata kuliah\n"
         << "10. Tampilkan daftar mata kuliah\n"
         << "11. Peminat terbanyak & tersedikit\n"
         << "12. Muat data contoh\n"
         << " 0. Keluar\n"
         << "================================================================\n";
}

int main() {
    ListMahasiswa L1;
    ListMK L2;
    createListMahasiswa(L1);
    createListMK(L2);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        pilih = bacaInt("Pilih menu: ");

        switch (pilih) {
        case 1: {
            string nim  = bacaBaris("NIM  : ");
            string nama = bacaBaris("Nama : ");
            string pos  = bacaBaris("Sisipkan di (A)wal / (K)hir [K]: ");
            bool awal = (pos == "A" || pos == "a");
            lapor(tambahMahasiswa(L1, nim, nama, awal));
            break;
        }
        case 2: {
            string kode = bacaBaris("Kode MK : ");
            string nama = bacaBaris("Nama MK : ");
            int sks     = bacaInt("SKS (1-24)    : ");
            int tingkat = bacaInt("Tingkat (1-4) : ");
            string pos  = bacaBaris("Sisipkan di (A)wal / (K)hir [K]: ");
            bool awal = (pos == "A" || pos == "a");
            lapor(tambahMK(L2, kode, nama, sks, tingkat, awal));
            break;
        }
        case 3: {
            string nim  = bacaBaris("NIM mahasiswa : ");
            string kode = bacaBaris("Kode MK       : ");
            lapor(tambahRelasi(L1, L2, nim, kode));
            break;
        }
        case 4: {
            string nim  = bacaBaris("NIM mahasiswa : ");
            string kode = bacaBaris("Kode MK       : ");
            lapor(hapusRelasi(L1, nim, kode));
            break;
        }
        case 5: {
            string kode = bacaBaris("Kode MK yang dihapus : ");
            Hasil h = hapusMK(L1, L2, kode);
            lapor(h);
            if (h == OK) cout << "Seluruh relasi ke MK tersebut ikut dihapus.\n";
            break;
        }
        case 6: {
            string nim = bacaBaris("NIM yang dihapus : ");
            lapor(hapusMahasiswa(L1, nim));
            break;
        }
        case 7:
            tampilSemua(L1);
            break;
        case 8: {
            string nim = bacaBaris("NIM mahasiswa : ");
            Hasil h = tampilPerMahasiswa(L1, nim);
            if (h != OK) lapor(h);
            break;
        }
        case 9: {
            string kode = bacaBaris("Kode MK : ");
            Hasil h = tampilPerMK(L1, L2, kode);
            if (h != OK) lapor(h);
            break;
        }
        case 10:
            tampilDaftarMK(L2);
            break;
        case 11:
            tampilPeminatTerbanyakTersedikit(L1, L2);
            break;
        case 12:
            isiDataContoh(L1, L2);
            break;
        case 0:
            cout << "Terima kasih.\n";
            break;
        default:
            cout << "Menu tidak valid.\n";
        }
    }

    hapusSemua(L1, L2);   // bebaskan seluruh memori sebelum keluar
    return 0;
}
