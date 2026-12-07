# ifndef ENUMS_STRUCTS_H
# define ENUMS_STRUCTS_H

# include "konstanta.h"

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

# endif 