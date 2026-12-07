// anggota.cpp - Modul Anggota (F2) - Penanggung jawab: Mahasiswa B
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// ---------- Memori dinamis DaftarAnggota ----------

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Menggandakan kapasitas: alokasi baru, salin isi, bebaskan yang lama.
static void perbesar(DaftarAnggota& d) {
    int kapBaru = d.kapasitas * 2;
    Anggota* baru = new Anggota[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

// ---------- Validasi ----------

// Format "AG-xxx": tepat 6 karakter, 3 digit setelah tanda hubung.
bool idAnggotaValid(const string& id) {
    if (id.size() != 6 || id.compare(0, 3, "AG-") != 0) return false;
    for (int i = 3; i < 6; i++)
        if (id[i] < '0' || id[i] > '9') return false;
    return true;
}

// ---------- Operasi data ----------

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!idAnggotaValid(a.id)) return false;
    if (a.nama.empty() || a.prodi.empty()) return false;
    if (cariAnggota(d, a.id) != nullptr) return false;   // ID harus unik
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = a;
    d.data[d.n].sedangPinjam = 0;                        // anggota baru belum meminjam
    d.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr) return false;
    if (namaBaru.empty() || prodiBaru.empty()) return false;
    p->nama = namaBaru;
    p->prodi = prodiBaru;
    return true;                                         // ID & sedangPinjam tidak berubah
}

void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << "(belum ada anggota)\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(24) << "Nama"
         << setw(20) << "Prodi" << "Dipinjam\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        cout << left << setw(8) << a.id << setw(24) << a.nama
             << setw(20) << a.prodi << a.sedangPinjam << "/" << MAKS_PINJAM << "\n";
    }
}
