# SISTEM PEMESANAN WARTEG

Program ini memungkinkan pengguna berinteraksi dengan sebuah sistem pemesanan 
dalam sebuah warteg. Pengguna berinteraksi dengan sistem melalui terminal 
untuk melihat menu yang tersedia, mencari makanan dan/atau minuman yang 
diinginkan, melihat dan mengelola daftar makanan yang akan dipesan, 
melakukan pemesanan dan pembayaran, serta menerima ringkasan/nota hasil 
pembayaran.

# FITUR
- Menggunakan _file_ CSV sebagai medium penyimpanan utama entitas data menu, transaksi, dan detail pesanan.
- Menampilkan semua _item_ makanan dan minuman yang tersedia dalam menu.
- Menampilkan semua _item_ makanan dan minuman yang akan dipesan dalam sebuah keranjang.
- Menampilkan _item_ makanan dan minuman secara urut berdasarkan harga, dengan opsi secara _ascending_ atau _descending_.
- Menampilkan _item_ makanan atau minuman secara eksak berdasarkan _input_ kode menu.
- Menampilkan _item_ makanan dan/atau minuman secara parsial berdasarkan _input_ nama menu.
- Menampilkan ringkasan pemesanan dengan subtotal per _item_ dan total harga secara keseluruhan.
- Mensimulasikan pembayaran pemesanan menggunakan uang tunai dengan penghitungan uang kembali secara otomatis.
- Menyimpan hasil transaksi/nota pembayaran dalam _file_ nota_pembayaran.txt.
- Menyimpan riwayat transaksi dalam _file_ transaksi.csv.
- Menyimpan detail pemesanan dalam _file_ detail_pesanan.csv.
- Memperbarui stok makanan dan minuman yang sudah dibeli secara otomatis dalam _file_ menu.csv.

# CARA MENJALANKAN
- Pastikan lingkungan MSYS2 (atau cukup GCC dan GDB) sudah terinstal.
- Buka terminal dan arahkan ke folder proyek.
- Kompilasi _file_ program menggunakan perintah _gcc main.c -o main.exe_
- Jalankan program dengan menggunakan perintah _.\main.exe_

# FORMAT DATA 
- Setiap detail makanan dan minum tersimpan sebagai entri dalam menu.csv
- Setiap detail pesanan tersimpan sebagai entri dalam detail_pesanan.csv
- Setiap detail transaksi tersimpan sebagai entri dalam transaksi.csv

# STRUKTUR PROYEK
```
final_project_dasar_pemrograman_Kel2/             
├── data/
│   ├── detail_pesanan.csv
│   ├── menu.csv
│   └── transaksi.csv
├── fungsi.c
├── fungsi.h
├── main.c
└── nota/
    └── nota_pembayaran.txt
```

# INSTRUKSI PENGGUNAAN
- Jalankan program menggunakan terminal.
- Pilih opsi menu menggunakan _input_ angka 0-7.
- Untuk melihat menu secara keseluruhan, gunakan opsi 1.
- Untuk melihat menu secara urut berdasarkan harganya, gunakan opsi 2. Pilih mode urutan sesuai keperluan.
- Untuk mencari _item_ menu, gunakan opsi 3. Pilih mode pencarian sesuai keperluan.
- Untuk melakukan pemesanan, gunakan opsi 4. Masukkan kode menu yang sesuai.
- Untuk melihat keranjang/_item_ menu yang dipesan, gunakan opsi 5.
- Untuk mengosongkan keranjang, gunakan opsi 6.
- Untuk lanjut melakukan pembayaran, gunakan opsi 7. Masukkan jumlah uang yang akan dibayarkan.
- Untuk keluar dari program, gunakan opsi 0.
- Cek folder _nota_ untuk melihat struk bukti pembayaran.

# REQUIREMENTS
- MSYS2 (GCC dan GDB)
- Terminal/Command Prompt

# AUTHORSHIP
- Diaz Azka Raswidya - NIM 2610511021
- Fariz Firmansyah - NIM 2610511016
- Justin Nathanael Irana - NIM 2610511030
