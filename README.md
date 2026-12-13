# Tubes-STD
## Skyrim Console RPG

Tugas Besar Struktur Data · Kelompok DS-49-02 · S1 Data Science, Telkom University (2026/2027)
Aplikasi console C++ yang mereplikasi mekanik inti The Elder Scrolls V: Skyrim: inventory berkategori, jelajah dengan pertarungan turn-based, Alchemy, Forge (Smithing), dan Perk Tree. Semua struktur data (Singly Linked List, Multi Linked List, Binary Search Tree, Binary Tree) beserta operasi primitifnya ditulis sendiri, tanpa container STL.
> Proyek akademik, tidak berafiliasi dengan Bethesda Softworks. Nama item, musuh, dan perk diambil dari Skyrim; semua angka (HP, damage, XP, kekuatan potion) adalah parameter desain kelompok.

## Fitur menu


1. Search (Jelajah) :	Pilih musuh berdasarkan nomor (hanya musuh yang rentang levelnya memuat Level Pemain), bertarung turn-based dengan aksi Serang / Pakai Potion / Kabur, lalu terima drop pasti. Ada juga Istirahat di Camp untuk memulihkan HP penuh.
2. Inventory :	Lihat item per kategori, cari item, pasang senjata, pakai potion, dan lihat katalog item dunia (BST inorder, urut abjad).
3. Alchemy :	Racik 2–3 bahan berbeda menjadi potion berdasarkan efek yang dimiliki minimal dua bahan.
4. Forge (Smithing) :	Tempa senjata dari resep. Setiap resep diberi status SIAP, PERK TERKUNCI, atau BAHAN KURANG.
5. Perk Tree :	Buka perk dengan Perk Point untuk memperkuat potion atau membuka resep baru.
6. Skip ke Level 5 (Mode Presentasi) :	Jalan pintas untuk demo fitur tingkat atas (lihat bagian Mode Presentasi).
7. Keluar	Mengakhiri program.

Struktur Data
1. SLL `ListItem`	Linier	Daftar item di setiap kategori Inventory
2. SLL `ListBahan`	Linier	Bahan pilihan Alchemy (maks. 3), sekaligus list anak pada Resep dan Musuh
3. MLL Inventory (`ListKategori` → `ListItem`)	Nonlinier	4 kategori: Weapons, Potions, Ingredients, Misc
4. MLL Resep (`ListResep` → `ListBahan`)	Nonlinier	5 resep Forge beserta bahannya
5. MLL Musuh (`ListMusuh` → `ListBahan`)	Nonlinier	8 musuh beserta drop pasti
6. BST (`NodeBST`, kunci `namaItem`)	Nonlinier	Katalog 17 item; disisipkan urutan median sehingga tinggi pohon 5
7. Binary Tree (`NodePerk`)	Nonlinier	Perk tree: root dummy, cabang Alchemy (left) dan Smithing (right)

Program berisi 59 subprogram: 42 primitif ADT dan 17 operasi mekanik. Library yang dipakai hanya `<iostream>` dan `<string>`.

## Struktur File
```
tubesSTD/
├── skyrim.h       konstanta, record (infotype), node, list, dan prototipe
├── skyrim.cpp     implementasi primitif ADT dan operasi tiap mekanik
├── main.cpp       data awal, loop menu, dan alur combat
```

## Cara Menjalankan

Butuh compiler yang mendukung C++11 (GCC atau MinGW).
Code::Blocks: buka `tubesSTD.cbp`, lalu pilih Build and run (F9).
Terminal:
```bash
g++ -std=c++11 -Wall -o skyrim main.cpp skyrim.cpp
./skyrim          # Windows: skyrim.exe
```

## Cara Bermain

1. Pemain mulai dari Level 1: HP 100, serangan 10, Perk Point 0, Alchemy Lv.1, Smithing Lv.1, tanpa senjata, dan inventory kosong.
2. Search: kalahkan musuh untuk mendapatkan bahan. Di awal, Skeever, Mudcrab, dan Bandit bisa dilawan.
3. Alchemy / Forge: olah bahan menjadi potion atau senjata. Setiap crafting yang berhasil memberi 50 XP pada skill terkait.
4. Naik level: setiap 100 XP, level skill naik, Perk Point bertambah 1, dan HP maksimum bertambah 10.
5. Perk Tree: buka perk untuk memperkuat potion atau membuka resep senjata tingkat lanjut.
6. Equip: pasang senjata hasil Forge lewat Inventory, lalu kembali ke Search dengan serangan lebih besar.
7. Level Pemain dihitung dari `Level Alchemy + Level Smithing − 1` dan menentukan musuh mana yang bisa dilawan.

Resep pertama yang bisa dibuat adalah Iron Dagger (Iron Ingot 1 + Leather Strip 1). Iron Ingot didapat dari Mudcrab atau Bandit, sedangkan Leather Strip dari Skeever atau Frostbite Spider.

## Mode Presentasi (Menu 6)
 

Menu ini menyiapkan kondisi untuk mendemokan fitur tingkat atas tanpa bermain dari awal:
- Alchemy dan Smithing langsung naik ke Lv.5 (HP 180/180, Level Pemain 9).
- Enam perk dibuka otomatis (Alchemist, Physician, Benefactor, Steel, Elven, Advanced Armors), dengan sisa 2 Perk Point.
- Inventory ditambah item demo: 1 Steel Sword; masing-masing 5 Iron Ingot, Steel Ingot, Moonstone, dan Leather Strip; masing-masing 3 - Blue Mountain Flower, Wheat, Imp Stool, Swamp Fungal Pod, dan Giant's Toe.

Hal yang perlu diperhatikan:

- Setelah mode ini aktif, semua perk sudah terbuka. Demokan penolakan perk (induk terkunci, level kurang) dan status PERK TERKUNCI di Forge sebelum memilih menu 6.
- Pada Level Pemain 9, Skeever (1–2), Mudcrab (1–3), dan Sabre Cat (3–8) tidak bisa dilawan lagi.
- Item demo tidak berasal dari drop, jadi mode ini melewati aturan drop normal.
- Menu 6 bisa dipilih lebih dari sekali; setiap kali dipilih, item demo bertambah lagi.

## Aturan Permainan

Aturan	Nilai

XP per crafting berhasil	:  50 (Alchemy dan Forge)

Ambang naik level skill      :     	100 XP

Efek naik level	      :      Perk Point +1, HP maksimum +10, HP +10

Serangan pemain	       :     10 + damage senjata terpasang

Kekuatan potion	       :     30 + (jumlah efek − 1) × 15

Bonus perk Alchemy	    :    Alchemist ×1,5; Physician +25 (potion dengan Restore/Fortify Health); Benefactor ×1,25

Drop musuh	           :     Pasti; setiap musuh menjatuhkan 1 bahan Forge ×1 dan 1 ingredient ×1

Kalah bertarung	       :     Kembali ke camp dengan HP penuh; item, XP, dan perk tetap

Aturan lain:
 
- Potion pemulih ditolak saat HP penuh. Potion yang efeknya hanya racun atau Paralysis hanya bisa dipakai saat bertarung.
- Alchemy yang tidak menemukan efek yang sama dianggap gagal, dan tidak ada bahan yang terpakai.
- Forge memeriksa syarat perk dan seluruh stok bahan sebelum bahan dikurangi.
- Tidak ada batas berat inventory dan tidak ada unsur acak: input yang sama selalu menghasilkan output yang sama.
 
## Data Awal
 
**Musuh**
 
| No | Musuh | HP | ATK | Level | Drop pasti |
| --- | --- | --- | --- | --- | --- |
| 1 | Skeever | 28 | 5 | 1–2 | Leather Strip, Charred Skeever Hide |
| 2 | Mudcrab | 34 | 6 | 1–3 | Iron Ingot, Blue Mountain Flower |
| 3 | Bandit | 52 | 9 | 1–99 | Iron Ingot, Wheat |
| 4 | Frostbite Spider | 72 | 13 | 2–99 | Leather Strip, Swamp Fungal Pod |
| 5 | Bandit Thug | 88 | 16 | 2–99 | Steel Ingot, Imp Stool |
| 6 | Sabre Cat | 105 | 19 | 3–8 | Moonstone, Sabre Cat Tooth |
| 7 | Giant | 145 | 24 | 4–99 | Moonstone, Giant's Toe |
| 8 | Dwemer Sphere | 165 | 27 | 5–99 | Steel Ingot, Rock Warbler Egg |
 
**Resep Forge**
 
| ID | Senjata | DMG | Syarat perk | Bahan |
| --- | --- | --- | --- | --- |
| 1 | Iron Dagger | 8 | Smithing (terbuka sejak awal) | Iron Ingot 1, Leather Strip 1 |
| 2 | Iron Sword | 14 | Smithing (terbuka sejak awal) | Iron Ingot 2, Leather Strip 1 |
| 3 | Steel Sword | 22 | Steel | Steel Ingot 2, Iron Ingot 1, Leather Strip 1 |
| 4 | Elven Sword | 32 | Elven | Moonstone 2, Iron Ingot 1, Leather Strip 1 |
| 5 | Glass Sword | 44 | Advanced Armors | Moonstone 3, Steel Ingot 2, Leather Strip 2 |
 
**Perk Tree**
 
```
[0] Perk Tree (root, terbuka)
├── [1] Alchemy (terbuka)
│   └── [2] Alchemist (Lv.2)   potion ×1,5
│       └── [3] Physician (Lv.3)   +25 untuk potion pemulih
│           └── [4] Benefactor (Lv.4)   potion ×1,25
└── [5] Smithing (terbuka)   resep Iron Dagger, Iron Sword
    └── [6] Steel (Lv.2)   resep Steel Sword
        └── [7] Elven (Lv.3)   resep Elven Sword
            └── [8] Advanced Armors (Lv.4)   resep Glass Sword
```
 
Syarat Lv. mengacu pada level skill cabangnya. Perk baru bisa dibuka jika induknya sudah terbuka, level skill cukup, dan Perk Point tersedia.
 
## Batasan yang Diketahui
 
- Semua menu hanya menerima angka. Mengetik huruf membuat menu berulang tanpa henti, sehingga program harus ditutup paksa.
- Menu Cari Item hanya membaca satu kata. Item bernama dua kata atau lebih (mis. `Iron Dagger`) tidak bisa dicari, dan sisa katanya ikut terbaca sebagai input menu berikutnya.
- Data hanya tersimpan di memori; progres hilang saat program ditutup.



