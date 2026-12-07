// buku.cpp - Modul Buku (F1, F5, F6) - Penanggung jawab: Mahasiswa A
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// =====================================================================
// Memori dinamis DaftarBuku
// =====================================================================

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

// Menggandakan kapasitas: alokasi baru, salin n elemen, bebaskan yang lama.
static void perbesar(DaftarBuku& d) {
    int kapBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

// =====================================================================
// F1: kelola buku
// =====================================================================

// Format "BK-xxx": tepat 6 karakter, 3 digit setelah tanda hubung.
bool kodeBukuValid(const string& kode) {
    if (kode.size() != 6 || kode.compare(0, 3, "BK-") != 0) return false;
    for (int i = 3; i < 6; i++)
        if (kode[i] < '0' || kode[i] > '9') return false;
    return true;
}

static bool kategoriValid(int k) { return k >= 0 && k < JML_KATEGORI; }
static bool tahunValid(int th) { return th >= 1500 && th <= 2100; }

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) return false;
    if (b.judul.empty() || b.penulis.empty()) return false;
    if (!kategoriValid(b.kategori) || !tahunValid(b.tahun)) return false;
    if (b.stok < 0 || b.totalDipinjam < 0) return false;
    if (cariKode(d, b.kode) != nullptr) return false;       // kode harus unik
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = b;
    d.n++;
    return true;
}

// Mengubah data deskriptif. Stok tidak diubah di sini (lihat tambahStok)
// karena stok berkaitan dengan transaksi yang sedang berjalan.
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru,
              const string& penulisBaru, int kategoriBaru, int tahunBaru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    if (judulBaru.empty() || penulisBaru.empty()) return false;
    if (!kategoriValid(kategoriBaru) || !tahunValid(tahunBaru)) return false;
    p->judul = judulBaru;
    p->penulis = penulisBaru;
    p->kategori = kategoriBaru;
    p->tahun = tahunBaru;
    return true;
}

bool tambahStok(DaftarBuku& d, const string& kode, int jumlah) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr || jumlah <= 0) return false;
    p->stok += jumlah;
    return true;
}

// Menghapus dengan menggeser elemen sesudahnya ke kiri.
// Larangan menghapus buku yang masih dipinjam diperiksa menu (bukuMasihDipinjam).
bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];
            d.n--;
            return true;
        }
    }
    return false;
}

static string potong(const string& s, int lebar) {
    if ((int)s.size() <= lebar) return s;
    return s.substr(0, lebar - 2) + "..";
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << "(belum ada buku)\n";
        return;
    }
    cout << left << setw(8) << "Kode" << setw(28) << "Judul" << setw(16) << "Penulis"
         << setw(13) << "Kategori" << setw(6) << "Tahun" << setw(6) << "Stok" << "Dipinjam\n";
    cout << string(86, '-') << "\n";
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        cout << left << setw(8) << b.kode << setw(28) << potong(b.judul, 27)
             << setw(16) << potong(b.penulis, 15) << setw(13) << NAMA_KATEGORI[b.kategori]
             << setw(6) << b.tahun << setw(6) << b.stok << b.totalDipinjam << "\n";
    }
}

// =====================================================================
// F5: pencarian
// =====================================================================

static string huruKecil(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] - 'A' + 'a');
    return s;
}

// Mencetak semua buku yang judulnya memuat potongan 'kata' (tanpa peduli huruf besar/kecil).
void cariJudul(const DaftarBuku& d, const string& kata) {
    string kunci = huruKecil(kata);
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (huruKecil(d.data[i].judul).find(kunci) != string::npos) {
            const Buku& b = d.data[i];
            cout << "  " << b.kode << "  " << b.judul << " (" << b.penulis << ", "
                 << b.tahun << ") stok " << b.stok << "\n";
            ditemukan++;
        }
    }
    if (ditemukan == 0) cout << "  Tidak ada judul yang cocok.\n";
}

// Binary search rekursif pada array yang SUDAH terurut menaik menurut kode.
// Kasus dasar 1: kiri > kanan -> tidak ditemukan (-1).
// Kasus dasar 2: elemen tengah = kode -> kembalikan indeks.
// Kasus rekursif: cari di separuh kiri atau separuh kanan.
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// =====================================================================
// F6: pengurutan manual (menukar record utuh)
// =====================================================================

// Insertion sort menaik menurut kode.
void urutkanKode(DaftarBuku& d) {
    for (int i = 1; i < d.n; i++) {
        Buku kunci = d.data[i];                    // seluruh record disimpan
        int j = i - 1;
        while (j >= 0 && d.data[j].kode > kunci.kode) {
            d.data[j + 1] = d.data[j];             // geser record utuh
            j--;
        }
        d.data[j + 1] = kunci;
    }
}

// Selection sort menaik menurut judul (tidak peka huruf besar/kecil).
void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int terkecil = i;
        for (int j = i + 1; j < d.n; j++)
            if (huruKecil(d.data[j].judul) < huruKecil(d.data[terkecil].judul)) terkecil = j;
        if (terkecil != i) {
            Buku sementara = d.data[i];            // tukar record utuh
            d.data[i] = d.data[terkecil];
            d.data[terkecil] = sementara;
        }
    }
}

// x didahulukan dari y bila lebih sering dipinjam; seri -> kode lebih kecil dulu.
static bool lebihDulu(const Buku& x, const Buku& y) {
    if (x.totalDipinjam != y.totalDipinjam) return x.totalDipinjam > y.totalDipinjam;
    return x.kode < y.kode;
}

// Menggabungkan dua bagian terurut a[kiri..tengah] dan a[tengah+1..kanan].
static void gabung(Buku a[], Buku sementara[], int kiri, int tengah, int kanan, int& banding) {
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        banding++;
        if (lebihDulu(a[j], a[i])) sementara[k++] = a[j++];
        else sementara[k++] = a[i++];
    }
    while (i <= tengah) sementara[k++] = a[i++];
    while (j <= kanan) sementara[k++] = a[j++];
    for (int x = kiri; x <= kanan; x++) a[x] = sementara[x];
}

// Merge sort rekursif: bagi dua, urutkan masing-masing, lalu gabung.
static void mergeSortRek(Buku a[], Buku sementara[], int kiri, int kanan, int& banding) {
    if (kiri >= kanan) return;                     // kasus dasar: 0 atau 1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRek(a, sementara, kiri, tengah, banding);
    mergeSortRek(a, sementara, tengah + 1, kanan, banding);
    gabung(a, sementara, kiri, tengah, kanan, banding);
}

int urutkanDipinjam(DaftarBuku& d) {
    int banding = 0;
    if (d.n < 2) return 0;
    Buku* sementara = new Buku[d.n];               // larik bantu, dibebaskan di bawah
    mergeSortRek(d.data, sementara, 0, d.n - 1, banding);
    delete[] sementara;
    return banding;
}

int urutkanDipinjamSederhana(DaftarBuku& d) {
    int banding = 0;
    for (int i = 1; i < d.n; i++) {
        Buku kunci = d.data[i];
        int j = i - 1;
        while (j >= 0) {
            banding++;
            if (!lebihDulu(kunci, d.data[j])) break;
            d.data[j + 1] = d.data[j];
            j--;
        }
        d.data[j + 1] = kunci;
    }
    return banding;
}

// =====================================================================
// Antarmuka menu
// =====================================================================

static void cetakKategori() {
    cout << "Kategori:";
    for (int i = 0; i < JML_KATEGORI; i++) cout << "  " << i << "=" << NAMA_KATEGORI[i];
    cout << "\n";
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int pilih;
    do {
        cout << "\n--- Kelola Buku ---\n"
             << "1. Tambah  2. Ubah  3. Hapus  4. Tambah stok  0. Kembali\n";
        if (!bacaIntRentang("Pilihan: ", 0, 4, pilih)) return;

        if (pilih == 1) {
            Buku b;
            if (!bacaBaris("Kode (BK-xxx): ", b.kode)) return;
            if (!kodeBukuValid(b.kode)) { cout << ">> Gagal: format kode harus BK-xxx (3 digit).\n"; continue; }
            if (cariKode(d, b.kode) != nullptr) { cout << ">> Gagal: kode " << b.kode << " sudah terdaftar.\n"; continue; }
            if (!bacaBaris("Judul: ", b.judul)) return;
            if (!bacaBaris("Penulis: ", b.penulis)) return;
            cetakKategori();
            if (!bacaIntRentang("Kategori (0-4): ", 0, JML_KATEGORI - 1, b.kategori)) return;
            if (!bacaIntRentang("Tahun terbit: ", 1500, 2100, b.tahun)) return;
            if (!bacaIntRentang("Stok: ", 0, 1000, b.stok)) return;
            b.totalDipinjam = 0;
            if (tambahBuku(d, b)) cout << ">> Buku ditambahkan.\n";
            else cout << ">> Gagal: judul dan penulis tidak boleh kosong.\n";
        } else if (pilih == 2) {
            string kode, judul, penulis;
            int kategori, tahun;
            if (!bacaBaris("Kode buku yang diubah: ", kode)) return;
            Buku* p = cariKode(d, kode);
            if (p == nullptr) { cout << ">> Gagal: buku tidak ditemukan.\n"; continue; }
            cout << "Data saat ini: " << p->judul << " / " << p->penulis << "\n";
            if (!bacaBaris("Judul baru: ", judul)) return;
            if (!bacaBaris("Penulis baru: ", penulis)) return;
            cetakKategori();
            if (!bacaIntRentang("Kategori baru (0-4): ", 0, JML_KATEGORI - 1, kategori)) return;
            if (!bacaIntRentang("Tahun terbit baru: ", 1500, 2100, tahun)) return;
            if (ubahBuku(d, kode, judul, penulis, kategori, tahun)) cout << ">> Data buku diubah.\n";
            else cout << ">> Gagal: judul dan penulis tidak boleh kosong.\n";
        } else if (pilih == 3) {
            string kode;
            if (!bacaBaris("Kode buku yang dihapus: ", kode)) return;
            if (cariKode(d, kode) == nullptr) cout << ">> Gagal: buku tidak ditemukan.\n";
            else if (bukuMasihDipinjam(t, kode)) cout << ">> Ditolak: buku masih dipinjam, tidak boleh dihapus.\n";
            else if (hapusBuku(d, kode)) cout << ">> Buku dihapus.\n";
        } else if (pilih == 4) {
            string kode;
            int jumlah;
            if (!bacaBaris("Kode buku: ", kode)) return;
            if (cariKode(d, kode) == nullptr) { cout << ">> Gagal: buku tidak ditemukan.\n"; continue; }
            if (!bacaIntRentang("Jumlah eksemplar ditambah: ", 1, 1000, jumlah)) return;
            tambahStok(d, kode, jumlah);
            cout << ">> Stok " << kode << " sekarang " << cariKode(d, kode)->stok << ".\n";
        }
    } while (pilih != 0);
}

void menuDaftarBuku(DaftarBuku& d) {
    int pilih;
    do {
        cout << "\n";
        tampilBuku(d);
        if (d.n < 2) return;
        cout << "\nUrutkan: 1. Kode  2. Judul  3. Terbanyak dipinjam\n"
             << "         4. Bandingkan merge sort vs insertion sort  0. Selesai\n";
        if (!bacaIntRentang("Pilihan: ", 0, 4, pilih)) return;

        if (pilih == 1) urutkanKode(d);
        else if (pilih == 2) urutkanJudul(d);
        else if (pilih == 3) urutkanDipinjam(d);
        else if (pilih == 4) {
            // Bandingkan pada salinan agar urutan daftar asli tidak berubah.
            DaftarBuku salinan;
            inisialisasi(salinan, d.n);
            for (int i = 0; i < d.n; i++) salinan.data[i] = d.data[i];
            salinan.n = d.n;
            int merge = urutkanDipinjam(salinan);
            for (int i = 0; i < d.n; i++) salinan.data[i] = d.data[i];
            int sederhana = urutkanDipinjamSederhana(salinan);
            bebaskan(salinan);
            cout << ">> Jumlah perbandingan untuk " << d.n << " buku: merge sort = " << merge
                 << ", insertion sort = " << sederhana << "\n";
        }
    } while (pilih != 0);
}

void menuCariBuku(DaftarBuku& d) {
    int pilih;
    do {
        cout << "\n--- Cari Buku ---\n"
             << "1. Berdasarkan potongan judul  2. Berdasarkan kode (binary search)  0. Kembali\n";
        if (!bacaIntRentang("Pilihan: ", 0, 2, pilih)) return;

        if (pilih == 1) {
            string kata;
            if (!bacaBaris("Potongan judul: ", kata)) return;
            if (kata.empty()) { cout << ">> Kata kunci tidak boleh kosong.\n"; continue; }
            cariJudul(d, kata);
        } else if (pilih == 2) {
            string kode;
            if (!bacaBaris("Kode buku: ", kode)) return;
            if (!kodeBukuValid(kode)) { cout << ">> Format kode harus BK-xxx.\n"; continue; }
            urutkanKode(d);                         // syarat binary search: array terurut
            int pos = binarySearchKode(d.data, 0, d.n - 1, kode);
            if (pos < 0) cout << ">> Buku " << kode << " tidak ditemukan.\n";
            else {
                const Buku& b = d.data[pos];
                cout << ">> Ditemukan pada indeks " << pos << ": " << b.judul << " (" << b.penulis
                     << ", " << b.tahun << ") stok " << b.stok << "\n";
            }
        }
    } while (pilih != 0);
}
