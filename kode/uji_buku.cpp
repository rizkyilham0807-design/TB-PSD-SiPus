// uji_buku.cpp - pengujian otomatis Modul Buku (F1, F5, F6) memakai pola cek().
// Dikompilasi bersama buku.cpp saja:
//   g++ -std=c++17 -Wall -Wextra -Ikode kode/buku.cpp kode/uji_buku.cpp -o uji_buku
// Berkas ini membawa stub bukuMasihDipinjam(); jangan ditautkan bersama
// transaksi.cpp (akan bentrok). Kasus-kasusnya bisa disalin ke uji.cpp gabungan.
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// ---- stub milik modul B, supaya menuBuku dapat diuji sendiri ----
static bool g_masihDipinjam = false;
bool bukuMasihDipinjam(const DaftarTransaksi&, const string&) { return g_masihDipinjam; }

// ---- pengalih masukan/keluaran untuk menguji menu ----
struct MasukanPalsu {
    istringstream in;
    streambuf* lama;
    explicit MasukanPalsu(const string& s) : in(s), lama(cin.rdbuf(in.rdbuf())) {}
    ~MasukanPalsu() { cin.rdbuf(lama); cin.clear(); }
};
struct TangkapKeluaran {
    ostringstream out;
    streambuf* lama;
    TangkapKeluaran() : lama(cout.rdbuf(out.rdbuf())) {}
    ~TangkapKeluaran() { cout.rdbuf(lama); }
};

// Menjalankan menuBuku dengan masukan tersimulasi; mengembalikan keluarannya.
static string jalankanMenuBuku(DaftarBuku& d, const DaftarTransaksi& t, const string& masukan) {
    MasukanPalsu in(masukan);
    TangkapKeluaran tk;
    menuBuku(d, t);
    return tk.out.str();
}

// ---- pembantu data ----
static string kodeKe(int nomor) {
    string s = to_string(nomor);
    return "BK-" + string(3 - s.size(), '0') + s;
}

// n buku dengan kode acak unik (permutasi), judul huruf campuran, dipinjam acak.
static void buatData(DaftarBuku& d, int n, unsigned benih) {
    int* perm = new int[n];
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    unsigned x = benih;
    for (int i = n - 1; i > 0; i--) {
        x = x * 1103515245u + 12345u;
        int j = static_cast<int>((x >> 16) % (i + 1));
        int t = perm[i]; perm[i] = perm[j]; perm[j] = t;
    }
    for (int i = 0; i < n; i++) {
        x = x * 1103515245u + 12345u;
        char huruf = static_cast<char>('a' + (x >> 16) % 26);
        string judul = string(1, huruf) + "uku ";
        judul += (x & 1) ? "Alfa" : "beta";
        judul += to_string(perm[i] % 7);
        Buku b = {kodeKe(perm[i]), judul, "Penulis", static_cast<int>(x % JML_KATEGORI),
                  2000 + perm[i] % 25, 1, static_cast<int>((x >> 8) % 10)};
        tambahBuku(d, b);
    }
    delete[] perm;
}

static bool urutBenar(const DaftarBuku& d, KriteriaUrut k) {
    for (int i = 1; i < d.n; i++) {
        const Buku& a = d.data[i - 1];
        const Buku& b = d.data[i];
        bool ok;
        if (k == URUT_KODE) ok = a.kode < b.kode;
        else if (k == URUT_JUDUL) {
            string ja = keHurufKecil(a.judul), jb = keHurufKecil(b.judul);
            ok = (ja < jb) || (ja == jb && a.kode < b.kode);
        } else {
            ok = (a.totalDipinjam > b.totalDipinjam) ||
                 (a.totalDipinjam == b.totalDipinjam && a.kode < b.kode);
        }
        if (!ok) return false;
    }
    return true;
}

static bool urutanSama(const DaftarBuku& x, const DaftarBuku& y) {
    if (x.n != y.n) return false;
    for (int i = 0; i < x.n; i++)
        if (x.data[i].kode != y.data[i].kode) return false;
    return true;
}

int main() {
    // ---------- memori dinamis dan pembesaran ----------
    DaftarBuku d;
    inisialisasi(d, 2);
    cek(d.n == 0 && d.kapasitas == 2 && d.data != nullptr, "inisialisasi: n=0, kapasitas sesuai");

    DaftarBuku kecil;
    inisialisasi(kecil, 0);
    cek(kecil.kapasitas == 1, "inisialisasi: kapasitas < 1 dijadikan 1");
    bebaskan(kecil);

    cek(tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0}), "tambah buku pertama");
    cek(tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0}), "tambah buku kedua");
    cek(d.n == 2 && d.kapasitas == 2, "belum membesar saat array tepat penuh");
    cek(tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0}), "tambah buku ketiga memicu pembesaran");
    cek(d.n == 3 && d.kapasitas == 4, "kapasitas berlipat dua (2 -> 4)");
    cek(d.data[0].kode == "BK-002" && d.data[1].judul == "Algoritma" && d.data[2].penulis == "Sari",
        "isi lama utuh setelah pembesaran");
    cek(tambahBuku(d, {"BK-004", "Jaringan Komputer", "Dewi", 2, 2021, 4, 5}) &&
        tambahBuku(d, {"BK-005", "Kalkulus", "Agus", 3, 2020, 0, 1}) &&
        d.n == 5 && d.kapasitas == 8, "pembesaran kedua (4 -> 8)");

    // ---------- validasi tambah ----------
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda) && d.n == 5, "kode ganda ditolak");
    cek(!tambahBuku(d, {"BK-1", "X", "Y", 0, 2020, 1, 0}) &&
        !tambahBuku(d, {"AG-001", "X", "Y", 0, 2020, 1, 0}) &&
        !tambahBuku(d, {"bk-009", "X", "Y", 0, 2020, 1, 0}) &&
        !tambahBuku(d, {"BK-00A", "X", "Y", 0, 2020, 1, 0}), "format kode salah ditolak");
    cek(!tambahBuku(d, {"BK-010", "", "Y", 0, 2020, 1, 0}) &&
        !tambahBuku(d, {"BK-010", "X", "   ", 0, 2020, 1, 0}), "judul atau penulis kosong ditolak");
    cek(!tambahBuku(d, {"BK-010", "X", "Y", -1, 2020, 1, 0}) &&
        !tambahBuku(d, {"BK-010", "X", "Y", JML_KATEGORI, 2020, 1, 0}), "kategori di luar rentang ditolak");
    cek(!tambahBuku(d, {"BK-010", "X", "Y", 0, 999, 1, 0}) &&
        !tambahBuku(d, {"BK-010", "X", "Y", 0, 2020, -1, 0}), "tahun tidak masuk akal dan stok negatif ditolak");
    cek(d.n == 5, "penolakan tidak mengubah jumlah data");

    // ---------- cariKode ----------
    Buku* p = cariKode(d, "BK-003");
    cek(p != nullptr && p->judul == "Basis Data", "cariKode menemukan record");
    p->stok = 9;
    cek(cariKode(d, "BK-003")->stok == 9, "ubah lewat pointer mengubah data asli");
    cek(cariKode(d, "BK-999") == nullptr, "cariKode kode tidak ada -> nullptr");

    // ---------- ubahBuku ----------
    Buku baru = {"XXXX", "Struktur Data Lanjut", "Wati S.", 4, 2025, 7, 99};
    cek(ubahBuku(d, "BK-002", baru), "ubahBuku berhasil");
    Buku* u = cariKode(d, "BK-002");
    cek(u->judul == "Struktur Data Lanjut" && u->kategori == 4 && u->stok == 7 &&
        u->kode == "BK-002" && u->totalDipinjam == 0, "ubahBuku: kode dan totalDipinjam tidak berubah");
    cek(!ubahBuku(d, "BK-777", baru), "ubahBuku kode tidak ada -> false");
    Buku buruk = baru; buruk.tahun = 5;
    cek(!ubahBuku(d, "BK-002", buruk) && cariKode(d, "BK-002")->tahun == 2025, "ubahBuku data tidak valid -> data tetap");

    // ---------- hapusBuku ----------
    cek(hapusBuku(d, "BK-003") && d.n == 4 && cariKode(d, "BK-003") == nullptr, "hapus buku di tengah");
    cek(d.data[0].kode == "BK-002" && d.data[1].kode == "BK-001" &&
        d.data[2].kode == "BK-004" && d.data[3].kode == "BK-005", "elemen bergeser, urutan lain terjaga");
    cek(!hapusBuku(d, "BK-003"), "hapus kode yang sudah tidak ada -> false");
    cek(hapusBuku(d, "BK-002") && hapusBuku(d, "BK-005") && d.n == 2, "hapus elemen pertama dan terakhir");
    hapusBuku(d, "BK-001"); hapusBuku(d, "BK-004");
    cek(d.n == 0 && tambahBuku(d, {"BK-050", "Baru", "Lagi", 0, 2020, 1, 0}) && d.n == 1,
        "kosongkan semua lalu tambah lagi");
    bebaskan(d);
    cek(d.data == nullptr && d.n == 0 && d.kapasitas == 0, "bebaskan: pointer null, n dan kapasitas nol");

    // ---------- pengurutan dan binary search ----------
    DaftarBuku s;
    inisialisasi(s, 4);
    tambahBuku(s, {"BK-030", "cara Kerja", "A", 0, 2020, 1, 2});
    tambahBuku(s, {"BK-010", "Algoritma", "B", 1, 2021, 1, 7});
    tambahBuku(s, {"BK-050", "basis Data", "C", 2, 2022, 1, 2});
    tambahBuku(s, {"BK-020", "Dasar C++", "D", 3, 2023, 1, 0});
    tambahBuku(s, {"BK-040", "Elektronika", "E", 4, 2024, 1, 7});
    cek(!terurutKode(s), "terurutKode: data acak dikenali belum terurut");
    urutkanKode(s);
    cek(urutBenar(s, URUT_KODE) && terurutKode(s), "urutkanKode menghasilkan urutan menaik");
    cek(s.data[0].kode == "BK-010" && s.data[0].judul == "Algoritma" && s.data[0].penulis == "B" &&
        s.data[3].kode == "BK-040" && s.data[3].penulis == "E", "pengurutan menukar record utuh (kolom tetap menempel)");
    urutkanKode(s);
    cek(urutBenar(s, URUT_KODE), "mengurutkan data yang sudah terurut tetap benar");

    cek(binarySearchKode(s.data, 0, s.n - 1, "BK-010") == 0, "binary search: elemen pertama");
    cek(binarySearchKode(s.data, 0, s.n - 1, "BK-030") == 2, "binary search: elemen tengah");
    cek(binarySearchKode(s.data, 0, s.n - 1, "BK-050") == 4, "binary search: elemen terakhir");
    cek(binarySearchKode(s.data, 0, s.n - 1, "BK-001") == -1 &&
        binarySearchKode(s.data, 0, s.n - 1, "BK-099") == -1 &&
        binarySearchKode(s.data, 0, s.n - 1, "BK-025") == -1, "binary search: kode tidak ada (sebelum, sesudah, di antara)");
    cek(binarySearchKode(s.data, 0, -1, "BK-010") == -1, "binary search: rentang kosong (kiri > kanan)");
    cek(binarySearchKode(s.data, 1, 1, "BK-020") == 1 && binarySearchKode(s.data, 1, 1, "BK-030") == -1,
        "binary search: satu elemen");

    urutkanSederhana(s, URUT_JUDUL);
    cek(urutBenar(s, URUT_JUDUL) && s.data[0].judul == "Algoritma" && s.data[1].judul == "basis Data",
        "urut judul tidak peka huruf besar/kecil");
    urutkanSederhana(s, URUT_DIPINJAM);
    cek(urutBenar(s, URUT_DIPINJAM) && s.data[0].kode == "BK-010" && s.data[1].kode == "BK-040" &&
        s.data[4].kode == "BK-020", "urut jumlah dipinjam: terbanyak dulu, seri diurut kode");

    DaftarBuku kosong;
    inisialisasi(kosong, 1);
    cek(urutkanSederhana(kosong, URUT_KODE) == 0 && urutkanMerge(kosong, URUT_KODE) == 0 && kosong.n == 0,
        "mengurutkan daftar kosong aman");
    tambahBuku(kosong, {"BK-001", "Satu", "S", 0, 2020, 1, 0});
    cek(urutkanSederhana(kosong, URUT_KODE) == 0 && urutkanMerge(kosong, URUT_JUDUL) == 0 && kosong.n == 1,
        "mengurutkan satu elemen aman");
    bebaskan(kosong);
    bebaskan(s);

    // ---------- merge sort vs selection sort ----------
    const KriteriaUrut semua[3] = {URUT_KODE, URUT_JUDUL, URUT_DIPINJAM};
    bool samaSemua = true, benarSemua = true;
    for (int i = 0; i < 3; i++) {
        DaftarBuku a, b;
        inisialisasi(a, 4); inisialisasi(b, 4);
        buatData(a, 50, 7u + static_cast<unsigned>(i));
        for (int j = 0; j < a.n; j++) tambahBuku(b, a.data[j]);
        urutkanSederhana(a, semua[i]);
        urutkanMerge(b, semua[i]);
        if (!urutanSama(a, b)) samaSemua = false;
        if (!urutBenar(b, semua[i])) benarSemua = false;
        bebaskan(a); bebaskan(b);
    }
    cek(benarSemua, "merge sort benar untuk kode, judul, jumlah dipinjam (50 data acak)");
    cek(samaSemua, "hasil merge sort sama dengan selection sort");

    DaftarBuku besar, salinan;
    inisialisasi(besar, 4); inisialisasi(salinan, 4);
    buatData(besar, 64, 99u);
    for (int j = 0; j < besar.n; j++) tambahBuku(salinan, besar.data[j]);
    long banding1 = urutkanSederhana(besar, URUT_KODE);
    long banding2 = urutkanMerge(salinan, URUT_KODE);
    cek(banding1 == 64L * 63 / 2, "selection sort: tepat n(n-1)/2 perbandingan");
    cek(banding2 < banding1 && banding2 <= 64L * 6, "merge sort: perbandingan jauh lebih sedikit (<= n log2 n)");
    bebaskan(besar); bebaskan(salinan);

    // ---------- pencarian judul ----------
    cek(cocokJudul("Struktur Data", "STRUKTUR") && cocokJudul("Struktur Data", "ktur d") &&
        cocokJudul("Struktur Data", "data"), "cocokJudul: potongan, tidak peka huruf");
    cek(!cocokJudul("Struktur Data", "xyz") && !cocokJudul("Struktur Data", ""), "cocokJudul: tidak cocok dan kata kosong");
    cek(kodeBukuValid("BK-001") && kodeBukuValid("BK-999") && !kodeBukuValid("BK-0001") &&
        !kodeBukuValid("BK 001") && !kodeBukuValid(""), "kodeBukuValid");

    DaftarBuku c;
    inisialisasi(c, 2);
    tambahBuku(c, {"BK-001", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(c, {"BK-002", "Data Mining", "Budi", 1, 2023, 1, 0});
    tambahBuku(c, {"BK-003", "Jaringan", "Sari", 2, 2022, 2, 0});
    string hasilCari;
    {
        TangkapKeluaran tk;
        cariJudul(c, "dATa");
        hasilCari = tk.out.str();
    }
    cek(hasilCari.find("BK-001") != string::npos && hasilCari.find("BK-002") != string::npos &&
        hasilCari.find("BK-003") == string::npos && hasilCari.find("Ditemukan 2 buku") != string::npos,
        "cariJudul menampilkan hanya yang cocok");
    {
        TangkapKeluaran tk;
        cariJudul(c, "zzz");
        hasilCari = tk.out.str();
        tk.out.str("");
        cariJudul(c, "");
        hasilCari += tk.out.str();
    }
    cek(hasilCari.find("Tidak ada buku") != string::npos && hasilCari.find("tidak boleh kosong") != string::npos,
        "cariJudul: tidak ada hasil dan kata kunci kosong");

    // ---------- menu (masukan disimulasikan) ----------
    DaftarTransaksi t = {nullptr, 0, 0};
    string o;
    jalankanMenuBuku(c, t, "1\nbk-100\nPemrograman C++\nBudi\n1\n2024\n5\n0\n");
    Buku* b = cariKode(c, "BK-100");
    cek(b != nullptr && b->kategori == 0 && b->tahun == 2024 && b->stok == 5 && c.n == 4 && c.kapasitas == 4,
        "menu tambah: masukan huruf kecil dinormalkan, array membesar 2 -> 4");

    o = jalankanMenuBuku(c, t, "1\nXX\nBK-001\nBK-101\n\nJudul Ok\nPenulis Ok\n9\nabc\n3\n20x\n2020\n-5\n12\n0\n");
    b = cariKode(c, "BK-101");
    cek(b != nullptr && b->kategori == 2 && b->tahun == 2020 && b->stok == 12 &&
        o.find("Format kode") != string::npos && o.find("sudah dipakai") != string::npos &&
        o.find("angka bulat") != string::npos && o.find("antara 1 dan 5") != string::npos,
        "menu tambah: masukan salah diulang sampai valid");

    jalankanMenuBuku(c, t, "2\nBK-100\n\n\n2\n\n99\n0\n");
    b = cariKode(c, "BK-100");
    cek(b->judul == "Pemrograman C++" && b->kategori == 1 && b->tahun == 2024 && b->stok == 99,
        "menu ubah: Enter mempertahankan nilai lama");

    g_masihDipinjam = true;
    int sebelum = c.n;
    o = jalankanMenuBuku(c, t, "3\nBK-100\n0\n");
    g_masihDipinjam = false;
    cek(c.n == sebelum && o.find("masih dipinjam") != string::npos,
        "menu hapus: ditolak bila buku masih dipinjam");

    o = jalankanMenuBuku(c, t, "3\nBK-100\nn\n3\nBK-100\ny\n3\nBK-999\n0\n");
    cek(c.n == 4 && cariKode(c, "BK-100") == nullptr && o.find("tidak ditemukan") != string::npos,
        "menu hapus: konfirmasi n membatalkan, y menghapus, kode tak ada dilaporkan");

    sebelum = c.n;
    jalankanMenuBuku(c, t, "1\nBK-2");        // masukan habis di tengah proses
    cek(c.n == sebelum, "menu berhenti dengan aman saat masukan habis (tidak menggantung)");
    string keluaranMenu;
    {
        MasukanPalsu in("2\n4\n5\n1\n0\n");      // urut kode, urut dipinjam, bandingkan (kode), kembali
        TangkapKeluaran tk;
        menuDaftarBuku(c);
        keluaranMenu = tk.out.str();
    }
    cek(urutBenar(c, URUT_DIPINJAM), "menu daftar: urut berdasarkan jumlah dipinjam");
    cek(keluaranMenu.find("Selection sort") != string::npos && keluaranMenu.find("Merge sort rekursif") != string::npos,
        "menu daftar: perbandingan jumlah perbandingan kedua algoritma tampil");
    {
        MasukanPalsu in("1\nbk-002\n1\nBK-555\n2\ndata\n2\nzzz\n0\n");
        TangkapKeluaran tk;
        menuCariBuku(c);
        keluaranMenu = tk.out.str();
    }
    cek(keluaranMenu.find("Ditemukan pada indeks") != string::npos &&
        keluaranMenu.find("BK-555 tidak ditemukan") != string::npos &&
        keluaranMenu.find("Ditemukan 2 buku") != string::npos && terurutKode(c),
        "menu cari: binary search (data diurutkan dulu), kode tak ada, cari judul");
    bebaskan(c);

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
