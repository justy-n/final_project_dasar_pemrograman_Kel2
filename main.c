# include <stdio.h>
# include <stdlib.h>
# define MAX_MENU 20 // Banyak menu yang dapat ditampilkan sekaligus;
# define MAX_ITEM_PESANAN 20 // Banyak menu yang dapat dipesan sekaligus.
# define MAX_TRANSAKSI 500 // Banyak transaksi yang dapat disimpan sekaligus dalam riwayat.
# define MAX_STRING_KODE_MENU 4 // Kode menu terdiri atas 3 karakter: satu alfabet, dua angka.
# define MAX_STRING_KODE_TRANSAKSI 5 // Kode transaksi, terdiri atas 4 karakter: T-XXX, X yakni angka.
# define MAX_STRING_TEKS 50 // Maksimum teks untuk nama pelanggan, nama kategori, dan nama menu.

typedef enum {
    MAKANAN = 1,
    MINUMAN,
    LAUK
} KategoriMenu;

typedef enum {
    BELUM_LUNAS = 0,
    LUNAS,
    BATAL
} StatusTransaksi;

typedef struct {
    char kode_menu[MAX_STRING_KODE_MENU];
    char nama_menu[MAX_STRING_TEKS];
    KategoriMenu kategori;
    double harga;
    int stok;
} Menu;

typedef struct {
    char kode_menu[MAX_STRING_KODE_MENU];
    char nama_menu[MAX_STRING_TEKS];
    int jumlah_poris;
    double subtotal;
} DetailPesanan;

typedef struct {
    char id_transaksi[MAX_STRING_KODE_TRANSAKSI];
    char nama_pelanggan[MAX_STRING_TEKS];
    DetailPesanan items[MAX_ITEM_PESANAN];
    int jumlah_item;
    double total_bayar;
    double uang_dibayar;
    double uang_kembali;
    StatusTransaksi status;
} Transaksi;

// Kumpulan fungsi "tampilkan"
void tampilkan_menu(const Menu daftar_menu[], int jumlah_menu);
void tampilkan_keranjang(const DetailPesanan keranjang[], int jumlah_keranjang);

// Fungsi input/process untuk pemesanan
int tambah_ke_keranjang(const Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang, const char kode_menu[], int porsi);
int proses_pembayaran(Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int jumlah_keranjang, Transaksi *t, int *total_riwayat_transaksi);

// Searching dan Sorting
void urutkan_menu_harga(Menu daftar_menu[], int jumlah_menu, int mode_urut);
int cari_menu_kode(const Menu daftar_menu[], int jumlah_menu, const char kode_target[]);
int cari_menu_nama(const Menu daftar_menu[], int jumlah_menu, const char nama_target[]);

// Total pembayaran dihitung secara rekursif
double hitung_total_rekursif(const DetailPesanan keranjang[], int jumlah_item);

// IO File .csv
baca_menu(Menu daftar_menu[], int *jumlah_menu);
perbaharui_menu(const Menu daftar_menu[], int jumlah_menu);
simpan_transaksi(const Transaksi *t);
simpan_detail_pesanan(const Transaksi *t);
cetak_struk(const Transaksi *t);

// Baca string, pembersihan input, buat teks untuk enum, dan buat kode transaksi
int baca_string(char teks[], int kapasitas);
void bersihkan_input(void);
const char *buat_teks_kategori(KategoriMenu kat);
const char *buat_teks_status(StatusTransaksi stat);
buat_id_transaksi(int total_riwayat_transaksi, char id_output[]);

int main (void) {

    return 0;
}
