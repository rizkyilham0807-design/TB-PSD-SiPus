// buku.cpp - Modul Buku (Mahasiswa A)
// Isi: F1 (kelola buku), F5 (pencarian), F6 (pengurutan manual),
//      binary search rekursif, memori dinamis DaftarBuku, merge sort rekursif.
#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"
using namespace std;

// ======================================================================
// Memori dinamis DaftarBuku
// ======================================================================

// Menggandakan kapasitas: alokasi array baru, salin isi lama, bebaskan yang lama.
static void perbesar(DaftarBuku& d) {
    int kapBaru = (d.kapasitas > 0) ? d.kapasitas * 2 : 1;
    Buku* baru = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];   // salin isi lama
    delete[] d.data;                                      // bebaskan array lama
    d.data = baru;
    d.kapasitas = kapBaru;
}

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Salinan penuh (dipakai untuk membandingkan algoritma pengurutan
// tanpa mengubah data asli).
static void salinDaftar(const DaftarBuku& sumber, DaftarBuku& tujuan) {
    inisialisasi(tujuan, sumber.n > 0 ? sumber.n : 1);
    for (int i = 0; i < sumber.n; i++) tujuan.data[i] = sumber.data[i];
    tujuan.n = sumber.n;
}

// ======================================================================
// Fungsi pembantu string dan validasi
// ======================================================================

string keHurufKecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    return hasil;
}

static string keHurufBesar(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = static_cast<char>(toupper(static_cast<unsigned char>(hasil[i])));
    return hasil;
}

static string pangkas(const string& s) {
    size_t awal = 0, akhir = s.size();
    while (awal < akhir && isspace(static_cast<unsigned char>(s[awal]))) awal++;
    while (akhir > awal && isspace(static_cast<unsigned char>(s[akhir - 1]))) akhir--;
    return s.substr(awal, akhir - awal);
}

bool kodeBukuValid(const string& kode) {
    if (kode.size() != 6 || kode.compare(0, 3, "BK-") != 0) return false;
    for (int i = 3; i < 6; i++)
        if (!isdigit(static_cast<unsigned char>(kode[i]))) return false;
    return true;
}

// Data selain kode: judul/penulis tidak kosong, kategori dan tahun masuk akal.
static bool dataBukuValid(const Buku& b) {
    if (pangkas(b.judul).empty() || pangkas(b.penulis).empty()) return false;
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (b.tahun < 1000 || b.tahun > 2100) return false;
    if (b.stok < 0 || b.totalDipinjam < 0) return false;
    return true;
}

// ======================================================================
// F1: tambah, ubah, hapus, cari berdasarkan kode
// ======================================================================

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) return false;
    if (!dataBukuValid(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;     // kode harus unik
    if (d.n == d.kapasitas) perbesar(d);                  // array penuh -> membesar
    d.data[d.n++] = b;
    return true;
}

// Mengembalikan pointer ke record asli (atau nullptr), sehingga pemanggil
// dapat mengubah data langsung lewat operator panah.
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    for (int i = static_cast<int>(p - d.data); i < d.n - 1; i++)
        d.data[i] = d.data[i + 1];                        // geser ke kiri
    d.n--;
    return true;
}

// Kode dan totalDipinjam tidak berubah; sisanya diganti dari dataBaru.
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& dataBaru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    if (!dataBukuValid(dataBaru)) return false;
    p->judul    = dataBaru.judul;
    p->penulis  = dataBaru.penulis;
    p->kategori = dataBaru.kategori;
    p->tahun    = dataBaru.tahun;
    p->stok     = dataBaru.stok;
    return true;
}

// ======================================================================
// Tampilan tabel
// ======================================================================

// Memotong teks agar muat di kolom selebar lebar (termasuk 1 spasi pemisah),
// tanpa memotong di tengah karakter UTF-8.
static string potong(const string& s, size_t lebar) {
    if (s.size() < lebar) return s;
    size_t batas = lebar - 2;
    while (batas > 0 && (static_cast<unsigned char>(s[batas]) & 0xC0) == 0x80) batas--;
    return s.substr(0, batas) + "~";
}

static void cetakHeader() {
    ios_base::fmtflags lama = cout.flags();
    cout << left << setw(8) << "Kode" << setw(28) << "Judul" << setw(18) << "Penulis"
         << setw(13) << "Kategori" << setw(6) << "Tahun" << setw(6) << "Stok"
         << "Dipinjam" << '\n'
         << string(87, '-') << '\n';
    cout.flags(lama);
}

static void cetakBaris(const Buku& b) {
    ios_base::fmtflags lama = cout.flags();
    string kat = (b.kategori >= 0 && b.kategori < JML_KATEGORI) ? NAMA_KATEGORI[b.kategori] : "?";
    cout << left << setw(8) << b.kode << setw(28) << potong(b.judul, 28)
         << setw(18) << potong(b.penulis, 18) << setw(13) << potong(kat, 13)
         << setw(6) << b.tahun << setw(6) << b.stok << b.totalDipinjam << '\n';
    cout.flags(lama);
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << "(belum ada data buku)\n";
        return;
    }
    cetakHeader();
    for (int i = 0; i < d.n; i++) cetakBaris(d.data[i]);
    cout << "Total: " << d.n << " judul buku\n";
}

// ======================================================================
// F5: pencarian
// ======================================================================

// Mencari potongan teks tanpa peduli huruf besar/kecil memakai string::find.
bool cocokJudul(const string& judul, const string& kata) {
    if (kata.empty()) return false;
    return keHurufKecil(judul).find(keHurufKecil(kata)) != string::npos;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    if (kata.empty()) {
        cout << "Kata kunci tidak boleh kosong.\n";
        return;
    }
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (cocokJudul(d.data[i].judul, kata)) {
            if (ditemukan == 0) cetakHeader();
            cetakBaris(d.data[i]);
            ditemukan++;
        }
    }
    if (ditemukan == 0) cout << "Tidak ada buku dengan judul mengandung \"" << kata << "\".\n";
    else cout << "Ditemukan " << ditemukan << " buku.\n";
}

// Binary search rekursif. Syarat: arr terurut menaik berdasarkan kode.
// Kasus dasar: kiri > kanan (tidak ditemukan) atau arr[tengah] == kode.
// Mengembalikan indeks, atau -1 bila tidak ada.
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

bool terurutKode(const DaftarBuku& d) {
    for (int i = 1; i < d.n; i++)
        if (d.data[i].kode < d.data[i - 1].kode) return false;
    return true;
}

// ======================================================================
// F6: pengurutan manual (menukar record utuh, tanpa std::sort)
// ======================================================================

// true bila a harus berada sebelum b. Setiap pemanggilan = 1 perbandingan.
// Kode unik, jadi urutan selalu total (tidak ada dua buku yang dianggap sama).
static bool lebihKecil(const Buku& a, const Buku& b, KriteriaUrut k, long& banding) {
    banding++;
    switch (k) {
    case URUT_JUDUL: {
        string ja = keHurufKecil(a.judul), jb = keHurufKecil(b.judul);
        if (ja != jb) return ja < jb;
        return a.kode < b.kode;
    }
    case URUT_DIPINJAM:                       // terbanyak dipinjam lebih dulu
        if (a.totalDipinjam != b.totalDipinjam) return a.totalDipinjam > b.totalDipinjam;
        return a.kode < b.kode;
    case URUT_KODE:
    default:
        return a.kode < b.kode;
    }
}

// Selection sort: cari yang terkecil pada sisa array, tukar record utuhnya.
long urutkanSederhana(DaftarBuku& d, KriteriaUrut k) {
    long banding = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < d.n; j++)
            if (lebihKecil(d.data[j], d.data[min], k, banding)) min = j;
        if (min != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[min];
            d.data[min] = sementara;
        }
    }
    return banding;
}

void urutkanKode(DaftarBuku& d) {
    urutkanSederhana(d, URUT_KODE);
}

// Merge sort rekursif: bagi dua, urutkan masing-masing, gabungkan.
static void mergeSortRek(Buku a[], Buku sementara[], int kiri, int kanan,
                         KriteriaUrut k, long& banding) {
    if (kiri >= kanan) return;                            // kasus dasar: 0 atau 1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRek(a, sementara, kiri, tengah, k, banding);
    mergeSortRek(a, sementara, tengah + 1, kanan, k, banding);

    int i = kiri, j = tengah + 1, x = kiri;
    while (i <= tengah && j <= kanan) {
        if (lebihKecil(a[j], a[i], k, banding)) sementara[x++] = a[j++];
        else                                    sementara[x++] = a[i++];
    }
    while (i <= tengah) sementara[x++] = a[i++];
    while (j <= kanan)  sementara[x++] = a[j++];
    for (int y = kiri; y <= kanan; y++) a[y] = sementara[y];
}

long urutkanMerge(DaftarBuku& d, KriteriaUrut k) {
    if (d.n < 2) return 0;
    long banding = 0;
    Buku* sementara = new Buku[d.n];
    mergeSortRek(d.data, sementara, 0, d.n - 1, k, banding);
    delete[] sementara;
    return banding;
}

// ======================================================================
// Masukan pengguna tervalidasi (dipakai ketiga menu)
// ======================================================================

enum HasilBaca { BACA_OK, BACA_KOSONG, BACA_EOF };

// Mengulang sampai masukan berupa teks tidak kosong. Bila bolehKosong,
// baris kosong dikembalikan sebagai BACA_KOSONG. EOF menghentikan perulangan
// agar program tidak menggantung saat masukan habis.
static HasilBaca bacaTeks(const string& prompt, string& hasil, bool bolehKosong) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) return BACA_EOF;
        s = pangkas(s);
        if (!s.empty()) { hasil = s; return BACA_OK; }
        if (bolehKosong) return BACA_KOSONG;
        cout << "! Masukan tidak boleh kosong.\n";
    }
}

static HasilBaca bacaAngka(const string& prompt, int minimal, int maksimal,
                           int& hasil, bool bolehKosong) {
    string s;
    while (true) {
        HasilBaca h = bacaTeks(prompt, s, bolehKosong);
        if (h != BACA_OK) return h;
        bool angka = s.size() <= 9;                       // cegah overflow int
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit(static_cast<unsigned char>(s[i]))) angka = false;
        if (!angka) {
            cout << "! Masukan harus berupa angka bulat tidak negatif.\n";
            continue;
        }
        int nilai = 0;
        for (size_t i = 0; i < s.size(); i++) nilai = nilai * 10 + (s[i] - '0');
        if (nilai < minimal || nilai > maksimal) {
            cout << "! Nilai harus antara " << minimal << " dan " << maksimal << ".\n";
            continue;
        }
        hasil = nilai;
        return BACA_OK;
    }
}

static void cetakKategori() {
    for (int i = 0; i < JML_KATEGORI; i++)
        cout << "  " << (i + 1) << ". " << NAMA_KATEGORI[i] << '\n';
}

// ======================================================================
// Menu: Kelola Buku (tambah, ubah, hapus)
// Setiap proses mengembalikan false bila masukan habis (EOF).
// ======================================================================

static bool prosesTambah(DaftarBuku& d) {
    Buku b{};
    string kode;
    while (true) {
        HasilBaca h = bacaTeks("Kode buku (BK-xxx, kosong = batal): ", kode, true);
        if (h == BACA_EOF) return false;
        if (h == BACA_KOSONG) { cout << ">> Dibatalkan.\n"; return true; }
        kode = keHurufBesar(kode);
        if (!kodeBukuValid(kode)) {
            cout << "! Format kode harus BK-xxx dengan tiga digit, contoh BK-001.\n";
            continue;
        }
        if (cariKode(d, kode) != nullptr) {
            cout << "! Kode " << kode << " sudah dipakai.\n";
            continue;
        }
        break;
    }
    b.kode = kode;
    int angka = 0;
    if (bacaTeks("Judul   : ", b.judul, false) == BACA_EOF) return false;
    if (bacaTeks("Penulis : ", b.penulis, false) == BACA_EOF) return false;
    cout << "Kategori:\n";
    cetakKategori();
    if (bacaAngka("Pilih kategori: ", 1, JML_KATEGORI, angka, false) == BACA_EOF) return false;
    b.kategori = angka - 1;
    if (bacaAngka("Tahun terbit : ", 1000, 2100, angka, false) == BACA_EOF) return false;
    b.tahun = angka;
    if (bacaAngka("Stok         : ", 0, 100000, angka, false) == BACA_EOF) return false;
    b.stok = angka;
    b.totalDipinjam = 0;

    int kapasitasLama = d.kapasitas;
    if (tambahBuku(d, b)) {
        cout << ">> Berhasil menambah buku " << b.kode << ". Jumlah buku: " << d.n
             << ", kapasitas array: " << d.kapasitas;
        if (d.kapasitas != kapasitasLama) cout << " (array diperbesar dari " << kapasitasLama << ")";
        cout << '\n';
    } else {
        cout << ">> Gagal menambah buku.\n";
    }
    return true;
}

static bool prosesUbah(DaftarBuku& d) {
    string kode;
    HasilBaca h = bacaTeks("Kode buku yang diubah (kosong = batal): ", kode, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_KOSONG) { cout << ">> Dibatalkan.\n"; return true; }
    kode = keHurufBesar(kode);
    Buku* p = cariKode(d, kode);
    if (p == nullptr) { cout << ">> Buku " << kode << " tidak ditemukan.\n"; return true; }

    cetakHeader();
    cetakBaris(*p);
    cout << "Tekan Enter untuk mempertahankan nilai lama.\n";

    Buku baru = *p;
    string teks;
    int angka = 0;
    h = bacaTeks("Judul baru   : ", teks, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_OK) baru.judul = teks;
    h = bacaTeks("Penulis baru : ", teks, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_OK) baru.penulis = teks;
    cetakKategori();
    h = bacaAngka("Kategori baru : ", 1, JML_KATEGORI, angka, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_OK) baru.kategori = angka - 1;
    h = bacaAngka("Tahun baru    : ", 1000, 2100, angka, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_OK) baru.tahun = angka;
    h = bacaAngka("Stok baru     : ", 0, 100000, angka, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_OK) baru.stok = angka;

    if (ubahBuku(d, kode, baru)) cout << ">> Data buku " << kode << " diperbarui.\n";
    else cout << ">> Gagal mengubah data buku.\n";
    return true;
}

static bool prosesHapus(DaftarBuku& d, const DaftarTransaksi& t) {
    string kode;
    HasilBaca h = bacaTeks("Kode buku yang dihapus (kosong = batal): ", kode, true);
    if (h == BACA_EOF) return false;
    if (h == BACA_KOSONG) { cout << ">> Dibatalkan.\n"; return true; }
    kode = keHurufBesar(kode);
    if (cariKode(d, kode) == nullptr) {
        cout << ">> Buku " << kode << " tidak ditemukan.\n";
        return true;
    }
    if (bukuMasihDipinjam(t, kode)) {                     // aturan bisnis
        cout << ">> Ditolak: buku " << kode << " masih dipinjam dan tidak boleh dihapus.\n";
        return true;
    }
    string jawab;
    if (bacaTeks("Yakin hapus " + kode + "? (y/n): ", jawab, false) == BACA_EOF) return false;
    if (jawab == "y" || jawab == "Y") {
        hapusBuku(d, kode);
        cout << ">> Buku " << kode << " dihapus. Sisa " << d.n << " buku.\n";
    } else {
        cout << ">> Dibatalkan.\n";
    }
    return true;
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    while (true) {
        cout << "\n--- Kelola Buku ---\n"
             << "1. Tambah buku\n2. Ubah buku\n3. Hapus buku\n0. Kembali\n";
        int pilihan = 0;
        if (bacaAngka("Pilihan: ", 0, 3, pilihan, false) != BACA_OK) return;
        bool lanjut = true;
        switch (pilihan) {
        case 1: lanjut = prosesTambah(d); break;
        case 2: lanjut = prosesUbah(d); break;
        case 3: lanjut = prosesHapus(d, t); break;
        default: return;
        }
        if (!lanjut) return;
    }
}

// ======================================================================
// Menu: Daftar Buku (tampil, urutkan, bandingkan algoritma)
// ======================================================================

static void urutkanDanTampil(DaftarBuku& d, KriteriaUrut k, const char* nama) {
    long banding = urutkanSederhana(d, k);
    cout << ">> Diurutkan berdasarkan " << nama << " (selection sort, "
         << banding << " perbandingan).\n";
    tampilBuku(d);
}

static bool prosesBandingkan(const DaftarBuku& d) {
    cout << "Bandingkan jumlah perbandingan pada salinan data (data asli tidak berubah).\n"
         << "1. Kode\n2. Judul\n3. Jumlah dipinjam\n";
    int pilih = 0;
    if (bacaAngka("Kriteria: ", 1, 3, pilih, false) == BACA_EOF) return false;
    KriteriaUrut k = (pilih == 1) ? URUT_KODE : (pilih == 2) ? URUT_JUDUL : URUT_DIPINJAM;

    DaftarBuku a, b;
    salinDaftar(d, a);
    salinDaftar(d, b);
    long sederhana = urutkanSederhana(a, k);
    long merge = urutkanMerge(b, k);
    cout << "Jumlah buku             : " << d.n << '\n'
         << "Selection sort          : " << sederhana << " perbandingan\n"
         << "Merge sort rekursif     : " << merge << " perbandingan\n";
    bebaskan(a);
    bebaskan(b);
    return true;
}

void menuDaftarBuku(DaftarBuku& d) {
    while (true) {
        cout << "\n--- Daftar Buku ---\n"
             << "1. Tampilkan (urutan saat ini)\n"
             << "2. Urutkan berdasarkan kode\n"
             << "3. Urutkan berdasarkan judul\n"
             << "4. Urutkan berdasarkan jumlah dipinjam (terbanyak dulu)\n"
             << "5. Bandingkan selection sort dan merge sort\n"
             << "0. Kembali\n";
        int pilihan = 0;
        if (bacaAngka("Pilihan: ", 0, 5, pilihan, false) != BACA_OK) return;
        switch (pilihan) {
        case 1: tampilBuku(d); break;
        case 2: urutkanDanTampil(d, URUT_KODE, "kode"); break;
        case 3: urutkanDanTampil(d, URUT_JUDUL, "judul"); break;
        case 4: urutkanDanTampil(d, URUT_DIPINJAM, "jumlah dipinjam"); break;
        case 5: if (!prosesBandingkan(d)) return; break;
        default: return;
        }
    }
}

// ======================================================================
// Menu: Cari Buku
// ======================================================================

void menuCariBuku(DaftarBuku& d) {
    while (true) {
        cout << "\n--- Cari Buku ---\n"
             << "1. Berdasarkan kode (binary search)\n"
             << "2. Berdasarkan potongan judul\n"
             << "0. Kembali\n";
        int pilihan = 0;
        if (bacaAngka("Pilihan: ", 0, 2, pilihan, false) != BACA_OK) return;
        if (pilihan == 0) return;

        string kata;
        if (pilihan == 1) {
            HasilBaca h = bacaTeks("Kode buku: ", kata, true);
            if (h == BACA_EOF) return;
            if (h == BACA_KOSONG) { cout << ">> Dibatalkan.\n"; continue; }
            kata = keHurufBesar(kata);
            if (!terurutKode(d)) {                        // syarat binary search
                urutkanKode(d);
                cout << ">> Data diurutkan berdasarkan kode terlebih dahulu (syarat binary search).\n";
            }
            int pos = binarySearchKode(d.data, 0, d.n - 1, kata);
            if (pos < 0) {
                cout << ">> Buku " << kata << " tidak ditemukan.\n";
            } else {
                cout << ">> Ditemukan pada indeks " << pos << ".\n";
                cetakHeader();
                cetakBaris(d.data[pos]);
            }
        } else {
            HasilBaca h = bacaTeks("Kata kunci judul: ", kata, true);
            if (h == BACA_EOF) return;
            if (h == BACA_KOSONG) { cout << ">> Dibatalkan.\n"; continue; }
            cariJudul(d, kata);
        }
    }
}
