// main.cpp - program utama SiPus (dikerjakan bersama)
#include <iostream>
#include "sipus.h"
using namespace std;

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);       // Kapasitas awal kecil agar
    inisialisasi(anggota, 4);    // fitur pembesaran teruji
    inisialisasi(transaksi, 4);

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku      5. Kembalikan Buku\n"
             << "2. Kelola Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      8. Denda & Riwayat\n"
             << "0. Keluar\n";
        if (!bacaIntRentang("Pilihan: ", 0, 8, pilihan)) break;   // EOF -> keluar rapi

        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: menuDaftarBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota); break;
            case 5: menuKembali(transaksi, buku, anggota); break;
            case 6: menuCariBuku(buku); break;
            case 7: menuLaporan(transaksi, buku); break;
            case 8: menuDenda(transaksi, anggota); break;
            default: break;
        }
    } while (pilihan != 0);

    bebaskan(buku);              // Wajib: tidak boleh ada kebocoran
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
