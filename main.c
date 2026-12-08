# include <stdio.h>
# include "enums_structs.h"

// PROTOTIPE
// Kumpulan fungsi "tampilkan"
void tampilkan_menu(const Menu daftar_menu[], int jumlah_menu);
void tampilkan_keranjang(const DetailPesanan keranjang[], int jumlah_keranjang);

// Fungsi input/process untuk pemesanan
int tambah_ke_keranjang(const Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang, const char kode_menu[], int jumlah_porsi);
int proses_pembayaran(Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int jumlah_keranjang, Transaksi *t, int *total_riwayat_transaksi);

// Searching dan Sorting
void urutkan_menu_harga(Menu daftar_menu[], int jumlah_menu, int mode_urut);
int cari_menu_kode(const Menu daftar_menu[], int jumlah_menu, const char kode_target[]);
int cari_menu_nama(const Menu daftar_menu[], int jumlah_menu, const char nama_target[]);

// Total pembayaran dihitung secara rekursif
double hitung_total_rekursif(const DetailPesanan keranjang[], int jumlah_item);

// IO File .csv
int baca_menu(Menu daftar_menu[], int *jumlah_menu);
int perbaharui_menu(const Menu daftar_menu[], int jumlah_menu);
int simpan_transaksi(const Transaksi *t);
int simpan_detail_pesanan(const Transaksi *t);
int cetak_struk(const Transaksi *t);

// Baca string, pembersihan input, buat teks untuk enum, dan buat kode transaksi
int baca_string(char teks[], int kapasitas);
void bersihkan_input(void);
const char *buat_teks_kategori(KategoriMenu kat);
const char *buat_teks_status(StatusTransaksi stat);
void buat_id_transaksi(int total_riwayat_transaksi, char id_output[]);

# include "fungsi.c"

// FRANKFURT AM MAIN
int main (void) {

    Menu daftar_menu[MAX_MENU];
    int jumlah_menu = 0;

    DetailPesanan keranjang[MAX_ITEM_PESANAN];
    int jumlah_keranjang = 0;

    Transaksi transaksi;
    int total_riwayat_transaksi = 0;

    int pilihan = -1;

    if (!baca_menu(daftar_menu, &jumlah_menu) || jumlah_menu == 0) {
        printf("Data menu tidak tersedia.\n");
        return 1;
    }

    
    return 0;
}

