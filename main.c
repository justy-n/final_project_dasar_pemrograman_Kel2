# include <stdio.h>

# include "fungsi.h"
# include "fungsi.c"

void tampilkan_menu_utama(void);
void menu_urutkan(const Menu daftar_menu[], int jumlah_menu);
void menu_carikan(const Menu daftar_menu[], int jumlah_menu);
void menu_tambah_ke_keranjang(const Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang);
void menu_pembayaran(Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang, Transaksi *t, int *total_riwayat_transaksi);

// AM MAIN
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

void tampilkan_menu_utama(void) {
    printf(
        "\n"
        "===================================================\n"
        "              SISTEM PEMESANAN WARTEG              \n"
        "===================================================\n"
        "1. Lihat menu\n"
        "2. Urutkan menu berdasarkan harga\n"
        "3. Cari menu\n"
        "4. Tambahkan menu ke keranjang\n"
        "5. Lihat keranjang\n"
        "6. Kosongkan keranjang\n"
        "7. Bayar pesanan\n"
        "0. Keluar\n"
        "===================================================\n"
    );
}
void menu_urutkan(const Menu daftar_menu[], int jumlah_menu) {
    Menu salinan_menu[MAX_MENU];
    int mode_urut;

    printf(
        "1. Termurah -> Termahal (Ascending)\n"
        "2. Termahal -> Termurah (Descending)\n"
        "Pilih jenis pengurutan: "
    );

    if ((baca_angka(&mode_urut)) != 1 || (mode_urut != 1 && mode_urut != 2)) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    for (int i = 0; i < jumlah_menu; i++) {
        salinan_menu[i] = daftar_menu[i];
    }    

    urutkan_menu_harga(salinan_menu, jumlah_menu, mode_urut);
    tampilkan_menu(salinan_menu, jumlah_menu);

}
void menu_carikan(const Menu daftar_menu[], int jumlah_menu) {
    Menu hasil_pencarian[MAX_MENU];
    int jumlah_hasil = 0;
    char kata_pencarian[MAX_STRING_TEKS];
    int mode_pencarian;

    printf(
        "1. Cari berdasarkan nama\n"
        "2. Cari berdasarkan kode\n"
        "Pilih jenis pencarian: "
    );

    if ((baca_angka(&mode_pencarian)) != 1 || (mode_pencarian != 1 && mode_pencarian != 2)) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    if (mode_pencarian == 1) {
        printf("Masukkan nama menu yang dicari: ");
        if(!baca_string(kata_pencarian, MAX_STRING_TEKS) == 0 || strlen(kata_pencarian) == 0) {
            printf("Kata kunci tidak boleh kosong.\n");
        }            
    } else {
        printf("Masukan kode menu yang dicari (contoh: M01): ");
        if(!baca_string(kata_pencarian, MAX_STRING_KODE_MENU) == 0 || strlen(kata_pencarian) == 0) {
            printf("Kode pencarian tidak boleh kosong.\n");
        }
    }

    

    if (mode_pencarian == 1) {
        int indeks = 0;
        for (int i = 0; i < jumlah_menu; i++) {
            indeks = cari_menu_nama(&daftar_menu[i], jumlah_menu - i, kata_pencarian);
            if (indeks == -1) {
                break;
            }

            hasil_pencarian[jumlah_hasil] = daftar_menu[i + indeks];
            jumlah_hasil++;
            i = i + indeks + 1;
        }
    } else {
        int indeks;
        indeks = cari_menu_kode(daftar_menu, jumlah_menu, kata_pencarian);
        if (indeks != -1) {
            hasil_pencarian[jumlah_hasil] = daftar_menu[indeks];
            jumlah_hasil++;
        }
    }

    if (jumlah_hasil == 0) {
        printf("Menu yang dicari tidak ditemukan.\n");
    } else {
        tampilkan_menu(hasil_pencarian, jumlah_hasil);
    }
}
void menu_tambah_ke_keranjang(const Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang) {
    char kode[MAX_ITEM_PESANAN];
    int jumlah_porsi;

    tampilkan_menu(daftar_menu, jumlah_menu);
    printf("Masukkan kode menu (contoh: M01): ");
    if (!baca_string(kode, MAX_STRING_KODE_MENU)) {
        return;
    }

    int indeks = cari_menu_kode(daftar_menu, jumlah_menu, kode);
    if (indeks == -1) {
        printf("Kode menu '%s' tidak ditemukan.\n", kode);
        return;
    }

    if (*jumlah_keranjang >= MAX_ITEM_PESANAN && !ada_di_keranjang(keranjang, *jumlah_keranjang, kode)) {
        printf("Keranjang sudah penuh (maksimal %d jenis menu berbeda).\n", MAX_ITEM_PESANAN);
        return;
    }

    printf("Jumlah porsi '%s': ", daftar_menu[indeks].nama_menu);
    if (baca_angka(&jumlah_porsi) != 1 || jumlah_porsi < 0) {
        printf("Jumlah porsi tidak valid.\n");
        return;
    }

    tambah_ke_keranjang(daftar_menu, jumlah_menu, keranjang, jumlah_keranjang, kode, jumlah_porsi);
}
void menu_pembayaran(Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang, Transaksi *t, int *total_riwayat_transaksi) {
    if (*jumlah_keranjang == 0) {
        printf("Keranjang masih kosong.\n");
        return;
    }
 
    if (proses_pembayaran(daftar_menu, jumlah_menu, keranjang, *jumlah_keranjang, t, total_riwayat_transaksi)) {
        printf("Status transaksi: %s\n", buat_teks_status(t->status));
 
        cetak_struk(t);
        simpan_transaksi(t);
        simpan_detail_pesanan(t);
        perbarui_menu(daftar_menu, jumlah_menu);
 
        *jumlah_keranjang = 0;
    }
}