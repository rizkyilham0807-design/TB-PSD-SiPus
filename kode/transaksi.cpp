// transaksi.cpp - Modul Transaksi (F3, F4, F8) - Penanggung jawab: Mahasiswa B
#include <iostream>
#include <iomanip>
#include <sstream>
#include "sipus.h"
using namespace std;

// =====================================================================
// Memori dinamis DaftarTransaksi
// =====================================================================

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarTransaksi& d) {
    int kapBaru = d.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

Transaksi* cariTransaksi(DaftarTransaksi& d, int nomor) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].nomor == nomor) return &d.data[i];
    return nullptr;
}

// =====================================================================
// Tanggal (struct bersarang di Transaksi)
// Konversi tanggal <-> nomor hari memakai algoritma days-from-civil
// (kalender Gregorian, hari ke-0 = 1 Januari 1970).
// =====================================================================

static bool kabisat(int th) {
    return (th % 4 == 0 && th % 100 != 0) || th % 400 == 0;
}

static int hariDalamBulan(int bln, int th) {
    static const int HARI[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bln == 2 && kabisat(th)) return 29;
    return HARI[bln - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1970 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

int hariKeAngka(const Tanggal& t) {
    int y = t.tahun, m = t.bulan, d = t.hari;
    if (m <= 2) y--;
    int era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - era * 400;
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

Tanggal angkaKeTanggal(int hari) {
    int z = hari + 719468;
    int era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = z - era * 146097;
    int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int mp = (5 * doy + 2) / 153;
    Tanggal t;
    t.hari = doy - (153 * mp + 2) / 5 + 1;
    t.bulan = mp + (mp < 10 ? 3 : -9);
    t.tahun = yoe + era * 400 + (t.bulan <= 2 ? 1 : 0);
    return t;
}

Tanggal tambahHari(const Tanggal& t, int jumlah) {
    return angkaKeTanggal(hariKeAngka(t) + jumlah);
}

string formatTanggal(const Tanggal& t) {
    ostringstream os;
    os << setfill('0') << setw(2) << t.hari << "/" << setw(2) << t.bulan
       << "/" << setw(4) << t.tahun;
    return os.str();
}

string formatRupiah(int jumlah) {
    string angka = to_string(jumlah < 0 ? -jumlah : jumlah);
    string hasil;
    int hitung = 0;
    for (int i = (int)angka.size() - 1; i >= 0; i--) {
        hasil.insert(hasil.begin(), angka[i]);
        if (++hitung % 3 == 0 && i > 0) hasil.insert(hasil.begin(), '.');
    }
    return (jumlah < 0 ? "-Rp" : "Rp") + hasil;
}

// =====================================================================
// F4: selisih hari dan denda
// =====================================================================

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return hariKeAngka(akhir) - hariKeAngka(awal);
}

// Parameter keluaran: hariTerlambat (>= 0) dan denda (Rp).
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
}

// =====================================================================
// F3: peminjaman
// =====================================================================

static bool gagal(string* pesan, const string& isi) {
    if (pesan != nullptr) *pesan = isi;
    return false;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk,
                const Tanggal& tgl, string* pesan) {
    if (!tanggalValid(tgl)) return gagal(pesan, "Tanggal tidak valid.");

    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) return gagal(pesan, "Anggota " + idAg + " tidak ditemukan.");

    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) return gagal(pesan, "Buku " + kodeBk + " tidak ditemukan.");

    if (ag->sedangPinjam >= MAKS_PINJAM)
        return gagal(pesan, "Ditolak: anggota sudah meminjam " +
                            to_string(MAKS_PINJAM) + " buku (batas maksimum).");
    if (bk->stok <= 0)
        return gagal(pesan, "Ditolak: stok buku " + kodeBk + " habis.");

    if (t.n == t.kapasitas) perbesar(t);
    Transaksi& tr = t.data[t.n];
    tr.nomor = t.n + 1;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = Tanggal{0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;
    t.n++;

    // Satu operasi, tiga struktur data berubah (lewat pointer)
    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;

    if (pesan != nullptr) {
        *pesan = "Berhasil. Nomor transaksi: " + to_string(tr.nomor) +
                 "\nBatas kembali: " + formatTanggal(tambahHari(tgl, LAMA_PINJAM)) +
                 " (" + to_string(LAMA_PINJAM) + " hari)";
    }
    return true;
}

// =====================================================================
// F4: pengembalian
// =====================================================================

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* pesan) {
    if (!tanggalValid(tgl)) return gagal(pesan, "Tanggal tidak valid.");

    Transaksi* tr = cariTransaksi(t, nomor);
    if (tr == nullptr) return gagal(pesan, "Transaksi nomor " + to_string(nomor) + " tidak ditemukan.");
    if (tr->selesai) return gagal(pesan, "Transaksi ini sudah selesai (buku sudah dikembalikan).");
    if (selisihHari(tr->tglPinjam, tgl) < 0)
        return gagal(pesan, "Tanggal kembali lebih awal dari tanggal pinjam.");

    Anggota* ag = cariAnggota(a, tr->idAnggota);
    Buku* bk = cariKode(b, tr->kodeBuku);
    if (ag == nullptr || bk == nullptr)
        return gagal(pesan, "Data anggota/buku untuk transaksi ini tidak konsisten.");

    int telat = 0, denda = 0;
    hitungDenda(tr->tglPinjam, tgl, telat, denda);

    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = denda;
    bk->stok++;
    ag->sedangPinjam--;

    if (pesan != nullptr) {
        if (telat == 0) {
            *pesan = "Berhasil. Dikembalikan tepat waktu, tidak ada denda.";
        } else {
            *pesan = "Berhasil. Terlambat " + to_string(telat) + " hari, denda " +
                     formatRupiah(denda) + ".";
        }
    }
    return true;
}

bool bukuMasihDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) return true;
    return false;
}

// =====================================================================
// F8: fungsi rekursif pada array of struct
// =====================================================================

// Kasus dasar : n == 0 (tidak ada elemen) -> 0
// Kasus rekursif: denda elemen terakhir + total denda n-1 elemen pertama
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// Rekursi dulu ke n-1 elemen awal, baru cetak elemen ke-n, sehingga
// keluaran berurutan dari transaksi tertua ke terbaru.
int riwayatRekursif(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;
    int jumlah = riwayatRekursif(arr, n - 1, idAg);
    const Transaksi& tr = arr[n - 1];
    if (tr.idAnggota != idAg) return jumlah;

    cout << "  #" << setw(3) << left << tr.nomor << " " << tr.kodeBuku
         << "  pinjam " << formatTanggal(tr.tglPinjam);
    if (tr.selesai) {
        cout << "  kembali " << formatTanggal(tr.tglKembali)
             << "  denda " << formatRupiah(tr.denda) << "\n";
    } else {
        cout << "  (belum kembali)\n";
    }
    return jumlah + 1;
}
