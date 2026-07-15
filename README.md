# Pemilu Digital - Sistem E-Voting Ketua OSIS

Aplikasi desktop untuk sistem pemungutan suara (e-voting) pemilihan Ketua OSIS, dibangun menggunakan **Qt 6 (C++)**.

## Fitur

- Registrasi & login dengan tiga role: **Admin**, **Pengawas**, dan **Pemilih**
- Admin: kelola data kandidat, kelola & approve akun pengguna
- Pengawas: pantau jalannya voting dan catat laporan pengawasan
- Pemilih: memberikan suara untuk kandidat pilihan
- Data pemilu, kandidat, dan hasil voting tersimpan otomatis

## Struktur Proyek

```
├── main.cpp                  # Entry point aplikasi
├── loginwindow.*               # Halaman login
├── registerwindow.*             # Halaman registrasi akun
├── rolewindow.*                  # Pemilihan role (Admin/Pengawas/Pemilih)
├── adminwindow.*                  # Dashboard admin
├── pengawaswindow.*                # Dashboard pengawas
├── votewindow.*                     # Halaman pemberian suara
├── logoutwindow.*                    # Halaman logout
├── Data/                               # Data contoh: kandidat, users, voting, dsb.
└── window.pro                          # File proyek Qt
```

## Cara Menjalankan

1. Clone repository ini:
   ```bash
   git clone <URL_REPO_INI>
   cd window
   ```

2. Buka file `window.pro` menggunakan **Qt Creator**

3. Pastikan Qt Kit yang terpasang mendukung modul `core`, `gui`, dan `widgets`

4. Klik **Build** lalu **Run** (atau tekan `Ctrl+R`)

5. **Penting**: setelah build pertama kali, copy folder `Data/` (ada di root repo ini) ke folder tempat file `.exe` hasil build berada (biasanya `build-xxx/debug/` atau `build-xxx/release/`). Aplikasi membaca/menulis data dari folder tempat `.exe` dijalankan, jadi tanpa langkah ini aplikasi akan jalan dengan data kosong.

## Catatan

- Folder hasil build (`build/`) tidak disertakan dalam repository ini — silakan compile ulang lewat Qt Creator
- Data pada folder `Data/` merupakan data contoh/dummy untuk keperluan demonstrasi dan pengujian, bukan data siswa asli

## Teknologi

- C++11
- Qt 6 (Widgets)
- qmake
