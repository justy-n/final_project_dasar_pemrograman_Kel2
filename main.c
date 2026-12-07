# include <stdio.h>
# define MAX_MENU 20 // Banyak menu yang dapat ditampilkan sekaligus;
# define MAX_ITEM_PESANAN 20 // Banyak menu yang dapat dipesan sekaligus.
# define MAX_TRANSAKSI 500 // Banyak transaksi yang dapat disimpan sekaligus dalam riwayat.
# define MAX_STRING_KODE_MENU 4 // Kode menu terdiri atas 3 karakter: satu alfabet, dua angka.
# define MAX_STRING_KODE_TRANSAKSI 5 // Kode transaksi, terdiri atas 4 karakter: T-XXX, X yakni angka.
# define MAX_STRING_TEKS 50 // Maksimum teks untuk nama pelanggan, nama kategori, dan nama menu.

// KOLEKSI TYPEDEF ENUM & STRUCT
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
    int jumlah_porsi;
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

// PROTOTIPE FUNGSI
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

// FRANKFURT AM MAIN
int main (void) {

    return 0;
}

// FUNGSI-FUNGSI 
int baca_menu(Menu daftar_menu[], int *jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    *jumlah_menu = 0;

    FILE *fp = fopen("menu.csv", "r");
    if (fp == NULL) {
        printf("File 'menu.csv' tidak ada.");
        return 0;
    }

    char buffer_header[8]; // Header CSV: kode_menu,nama_menu,kategori,harga,stok
    if (fgets(buffer_header, sizeof(buffer_header), fp) == NULL) {
        printf("Berkas 'menu.csv' kosong.\n");
        fclose(fp);
        return 0;
    }
 
    int counter = 0;
    int temp_kategori;
    while (counter < MAX_MENU &&
            fscanf(
                fp, " %3[^,],%49[^,],%d,%lf,%d\n",
                daftar_menu[counter].kode_menu,
                daftar_menu[counter].nama_menu,
                &temp_kategori,
                &daftar_menu[counter].harga,
                &daftar_menu[counter].stok) == 5
            ) {
        daftar_menu[counter].kategori = (KategoriMenu) temp_kategori;
        counter++;    
    }

    *jumlah_menu = counter;
    fclose(fp);

    printf("Berhasil memuat %d entri menu dari file 'menu.csv'.\n", counter);
    return 1;
}
int perbaharui_menu(const Menu daftar_menu[], int jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu <= 0) {
        printf("Pointer atau jumlah menu tidak valid.\n");
        return 0;
    }

    FILE *fp = fopen("menu.csv", "w");
    if (fp == NULL) {
        printf("File 'menu.csv' tidak ada.");
        return 0;
    }

    fprintf("fp", "kode_menu,nama_menu,kategori,harga,stok\n");

    for (int i = 0; i < jumlah_menu; i++) {
        fprintf
        (   
            fp, "%s,%s,%d,%.2f,%d\n", 
            daftar_menu[i].kode_menu,
            daftar_menu[i].nama_menu,
            daftar_menu[i].kategori,
            daftar_menu[i].harga,
            daftar_menu[i].stok
        );
    }

    fclose(fp);
    printf("File 'menu.csv' berhasil diperbarui.\n");
    return 1;
}
int simpan_transaksi(const Transaksi *t) {
    if (t == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    FILE *fp = fopen("transaksi.csv", "a");
    if (fp == NULL) {
        printf("File 'transaksi.csv' tidak ada.\n");
        return 0;
    }

    fprintf(
        fp, "%s,%s,%.2f,%.2f,%.2f,%d\n",
        t->id_transaksi,
        t->nama_pelanggan,
        t->total_bayar,
        t->uang_dibayar,
        t->uang_kembali,
        (int)t->status
    );

    fclose(fp);
    printf("Riwayat transaksi pada file 'transaksi.csv' berhasil diperbarui.\n");
    return 1;
}
int simpan_detail_pesanan(const Transaksi *t) {
    if (t == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    if (t->jumlah_item <= 0) {
        printf("Tidak ada item pesanan dalam keranjang.\n");
        return 0;
    }

    FILE *fp = fopen("detail_pesanan.csv", "a");
    if (fp == NULL) {
        printf("File 'detail_pesanan.csv' tidak ada.\n");
        return 0;
    }

    for (int i = 0; i < t->jumlah_item; i++) {
        fprintf(
            fp, "%s,%s,%d,%.2f\n",
            t->id_transaksi,
            t->items[i].kode_menu,
            t->items[i].jumlah_porsi,
            t->items[i].subtotal
        );
    }

    fclose(fp);

    printf("Berhasil menyimpan %d item pesanan transaksi %s ke file 'detail_pesanan.csv'.\n", t->jumlah_item, t->id_transaksi);
    return 1;
}
int cetak_struk(const Transaksi *t) {
    if (t == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    if (t->jumlah_item <= 0) {
        printf("Tidak ada item pesanan dalam keranjang.\n");
        return 0;
    }

    FILE *fp = fopen("nota_pembayaran.txt", "w");
    if (fp == NULL) {
        printf("File 'nota_pembayaran.txt' gagal dibuat.\n");
        return 0;
    }

    fprintf(fp, "%-3s %-22s %-5s %-8s %-10s\n", "No", "Nama Menu", "Porsi", "Harga", "Subtotal");
    fprintf(fp, "----------------------------------------------------\n");

    for (int i = 0; i < t->jumlah_item; i++) {
        double harga_satuan = t->items[i].subtotal / t->items[i].jumlah_porsi;

        fprintf(fp, "%-3d %-22s %-5d Rp%-7.0f Rp%-9.2f\\n",
            i + 1,
            t->items[i].nama_menu,
            t->items[i].jumlah_porsi,
            harga_satuan,
            t->items[i].subtotal
        );
    }

    fprintf(fp, "----------------------------------------------------\n");
    fprintf(fp, "%-32s : Rp%.2f\n", "Total Bayar", t->total_bayar);
    fprintf(fp, "%-32s : Rp%.2f\n", "Uang Tunai", t->uang_dibayar);
    fprintf(fp, "%-32s : Rp%.2f\n", "Kembalian", t->uang_kembali);
    fprintf(fp, "====================================================\n");
    fprintf(fp, "       Terima Kasih atas Kunjungan Anda!            \n");
    fprintf(fp, "====================================================\n");

    fclose(fp);

    printf("Bukti pembayaran berhasil dicetak sebagai file 'nota_pembayaran.txt'.\n");
    return 1;
}