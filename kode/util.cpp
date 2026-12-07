// util.cpp - utilitas masukan yang tahan salah ketik (dipakai bersama)
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

bool bacaBaris(const string& prompt, string& hasil) {
    cout << prompt;
    if (!getline(cin, hasil)) return false;
    // buang spasi di awal dan akhir
    size_t awal = hasil.find_first_not_of(" \t\r");
    size_t akhir = hasil.find_last_not_of(" \t\r");
    hasil = (awal == string::npos) ? "" : hasil.substr(awal, akhir - awal + 1);
    return true;
}

// Mengulang sampai pengguna memasukkan satu bilangan bulat yang utuh.
bool bacaInt(const string& prompt, int& hasil) {
    string baris;
    while (true) {
        if (!bacaBaris(prompt, baris)) return false;
        istringstream iss(baris);
        int nilai;
        char sisa;
        if ((iss >> nilai) && !(iss >> sisa)) {
            hasil = nilai;
            return true;
        }
        cout << "  ! Masukan harus berupa bilangan bulat.\n";
    }
}

bool bacaIntRentang(const string& prompt, int minimal, int maksimal, int& hasil) {
    while (true) {
        if (!bacaInt(prompt, hasil)) return false;
        if (hasil >= minimal && hasil <= maksimal) return true;
        cout << "  ! Nilai harus antara " << minimal << " dan " << maksimal << ".\n";
    }
}

// Format "hari bulan tahun", mis. "3 11 2026". Diulang sampai tanggal valid.
bool bacaTanggal(const string& prompt, Tanggal& tgl) {
    string baris;
    while (true) {
        if (!bacaBaris(prompt, baris)) return false;
        istringstream iss(baris);
        Tanggal t;
        char sisa;
        if ((iss >> t.hari >> t.bulan >> t.tahun) && !(iss >> sisa) && tanggalValid(t)) {
            tgl = t;
            return true;
        }
        cout << "  ! Tanggal tidak valid. Contoh format: 3 11 2026\n";
    }
}
