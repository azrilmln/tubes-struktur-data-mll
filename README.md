# Aplikasi Data Bimbingan Tugas Akhir

Tugas Besar Struktur Data Tahap 2 (Final) Kelompok 10, Program Studi Teknologi Informasi,
Telkom University Surabaya, 2026.

- Dini Alimatuzahra (108092500052)
- Amanda Aisyah Zazqia Arifin (108092530004)
- Azril Maulana (108092500017)

Dosen pengampu: Yohanes Setiawan, S.Si., M.Kom.
Mata kuliah: Struktur Data (CBK2BAB2-SS1IT-08-REG02)

## Konsep

Aplikasi konsol C++ untuk mengelola relasi bimbingan tugas akhir antara dosen dan mahasiswa
(relasi many-to-many) menggunakan Multi Linked List (MLL) Model 1:

- `ListParent` berbasis Doubly Linked List menyimpan data dosen (`first`, `last`, `prev`, `next`).
- `ListChild` berbasis Single Linked List pada setiap dosen menyimpan mahasiswa bimbingannya
  lewat pointer `child`.
- Satu mahasiswa dibimbing minimal 1 dan maksimal 2 dosen, dan satu dosen membimbing
  maksimal 5 mahasiswa. Kedua kuota ini ditegakkan oleh fungsi `searchDosen`,
  `isMahasiswaInDosen`, `hitungJumlahPembimbing`, dan `hitungJumlahMahasiswa` pada `mll.cpp`.

Menu utama: tambah dosen, tambah mahasiswa dan relasi, hapus dosen, hapus mahasiswa,
tampilkan semua data, cari mahasiswa per NIP, cari dosen per NIM, dan rekap beban bimbingan.

## Cara menjalankan

Sumber program berada di folder `Tubes Strukdat Dosen Pembimbing/Tubes Strukdat Dosen Pembimbing/`
(`main.cpp`, `mll.cpp`, `mll.h`, dan berkas proyek Code::Blocks `.cbp`).

Lewat Code::Blocks: buka berkas `.cbp`, lalu Build and Run.

Lewat g++ langsung:

```bash
g++ -std=c++17 -Wall -o app main.cpp mll.cpp
./app
```

## Isi repo

- `Laporan_Tubes_Tahap_2_Final_Kelompok_10_Revisi.docx` — laporan akhir Tahap 2 (final) revisi.
- `Laporan_Tubes_Tahap_2_Final_Kelompok_10_Revisi.pdf` — versi PDF dari laporan revisi.
- `assets_laporan/` — gambar laporan (diagram MLL, flowchart, tangkapan layar terminal).
- Folder proyek Code::Blocks berisi kode sumber C++.

Kode sumber lengkap juga dicantumkan pada lampiran laporan akhir.
