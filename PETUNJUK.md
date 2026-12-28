# Colin McRae Rally 2.0 untuk S60v3 (E72, E63) – v1.0

Port native: program gamenya diterjemahkan ke kode ARM, bukan emulator.

## Pasang
1. Pasang `dist/ColinMcRaeRally2_S60v3.sisx`.
2. Di kartu memori buat folder `Data\rally`.
3. Salin `CMR2.cdz` (205 MB, dibuat dari disc sendiri dengan `tools/cdz/pack.py`, lihat README) ke `E:\Data\rally\`. File `(Track 1).bin` yang asli juga bisa, tapi 2x lebih besar. Cukup salah satu.
4. Buka **Colin McRae 2.0** → PLAY GAME.

## Tombol
| Tombol HP | Tombol PS1 | Di balapan |
|---|---|---|
| Panah kiri / kanan | D-pad | setir |
| OK, S atau 5 | X | gas, pilih menu |
| A | Kotak | rem / mundur |
| D | Bulat | |
| E | Segitiga | kembali di menu |
| W / R / Q / T | L1 / R1 / L2 / R2 | |
| Soft key kiri | Start | pause, lewati film |
| Spasi | – | simpan / muat state |
| Tombol panggil | – | FPS |

Fungsi tombol di balapan bisa dilihat dan diganti di menu "controller" milik game; tombol HP diganti di Key Settings.

## Launcher
- **Frame Skip** AUTO: kecepatan lomba tetap benar walau HP terlambat menggambar.
- **Dithering** OFF: lebih cepat. ON: warna lebih halus.
- **3D Reso** AUTO: 320x240, turun sendiri kalau HP tidak kuat. Bisa dikunci ke 320, 256 atau 192. Tulisan dan speedometer selalu digambar di 320x240, jadi tetap tajam.
- **Detail** LIGHT (awal): lebih ringan, supaya bisa mendekati 30 fps di 320x240. Pemandangan paling jauh tidak digambar (jaraknya sama dengan mode 2 pemain di PS1), bodi mobil tidak memantulkan langit, cahaya dan awan sedikit disederhanakan. FULL: gambar lengkap seperti PS1. Mobil, fisika, dan waktu lomba sama di keduanya.
- **Vibration**: getar mengikuti jalan dan benturan. Tidak jalan saat charger terpasang atau getar di profil HP mati. Di dalam game: pause → controller → vibration juga harus "on".

## Simpanan
Kartu memori ada di `Data\rally\card`, state di `Data\rally\states`. State hanya cocok dengan versi program yang membuatnya; simpanan kartu memori tetap bisa dipakai.

## Kalau ada masalah
Kirim `Data\rally\log.txt` (dan `crash.txt` kalau ada).
