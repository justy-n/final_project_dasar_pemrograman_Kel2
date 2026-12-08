# include <stdio.h>
# include <string.h>
# include <ctype.h>

# include "fungsi.h"

/* Fungsi I/O untuk File */
int baca_menu(Menu daftar_menu[], int *jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    *jumlah_menu = 0;

    FILE *fp = fopen("data/menu.csv", "r");
    if (fp == NULL) {
        printf("File 'menu.csv' tidak ada.");
        return 0;
    }

    char buffer_header[100]; // Header CSV: kode_menu,nama_menu,kategori,harga,stok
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
int perbarui_menu(const Menu daftar_menu[], int jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu <= 0) {
        printf("Pointer atau jumlah menu tidak valid.\n");
        return 0;
    }

    FILE *fp = fopen("data/menu.csv", "w");
    if (fp == NULL) {
        printf("File 'menu.csv' tidak ada.");
        return 0;
    }

    fprintf(fp, "kode_menu,nama_menu,kategori,harga,stok\n");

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

    FILE *fp = fopen("data/transaksi.csv", "a");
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

    FILE *fp = fopen("data/detail_pesanan.csv", "a");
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

    FILE *fp = fopen("nota/nota_pembayaran.txt", "w");
    if (fp == NULL) {
        printf("File 'nota_pembayaran.txt' gagal dibuat.\n");
        return 0;
    }

    fprintf(fp, "%-3s %-22s %-5s %-8s %-10s\n", "No", "Nama Menu", "Porsi", "Harga", "Subtotal");
    fprintf(fp, "----------------------------------------------------\n");

    for (int i = 0; i < t->jumlah_item; i++) {
        double harga_satuan = t->items[i].subtotal / t->items[i].jumlah_porsi;

        fprintf(fp, "%-3d %-22s %-5d Rp%-7.0f Rp%-9.2f\n",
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

/* Fungsi untuk berinteraksi dengan menu, memesan, melihat yang sudah dipesan, dan melakukan pembayaran */
void tampilkan_menu(const Menu daftar_menu[], int jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu <= 0) {
        printf("Pointer atau jumlah menu tidak valid.\n");
        return;
    }

    printf("===================================================================\n");
    printf("                           MENU WARTEG                             \n");
    printf("===================================================================\n");
    printf("%-3s %-6s %-22s %-12s %-12s %-6s\n", "No", "Kode", "Nama Menu", "Kategori", "Harga", "Stok");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah_menu; i++) {
        printf("%-3d %-6s %-22s %-12s Rp%-10.0f %-6d\n",
            i + 1,
            daftar_menu[i].kode_menu,
            daftar_menu[i].nama_menu,
            buat_teks_kategori(daftar_menu[i].kategori),
            daftar_menu[i].harga,
            daftar_menu[i].stok
        );
    }

    printf("-------------------------------------------------------------------\n");
    printf("Total Menu Tersedia: %d Item\n", jumlah_menu);
    printf("===================================================================\n");

}
void tampilkan_keranjang(const DetailPesanan keranjang[], int jumlah_keranjang) {
    if (keranjang == NULL || jumlah_keranjang <= 0) {
        printf("Pointer atau jumlah keranjang tidak valid.\n");
        return;
    }

    double total_biaya = 0.0;

    printf("\n===================================================================\n");
    printf("                          KERANJANG BELANJA                        \n");
    printf("===================================================================\n");
    printf("%-3s %-6s %-22s %-8s %-12s\n", "No", "Kode", "Nama Menu", "Porsi", "Subtotal");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah_keranjang; i++) {
        printf("%-3d %-6s %-22s %-8d Rp%-12.0f\n",
            i + 1,
            keranjang[i].kode_menu,
            keranjang[i].nama_menu,
            keranjang[i].jumlah_porsi,
            keranjang[i].subtotal
        );

        total_biaya += keranjang[i].subtotal;
    }

    printf("-------------------------------------------------------------------\n");
    printf(" Total Jenis Pesanan : %d Item\n", jumlah_keranjang);
    printf(" Total Biaya Belanja : Rp%.0f\n", total_biaya);
    printf("===================================================================\n");
}
int tambah_ke_keranjang(const Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int *jumlah_keranjang, const char kode_menu[], int porsi) {
    if (daftar_menu == NULL || keranjang == NULL || jumlah_keranjang == NULL || kode_menu == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    if (porsi <= 0) {
        printf("Jumlah porsi harus lebih dari 0.\n");
        return 0;
    }

    if (jumlah_menu <= 0) {
        printf("Menu masih kosong.\n");
        return 0;
    }

    int i = 0;
    char kode_menu_hkapital[MAX_STRING_KODE_MENU];
    while (kode_menu[i] != '\0' && i < MAX_STRING_KODE_MENU - 1) {
        kode_menu_hkapital[i] = toupper(kode_menu[i]);
        i++;
    }

    kode_menu_hkapital[i] = '\0';

    int indeks_menu = -1;
    for (int i = 0; i < jumlah_menu; i++) {
        if (strcmp(daftar_menu[i].kode_menu, kode_menu_hkapital) == 0) {
            indeks_menu = i;
            break;
        }
    }

    if (indeks_menu == -1 || strlen(kode_menu) >= MAX_STRING_KODE_MENU) {
        printf("Menu dengan kode '%s' tidak ditemukan.\n", kode_menu);
        return 0;
    }

    int indeks_keranjang = -1;
    for (int i = 0; i < *jumlah_keranjang; i++) {
        if (strcmp(keranjang[i].kode_menu, kode_menu_hkapital) == 0) {
            indeks_keranjang = i;
            break;
        }
    }

    int porsi_total_diminta = porsi;
    if (indeks_keranjang != -1) {
        porsi_total_diminta += keranjang[indeks_keranjang].jumlah_porsi;
    }

    if (porsi_total_diminta > daftar_menu[indeks_menu].stok) {
        printf("Stok tidak cukup. Sisa stok '%s': %d porsi.\n",
                daftar_menu[indeks_menu].nama_menu, 
                daftar_menu[indeks_menu].stok);
        return 0;
    }

    if (indeks_keranjang != -1) {
        keranjang[indeks_keranjang].jumlah_porsi += porsi;
        keranjang[indeks_keranjang].subtotal = keranjang[indeks_keranjang].jumlah_porsi * daftar_menu[indeks_menu].harga;
    }

    else {
        int pos = *jumlah_keranjang;
        strcpy(keranjang[pos].kode_menu, daftar_menu[indeks_menu].kode_menu);
        strcpy(keranjang[pos].nama_menu, daftar_menu[indeks_menu].nama_menu);
        keranjang[pos].jumlah_porsi = porsi;
        keranjang[pos].subtotal = porsi * daftar_menu[indeks_menu].harga;

        (*jumlah_keranjang)++;
    }
    
    printf("Berhasil menambahkan %d porsi '%s'.\n", porsi, daftar_menu[indeks_menu].nama_menu);

    return 1;
}
int ada_di_keranjang(const DetailPesanan keranjang[], int jumlah_keranjang, const char kode[]) {
    int i = 0;
    char kode_hkapital[MAX_STRING_KODE_MENU];
    while (kode[i] != '\0' && i < MAX_STRING_KODE_MENU - 1) {
        kode_hkapital[i] = kode[i];
        i++;
    }
    
    for (int i = 0; i < jumlah_keranjang; i++) {
        if ((strcmp(keranjang[i].kode_menu, kode_hkapital)) == 0) {
            return 1;
        }
    }

    return 0;
}
int proses_pembayaran(Menu daftar_menu[], int jumlah_menu, DetailPesanan keranjang[], int jumlah_keranjang, Transaksi *t, int *total_riwayat_transaksi) {
    if (daftar_menu == NULL || keranjang == NULL || t == NULL || total_riwayat_transaksi == NULL) {
        printf("Pointer NULL.\n");
        return 0;
    }

    if (jumlah_keranjang <= 0) {
        printf("Keranjang masih kosong.\n");
        return 0;
    }

    if (*total_riwayat_transaksi >= MAX_TRANSAKSI) {
        printf("Kapasitas riwayat transaksi sudah penuh (%d).\n", MAX_TRANSAKSI);
        return 0;
    }

    tampilkan_keranjang(keranjang, jumlah_keranjang);
    double total_tagihan = hitung_total_rekursif(keranjang, jumlah_keranjang);

    t->jumlah_item = jumlah_keranjang;
    for (int i = 0; i < jumlah_keranjang; i++) {
        t->items[i] = keranjang[i];
    }
    t->total_bayar = total_tagihan;
    t->uang_dibayar = 0.0;
    t->uang_kembali = 0.0;
    t->status = BELUM_LUNAS;

    printf("\nMasukkan nama pelanggan: ");
    if (!baca_string(t->nama_pelanggan, MAX_STRING_TEKS)) {
        printf("Input nama pelanggan tidak valid.\n");
        t->status = BATAL;
        return 0;
    }

    double bayar = 0.0;
    do {
        printf("Total Tagihan : Rp%.0f\n", t->total_bayar);
        printf("Masukkan uang tunai (0 untuk batal): Rp");
        
        if (scanf("%lf", &bayar) != 1) {
            printf("Input harus berupa angka.\n");
            bersihkan_input();
            bayar = -1.0;
            continue;
        }
        bersihkan_input();

        if (bayar == 0) {
            printf("Pembayaran dibatalkan.\n");
            t->status = BATAL;
            return 0;
        }

        if (bayar < t->total_bayar) {
            printf("Uang tunai kurang Rp%.0f!\n\n",
                   t->total_bayar - bayar);
        }
    } while (bayar < t->total_bayar);

    t->uang_dibayar = bayar;
    t->uang_kembali = bayar - t->total_bayar;
    t->status = LUNAS;

    buat_id_transaksi(*total_riwayat_transaksi, t->id_transaksi);
    (*total_riwayat_transaksi)++;
    
    for (int i = 0; i < jumlah_keranjang; i++) {
        int indeks_menu = cari_menu_kode(daftar_menu, jumlah_menu, keranjang[i].kode_menu);
        if (indeks_menu != -1) {
            daftar_menu[indeks_menu].stok -= keranjang[i].jumlah_porsi;
        }
    }

    printf("\n");
    printf("===================================================\n");
    printf("              PEMBAYARAN BERHASIL                  \n");
    printf("===================================================\n");
    printf(" ID Transaksi : %s\n", t->id_transaksi);
    printf(" Pelanggan    : %s\n", t->nama_pelanggan);
    printf(" Total Bayar  : Rp%.0f\n", t->total_bayar);
    printf(" Uang Tunai   : Rp%.0f\n", t->uang_dibayar);
    printf(" Kembalian    : Rp%.0f\n", t->uang_kembali);
    printf("===================================================\n");

    return 1;
}

/* Fungsi menghitung total yang harus dibayar secara rekursif */
double hitung_total_rekursif(const DetailPesanan keranjang[], int jumlah_item) {
    if (keranjang == NULL || jumlah_item <= 0) {
        return 0;
    }

    return (keranjang[jumlah_item - 1].subtotal + hitung_total_rekursif(keranjang, jumlah_item - 1));
}

/* Fungsi untuk mengurutkan dan mencari */
void urutkan_menu_harga(Menu daftar_menu[], int jumlah_menu, int mode_urut) {
    if (daftar_menu == NULL) {
        printf("Pointer NULL.\n");
        return;
    }

    if (jumlah_menu <= 1) {
        return;
    }

    if (mode_urut != 1 && mode_urut != 2) {
        printf("Mode pengurutan tidak valid.\n");
        return;
    }

    for (int i = 0; i < jumlah_menu - 1; i++) {
        for (int j = 0; j < jumlah_menu - 1 - i; j++) {
            int perlu_tukar = 0;

            if (mode_urut == 1) {
                if (daftar_menu[j].harga > daftar_menu[j + 1].harga) {
                    perlu_tukar = 1;
                }
            }

            else if (mode_urut == 2) {
                if (daftar_menu[j].harga < daftar_menu[j + 1].harga) {
                    perlu_tukar = 1;
                }
            }

            if (perlu_tukar) {
                Menu temp = daftar_menu[j];
                daftar_menu[j] = daftar_menu[j + 1];
                daftar_menu[j + 1] = temp;
            }
        }
    }

    if (mode_urut == 1) {
        printf("Menu berhasil diurutkan dari harga termurah -> termahal.\n");
    } else {
        printf("Menu berhasil diurutkan dari harga termahal -> termurah.\n");
    }
}
int cari_menu_kode(const Menu daftar_menu[], int jumlah_menu, const char kode_target[]) {
    if (daftar_menu == NULL || kode_target == NULL || jumlah_menu <= 0) {
        printf("Pointer NULL atau jumlah menu tidak valid.\n");
        return -1; 
    }

    if (strlen(kode_target) >= MAX_STRING_KODE_MENU) {
        return -1;
    }
    
    int i = 0;
    char kode_hkapital[MAX_STRING_KODE_MENU];
    while (kode_target[i] != '\0') {
        kode_hkapital[i] = toupper(kode_target[i]);
        i++;
    }

    kode_hkapital[i] = '\0';

    int indeks = 0;
    for(indeks; indeks < jumlah_menu; indeks++) {
        if ((strcmp(daftar_menu[indeks].kode_menu, kode_hkapital)) == 0)  {
            return indeks;
        }
    }

    return -1;
}
int cari_menu_nama(const Menu daftar_menu[], int jumlah_menu, const char nama_target[]) {
    if (daftar_menu == NULL || nama_target == NULL || jumlah_menu <= 0) {
        printf("Pointer NULL atau jumlah menu tidak valid.\n");
        return -1;
    }
    
    if (strlen(nama_target) >= MAX_STRING_TEKS) {
        return -1;
    }

    int i = 0;
    char nama_hkecil[MAX_STRING_TEKS];
    while (nama_target[i] != '\0') {
        nama_hkecil[i] = tolower(nama_target[i]);
        i++;
    }

    nama_hkecil[i] = '\0';

    int j = 0;
    int indeks = 0;
    char menu_hkecil[MAX_STRING_TEKS];

    for (indeks; indeks < jumlah_menu; indeks++) {
        
        while (daftar_menu[indeks].nama_menu[j] != '\0' && j < MAX_STRING_TEKS - 1) {
            menu_hkecil[j] = tolower(daftar_menu[indeks].nama_menu[j]);
            j++;
        }

        menu_hkecil[j] = '\0';
        
        if (strstr(menu_hkecil, nama_hkecil) != NULL) {
            return indeks;
        }
    }

    return -1;
}

/* Fungsi helper */
void bersihkan_input(void) {
    int input;

    while ((input = getchar()) != '\n' && input != EOF) {
        // CLEAR
    }
}
int baca_string(char teks[], int kapasitas) {
    if (teks == NULL || kapasitas <= 0) {
        return 0;
    }

    if (fgets(teks, kapasitas, stdin) == NULL) {
        return 0;
    }

    size_t posisi_baris_baru = strcspn(teks, "\n");

    if (teks[posisi_baris_baru] == '\n') {
        teks[posisi_baris_baru] = '\0';
    } else {
        bersihkan_input();
    }

    return 1;
}
int baca_angka(int *input) {
    int hasil = scanf("%d", input);
    bersihkan_input();
    return hasil; 
}
const char *buat_teks_kategori(KategoriMenu kat) {
    switch(kat) {
        case MAKANAN: return "Makanan"; 
        case MINUMAN: return "Minuman"; 
        case LAUK: return "Lauk"; 
        default: return "Lainnya"; 
    }
}
const char *buat_teks_status(StatusTransaksi stat) {
    switch(stat) {
        case LUNAS: return "Lunas";
        case BELUM_LUNAS: return "Belum lunas";
        case BATAL: return "Dibatalkan";
        default: return "N/A";
    }
}
int hitung_riwayat_transaksi(void) {
    FILE *fp = fopen("data/transaksi.csv", "r");

    if (fp == NULL) {
        printf("File 'transaksi.csv' tidak ada atau tidak bisa dibaca.\n");
        return 0;
    }

    char baris[200];
    int jumlah = 0;
    while ((fgets(baris, sizeof(baris), fp)) != NULL) {
        if (baris[0] != '\0' && baris[0] != '\r') {
            jumlah++;
        }
    }

    return jumlah;
}
void buat_id_transaksi(int total_riwayat_transaksi, char id_output[]) {
    if (id_output == NULL) {
        return;
    }

    int nomor_selanjutnya = total_riwayat_transaksi + 1;

    snprintf(id_output, MAX_STRING_KODE_TRANSAKSI, "T-%03d", nomor_selanjutnya);
}
