// anggota.cpp - modul anggota (Mahasiswa B)
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// Cek format "AG-xxx": 6 karakter, diawali "AG-", lalu 3 digit
bool idAnggotaValid(const string& id) {
    if (id.length() != 6 || id.substr(0, 3) != "AG-") {
        return false;
    }
    for (int i = 3; i < 6; ++i) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }
    return true;
}

// Pembesaran kapasitas (hanya dipakai di file ini)
static void perbesar(DaftarAnggota& d) {
    int kapasitasBaru = (d.kapasitas == 0) ? 4 : d.kapasitas * 2;
    Anggota* arrayBaru = new Anggota[kapasitasBaru];   // 1. buat array baru
    for (int i = 0; i < d.n; ++i) {                    // 2. salin isi lama
        arrayBaru[i] = d.data[i];
    }
    delete[] d.data;                                   // 3. buang array lama
    d.data = arrayBaru;                                // 4. arahkan ke array baru
    d.kapasitas = kapasitasBaru;
}

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    if (kapasitasAwal > 4) kapasitasAwal = 4;   // aturan: kapasitas AWAL maks. 4
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

// false jika format ID salah, nama kosong, atau ID ganda
bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!idAnggotaValid(a.id)) return false;
    if (a.nama.empty()) return false;
    if (cariAnggota(d, a.id) != nullptr) return false;

    if (d.n == d.kapasitas) {
        perbesar(d);                 // tidak dibatasi 4
    }
    d.data[d.n] = a;
    d.data[d.n].sedangPinjam = 0;    // anggota baru belum meminjam
    d.n++;
    return true;
}

// Mengubah nama dan prodi saja
bool ubahAnggota(DaftarAnggota& d, const string& id, const Anggota& baru) {
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr) return false;
    if (baru.nama.empty()) return false;
    p->nama = baru.nama;
    p->prodi = baru.prodi;
    return true;
}

void tampilAnggota(const DaftarAnggota& d) {
    const string garis = "+--------+----------------------+----------------------+--------+\n";
    cout << garis;
    cout << "| " << left << setw(6) << "ID"
         << " | " << setw(20) << "Nama"
         << " | " << setw(20) << "Prodi"
         << " | " << setw(6) << "Pinjam" << " |\n";
    cout << garis;

    for (int i = 0; i < d.n; ++i) {
        cout << "| " << left << setw(6) << d.data[i].id
             << " | " << setw(20) << d.data[i].nama
             << " | " << setw(20) << d.data[i].prodi
             << " | " << setw(6) << d.data[i].sedangPinjam << " |\n";
    }
    cout << garis;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}





