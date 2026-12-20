ID 848 — Data dan kode eksperimen
================================
Berkas:
- simulasi_overflow.cpp: enumerasi 2–12 & 16 bit untuk penjumlahan dan pengurangan,
  serta validasi model penjumlah penuh gerbang Boolean.
- distribusi_operand.py: peluang berbobot eksak, dengan pemeriksaan langsung 4 dan 8 bit.
- hasil_mentah.txt: keluaran asli C++ (baris enum dan gate dengan skema berbeda).
- hasil_enumerasi_bersih.csv: rekaman enum saja.
- hasil_validasi_gerbang.csv: rekaman gate saja.
- hasil_distribusi.csv: hasil Python.
Replikasi pada Linux dengan GCC dan Python 3:
  g++ -O3 -std=c++17 simulasi_overflow.cpp -o simulasi_overflow
  ./simulasi_overflow > hasil_mentah.txt
  python distribusi_operand.py > hasil_distribusi.csv
Lingkungan pengujian: Debian 13 x86-64; Intel Xeon Platinum 8573C;
GCC 14.2.0; Python 3.12.16. Waktu bergantung pada mesin.
Model gerbang 16-bit menggunakan kasus batas terstruktur, bukan seluruh pasangan.
