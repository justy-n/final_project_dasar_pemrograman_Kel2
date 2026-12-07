# include <stdio.h>
# include <enums_structs.h>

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
void tampilkan_menu(const Menu daftar_menu[], int jumlah_menu) {
    if (daftar_menu == NULL || jumlah_menu <= 0) {
        printf("Pointer atau jumlah menu tidak valid.\n");
        return 0;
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
            daftar_menu[i].kategori,
            daftar_menu[i].harga,
            daftar_menu[i].stok
        );
    }

    printf("-------------------------------------------------------------------\n");
    printf("Total Menu Tersedia: %d Item\n", jumlah_menu);
    printf("===================================================================\n");

    return 1;
}
void tampilkan_keranjang(const DetailPesanan keranjang[], int jumlah_keranjang) {
    if (keranjang == NULL || jumlah_keranjang <= 0) {
        printf("Pointer atau jumlah keranjang tidak valid.\n");
        return 0;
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
        printf("Parameter tidak valid.\n");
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

    int idx_menu = -1;
    for (int i = 0; i < jumlah_menu; i++) {
        if (strcmp(daftar_menu[i].kode_menu, kode_menu) == 0) {
            idx_menu = i;
            break;
        }
    }

    if (idx_menu == -1) {
        printf("Menu tidak ditemukan.\n", kode_menu);
        return 0;
    }

    int idx_keranjang = -1;
    for (int i = 0; i < *jumlah_keranjang; i++) {
        if (strcmp(keranjang[i].kode_menu, kode_menu) == 0) {
            idx_keranjang = i;
            break;
        }
    }

    int porsi_total_diminta = porsi;
    if (idx_keranjang != -1) {
        porsi_total_diminta += keranjang[idx_keranjang].jumlah_porsi;
    }

    if (porsi_total_diminta > daftar_menu[idx_menu].stok) {
        printf("Stok tidak cukup! Sisa stok '%s': %d porsi.\n",
                daftar_menu[idx_menu].nama_menu, 
                daftar_menu[idx_menu].stok);
        return 0;
    }

    if (idx_keranjang != -1) {
        keranjang[idx_keranjang].jumlah_porsi += porsi;
        keranjang[idx_keranjang].subtotal = keranjang[idx_keranjang].jumlah_porsi * daftar_menu[idx_menu].harga;
    }

    else {
        int pos = *jumlah_keranjang;
        strcpy(keranjang[pos].kode_menu, daftar_menu[idx_menu].kode_menu);
        strcpy(keranjang[pos].nama_menu, daftar_menu[idx_menu].nama_menu);
        keranjang[pos].jumlah_porsi = porsi;
        keranjang[pos].subtotal = porsi * daftar_menu[idx_menu].harga;

        (*jumlah_keranjang)++;
    }
    
    printf("Berhasil menambahkan %d porsi '%s'.\n", porsi, daftar_menu[idx_menu].nama_menu);

    return 1;
}