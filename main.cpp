#include "skyrim.h"

int main() {
    Pemain       P;
    ListKategori Inv;
    ListMusuh    LM;
    ListResep    LR;
    adrBST       katalog;
    adrPerk      rootPerk;

    createPemain(P, 100, 10);
    createListKategori(Inv);
    createListMusuh(LM);
    createListResep(LR);
    createTreeBST(katalog);
    createTreePerk(rootPerk);

    Kategori kat;
    kat = {KAT_WEAPONS};     insertLastKategori(Inv, allocateKategori(kat));
    kat = {KAT_POTIONS};     insertLastKategori(Inv, allocateKategori(kat));
    kat = {KAT_INGREDIENTS}; insertLastKategori(Inv, allocateKategori(kat));
    kat = {KAT_MISC};        insertLastKategori(Inv, allocateKategori(kat));

    Item x;
    x = {15, "Iron Sword", KAT_WEAPONS, 9.0, 1, 0, 14, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {3, "Giant's Toe", KAT_INGREDIENTS, 1.0, 1, 0, 0, false,
         {"Damage Stamina", "Fortify Health", "Fortify Carry Weight", "Damage Stamina Regen"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {6, "Sabre Cat Tooth", KAT_INGREDIENTS, 0.1, 1, 0, 0, false,
         {"Restore Stamina", "Fortify Heavy Armor", "Fortify Smithing", "Weakness to Poison"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {2, "Charred Skeever Hide", KAT_INGREDIENTS, 0.5, 1, 0, 0, false,
         {"Restore Stamina", "Cure Disease", "Resist Poison", "Restore Health"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {4, "Imp Stool", KAT_INGREDIENTS, 0.3, 1, 0, 0, false,
         {"Damage Health", "Lingering Damage Health", "Paralysis", "Restore Health"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {11, "Moonstone", KAT_MISC, 1.0, 1, 0, 0, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {16, "Steel Sword", KAT_WEAPONS, 10.0, 1, 0, 22, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {1, "Blue Mountain Flower", KAT_INGREDIENTS, 0.1, 1, 0, 0, false,
         {"Restore Health", "Fortify Conjuration", "Fortify Health", "Damage Magicka Regen"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {17, "Elven Sword", KAT_WEAPONS, 13.0, 1, 0, 32, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {18, "Glass Sword", KAT_WEAPONS, 14.0, 1, 0, 44, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {14, "Iron Dagger", KAT_WEAPONS, 2.0, 1, 0, 8, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {10, "Leather Strip", KAT_MISC, 0.1, 1, 0, 0, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {5, "Rock Warbler Egg", KAT_INGREDIENTS, 0.5, 1, 0, 0, false,
         {"Restore Health", "Fortify One-Handed", "Damage Stamina", "Weakness to Magic"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {12, "Steel Ingot", KAT_MISC, 1.0, 1, 0, 0, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {7, "Swamp Fungal Pod", KAT_INGREDIENTS, 0.25, 1, 0, 0, false,
         {"Resist Shock", "Lingering Damage Magicka", "Paralysis", "Restore Health"}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {9, "Iron Ingot", KAT_MISC, 1.0, 1, 0, 0, false, {"", "", "", ""}};
    insertNodeBST(katalog, createNodeBST(x));
    x = {8, "Wheat", KAT_INGREDIENTS, 0.1, 1, 0, 0, false,
         {"Restore Health", "Fortify Health", "Damage Stamina Regen", "Lingering Damage Magicka"}};
    insertNodeBST(katalog, createNodeBST(x));

    Perk pk;
    pk = {0, "Perk Tree", "-", 0, true};
    rootPerk = createNodePerk(pk);

    pk = {1, "Alchemy", CABANG_ALCHEMY, 1, true};      adrPerk pAlchemy    = createNodePerk(pk);
    pk = {2, "Alchemist", CABANG_ALCHEMY, 2, false};   adrPerk pAlchemist  = createNodePerk(pk);
    pk = {3, "Physician", CABANG_ALCHEMY, 3, false};   adrPerk pPhysician  = createNodePerk(pk);
    pk = {4, "Benefactor", CABANG_ALCHEMY, 4, false};  adrPerk pBenefactor = createNodePerk(pk);
    insertChildPerk(rootPerk, pAlchemy);
    insertChildPerk(pAlchemy, pAlchemist);
    insertChildPerk(pAlchemist, pPhysician);
    insertChildPerk(pPhysician, pBenefactor);

    pk = {5, "Smithing", CABANG_SMITHING, 1, true};          adrPerk pSmithing = createNodePerk(pk);
    pk = {6, "Steel", CABANG_SMITHING, 2, false};            adrPerk pSteel    = createNodePerk(pk);
    pk = {7, "Elven", CABANG_SMITHING, 3, false};            adrPerk pElven    = createNodePerk(pk);
    pk = {8, "Advanced Armors", CABANG_SMITHING, 4, false};  adrPerk pAdvanced = createNodePerk(pk);
    insertChildPerk(rootPerk, pSmithing);
    insertChildPerk(pSmithing, pSteel);
    insertChildPerk(pSteel, pElven);
    insertChildPerk(pElven, pAdvanced);

    Resep rs;
    Bahan bh;
    adrResep r;
    rs = {1, "Iron Dagger", 5};  r = allocateResep(rs);
    bh = {"Iron Ingot", 1};      insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Leather Strip", 1};   insertLastBahan(r->bahan, allocateBahan(bh));
    insertLastResep(LR, r);

    rs = {2, "Iron Sword", 5};   r = allocateResep(rs);
    bh = {"Iron Ingot", 2};      insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Leather Strip", 1};   insertLastBahan(r->bahan, allocateBahan(bh));
    insertLastResep(LR, r);

    rs = {3, "Steel Sword", 6};  r = allocateResep(rs);
    bh = {"Steel Ingot", 2};     insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Iron Ingot", 1};      insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Leather Strip", 1};   insertLastBahan(r->bahan, allocateBahan(bh));
    insertLastResep(LR, r);

    rs = {4, "Elven Sword", 7};  r = allocateResep(rs);
    bh = {"Moonstone", 2};       insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Iron Ingot", 1};      insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Leather Strip", 1};   insertLastBahan(r->bahan, allocateBahan(bh));
    insertLastResep(LR, r);

    rs = {5, "Glass Sword", 8};  r = allocateResep(rs);
    bh = {"Moonstone", 3};       insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Steel Ingot", 2};     insertLastBahan(r->bahan, allocateBahan(bh));
    bh = {"Leather Strip", 2};   insertLastBahan(r->bahan, allocateBahan(bh));
    insertLastResep(LR, r);

    Musuh ms;
    adrMusuh m;
    ms = {"Skeever", 28, 5, 1, 2};              m = allocateMusuh(ms);
    bh = {"Leather Strip", 1};                  insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Charred Skeever Hide", 1};           insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Mudcrab", 34, 6, 1, 3};              m = allocateMusuh(ms);
    bh = {"Iron Ingot", 1};                     insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Blue Mountain Flower", 1};           insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Bandit", 52, 9, 1, 99};              m = allocateMusuh(ms);
    bh = {"Iron Ingot", 1};                     insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Wheat", 1};                          insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Frostbite Spider", 72, 13, 2, 99};   m = allocateMusuh(ms);
    bh = {"Leather Strip", 1};                  insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Swamp Fungal Pod", 1};               insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Bandit Thug", 88, 16, 2, 99};        m = allocateMusuh(ms);
    bh = {"Steel Ingot", 1};                    insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Imp Stool", 1};                      insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Sabre Cat", 105, 19, 3, 8};          m = allocateMusuh(ms);
    bh = {"Moonstone", 1};                      insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Sabre Cat Tooth", 1};                insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Giant", 145, 24, 4, 99};             m = allocateMusuh(ms);
    bh = {"Moonstone", 1};                      insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Giant's Toe", 1};                    insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    ms = {"Dwemer Sphere", 165, 27, 5, 99};     m = allocateMusuh(ms);
    bh = {"Steel Ingot", 1};                    insertLastBahan(m->drop, allocateBahan(bh));
    bh = {"Rock Warbler Egg", 1};               insertLastBahan(m->drop, allocateBahan(bh));
    insertLastMusuh(LM, m);

    int  dummyHP = 0;
    bool dummyLumpuh = false;
    bool running = true;

    while (running) {
        int levelPemain = P.alchemy.level + P.smithing.level - 1;
        string namaSenjata = "Tangan Kosong";
        if (P.senjata != nullptr) {
            namaSenjata = P.senjata->info.namaItem;
        }
        cout << "\n========================================================" << endl;
        cout << "        SKYRIM CONSOLE RPG - STRUKTUR DATA TUBES        " << endl;
        cout << "========================================================" << endl;
        cout << " Level Pemain : " << levelPemain
             << " | HP: " << P.hp << "/" << P.baseHP
             << " | ATK: " << serang(P) << endl;
        cout << " Senjata      : " << namaSenjata
             << " | Perk Point: " << P.perkPoint << endl;
        cout << " Skill        : Alchemy Lv." << P.alchemy.level << " (" << P.alchemy.xp << "/" << XP_AMBANG << " XP)"
             << " | Smithing Lv." << P.smithing.level << " (" << P.smithing.xp << "/" << XP_AMBANG << " XP)" << endl;
        cout << "========================================================" << endl;
        cout << "1. Search (Jelajah)" << endl;
        cout << "2. Inventory" << endl;
        cout << "3. Alchemy" << endl;
        cout << "4. Forge (Smithing)" << endl;
        cout << "5. Perk Tree" << endl;
        cout << "6. Skip ke Level 5 (Mode Presentasi)" << endl;
        cout << "7. Keluar" << endl;
        cout << "Pilih menu (1-7): ";

        int menu;
        cin >> menu;

        if (menu == 1) {
            bool diSearch = true;
            while (diSearch) {
                levelPemain = P.alchemy.level + P.smithing.level - 1;
                cout << "\n--- MENU SEARCH (JELAJAH) --- Level kamu: " << levelPemain << endl;
                cout << "1. Pilih & Lawan Musuh" << endl;
                cout << "2. Istirahat di Camp (Pulihkan HP penuh)" << endl;
                cout << "0. Kembali ke Menu Utama" << endl;
                cout << "Pilih: ";
                int pil;
                cin >> pil;

                if (pil == 0) {
                    diSearch = false;
                } else if (pil == 2) {
                    P.hp = P.baseHP;
                    cout << "Kamu beristirahat di camp. HP pulih penuh (" << P.hp << "/" << P.baseHP << ")." << endl;
                } else if (pil == 1) {
                    cout << "\n=== DAFTAR MUSUH ===" << endl;
                    printInfoMusuh(LM);
                    cout << "Nomor musuh (0 batal): ";
                    int noMusuh;
                    cin >> noMusuh;

                    adrMusuh lawan = nullptr;
                    if (noMusuh > 0) {
                        adrMusuh bantu = LM.first;
                        int i = 1;
                        while (bantu != nullptr && i < noMusuh) {
                            bantu = bantu->next;
                            i++;
                        }
                        if (bantu == nullptr) {
                            cout << "Nomor musuh tidak valid." << endl;
                        } else {
                            lawan = searchMusuh(LM, bantu->info.nama);
                            if (levelPemain < lawan->info.minLevel || levelPemain > lawan->info.maxLevel) {
                                cout << lawan->info.nama << " hanya bisa dilawan di level "
                                     << lawan->info.minLevel << "-" << lawan->info.maxLevel
                                     << ". Level kamu " << levelPemain << "." << endl;
                                lawan = nullptr;
                            }
                        }
                    }

                    if (lawan != nullptr) {
                        int hpMusuh = lawan->info.hp;
                        bool kabur = false;
                        cout << "\n>>> KAMU MELAWAN: " << lawan->info.nama
                             << " (HP: " << hpMusuh << ", ATK: " << lawan->info.serangan << ") <<<" << endl;

                        while (!kabur && P.hp > 0 && hpMusuh > 0) {
                            cout << "\n--- Giliran Kamu ---" << endl;
                            cout << "HP Kamu: " << P.hp << "/" << P.baseHP
                                 << " | HP " << lawan->info.nama << ": " << hpMusuh << "/" << lawan->info.hp << endl;
                            cout << "1. Serang (ATK: " << serang(P) << ")" << endl;
                            cout << "2. Pakai Potion" << endl;
                            cout << "3. Kabur" << endl;
                            cout << "Pilih aksi: ";
                            int aksi;
                            cin >> aksi;

                            bool giliranTerpakai = false;
                            bool musuhLumpuh = false;
                            if (aksi == 1) {
                                int dmg = serang(P);
                                hpMusuh = hpMusuh - dmg;
                                if (hpMusuh < 0) {
                                    hpMusuh = 0;
                                }
                                cout << "Kamu menyerang " << lawan->info.nama << " sebesar " << dmg
                                     << " DMG! (HP " << lawan->info.nama << ": " << hpMusuh << ")" << endl;
                                giliranTerpakai = true;
                            } else if (aksi == 2) {
                                adrKategori kPot = searchKategori(Inv, KAT_POTIONS);
                                if (kPot == nullptr || kPot->item.first == nullptr) {
                                    cout << "Kamu tidak memiliki potion!" << endl;
                                } else {
                                    cout << "\nDaftar Potion:" << endl;
                                    printInfoItem(kPot->item);
                                    cout << "Nomor potion (0 batal): ";
                                    int no;
                                    cin >> no;

                                    adrItem q = nullptr;
                                    if (no > 0) {
                                        q = kPot->item.first;
                                        int i = 1;
                                        while (q != nullptr && i < no) {
                                            q = q->next;
                                            i++;
                                        }
                                        if (q == nullptr) {
                                            cout << "Nomor potion tidak valid." << endl;
                                        }
                                    }
                                    if (q != nullptr) {
                                        giliranTerpakai = pakaiPotion(P, Inv, q->info.namaItem, true, hpMusuh, musuhLumpuh);
                                    }
                                }
                            } else if (aksi == 3) {
                                cout << "Kamu berhasil melarikan diri dari " << lawan->info.nama << "." << endl;
                                kabur = true;
                            } else {
                                cout << "Pilihan tidak valid." << endl;
                            }

                            if (giliranTerpakai && hpMusuh > 0) {
                                cout << "--- Giliran " << lawan->info.nama << " ---" << endl;
                                if (musuhLumpuh) {
                                    cout << lawan->info.nama << " lumpuh dan tidak bisa bergerak!" << endl;
                                } else {
                                    P.hp = P.hp - lawan->info.serangan;
                                    if (P.hp < 0) {
                                        P.hp = 0;
                                    }
                                    cout << lawan->info.nama << " menyerangmu sebesar " << lawan->info.serangan
                                         << " DMG! (HP Kamu: " << P.hp << "/" << P.baseHP << ")" << endl;
                                }
                            }
                        }

                        if (hpMusuh <= 0) {
                            cout << "\n*** MENANG! " << lawan->info.nama << " berhasil dikalahkan! ***" << endl;
                            hitungDrop(lawan, katalog, Inv);
                        } else if (P.hp <= 0) {
                            cout << "\n*** KALAH! Kamu pingsan dan dibawa kembali ke camp. ***" << endl;
                            P.hp = P.baseHP;
                            cout << "HP dipulihkan penuh (" << P.hp << "/" << P.baseHP << ")." << endl;
                        }
                    }
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }
        }

        else if (menu == 2) {
            bool diInventory = true;
            while (diInventory) {
                cout << "\n--- MENU INVENTORY ---" << endl;
                cout << "1. Lihat Semua Item per Kategori" << endl;
                cout << "2. Cari Item" << endl;
                cout << "3. Pasang (Equip) Senjata" << endl;
                cout << "4. Pakai Potion" << endl;
                cout << "5. Lihat Katalog Item Dunia (BST Inorder)" << endl;
                cout << "0. Kembali ke Menu Utama" << endl;
                cout << "Pilih: ";
                int pil;
                cin >> pil;

                if (pil == 0) {
                    diInventory = false;
                } else if (pil == 1) {
                    printInfoKategori(Inv);
                } else if (pil == 2) {
                    cout << "Nama item: ";
                    string nama;
                    cin >> nama;

                    bool ketemu = false;
                    adrKategori k = Inv.first;
                    while (k != nullptr && !ketemu) {
                        adrItem p = searchItem(k->item, nama);
                        if (p != nullptr) {
                            cout << "  Ditemukan di [" << k->info.namaKategori << "]: "
                                 << p->info.namaItem << " (x" << p->info.jumlah << ")" << endl;
                            ketemu = true;
                        }
                        k = k->next;
                    }
                    if (!ketemu) {
                        cout << "  Item tidak ditemukan di inventory." << endl;
                    }
                } else if (pil == 3 || pil == 4) {
                    string namaKat = KAT_WEAPONS;
                    if (pil == 4) {
                        namaKat = KAT_POTIONS;
                    }
                    adrKategori k = searchKategori(Inv, namaKat);
                    cout << "\n" << namaKat << " di Inventory:" << endl;
                    printInfoItem(k->item);
                    if (k->item.first != nullptr) {
                        cout << "Nomor item (0 batal): ";
                        int no;
                        cin >> no;

                        adrItem q = nullptr;
                        if (no > 0) {
                            q = k->item.first;
                            int i = 1;
                            while (q != nullptr && i < no) {
                                q = q->next;
                                i++;
                            }
                            if (q == nullptr) {
                                cout << "Nomor tidak valid." << endl;
                            }
                        }
                        if (q != nullptr && pil == 3) {
                            if (equipItem(Inv, P, q->info.namaItem)) {
                                cout << "Senjata \"" << q->info.namaItem << "\" (DMG +"
                                     << q->info.damage << ") berhasil dipasang!" << endl;
                            }
                        } else if (q != nullptr && pil == 4) {
                            pakaiPotion(P, Inv, q->info.namaItem, false, dummyHP, dummyLumpuh);
                        }
                    }
                } else if (pil == 5) {
                    cout << "\n=== KATALOG ITEM (BST INORDER) ===" << endl;
                    displayTreeBST(katalog);
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }
        }

        else if (menu == 3) {
            cout << "\n--- MENU ALCHEMY ---" << endl;
            adrKategori kIng = searchKategori(Inv, KAT_INGREDIENTS);
            int jenisBahan = 0;
            adrItem q = kIng->item.first;
            while (q != nullptr) {
                jenisBahan++;
                q = q->next;
            }

            if (jenisBahan < MIN_BAHAN) {
                cout << "Minimal dibutuhkan " << MIN_BAHAN << " jenis bahan di kategori Ingredients." << endl;
            } else {
                ListBahan LB;
                createListBahan(LB);
                int dipilih = 0;
                bool batal = false;
                bool selesaiPilih = false;

                cout << "\nBahan yang tersedia:" << endl;
                printInfoItem(kIng->item);
                cout << "Pilih " << MIN_BAHAN << "-" << MAX_BAHAN << " bahan berbeda berdasarkan nomor." << endl;

                while (!batal && !selesaiPilih) {
                    cout << "Bahan ke-" << (dipilih + 1);
                    if (dipilih >= MIN_BAHAN) {
                        cout << " (0 = mulai racik, -1 = batal): ";
                    } else {
                        cout << " (-1 = batal): ";
                    }
                    int no;
                    cin >> no;

                    if (no == -1) {
                        batal = true;
                    } else if (no == 0 && dipilih >= MIN_BAHAN) {
                        selesaiPilih = true;
                    } else if (no > 0) {
                        q = kIng->item.first;
                        int i = 1;
                        while (q != nullptr && i < no) {
                            q = q->next;
                            i++;
                        }
                        if (q == nullptr) {
                            cout << "Nomor bahan tidak valid." << endl;
                        } else if (pilihBahan(Inv, LB, q->info.namaItem)) {
                            dipilih++;
                            cout << "  -> Ditambahkan: " << q->info.namaItem << endl;
                            if (dipilih == MAX_BAHAN) {
                                selesaiPilih = true;
                            }
                        }
                    } else {
                        cout << "Pilihan tidak valid." << endl;
                    }
                }

                if (batal) {
                    cout << "Peracikan dibatalkan." << endl;
                } else if (buatPotion(Inv, LB, katalog, rootPerk)) {
                    tambahXP(P.alchemy, XP_CRAFT, P);
                }

                adrBahan hapus;
                while (LB.first != nullptr) {
                    deleteFirstBahan(LB, hapus);
                    deallocateBahan(hapus);
                }
            }
        }

        else if (menu == 4) {
            bool diForge = true;
            while (diForge) {
                cout << "\n--- MENU SMITHING / FORGE ---" << endl;
                printInfoResep(LR);
                cout << "Status: ";
                r = LR.first;
                while (r != nullptr) {
                    int kode = cekBahan(Inv, r, rootPerk);
                    cout << "[" << r->info.idResep << "] ";
                    if (kode == FORGE_OK) {
                        cout << "SIAP";
                    } else if (kode == FORGE_PERK_KURANG) {
                        cout << "PERK TERKUNCI";
                    } else {
                        cout << "BAHAN KURANG";
                    }
                    if (r->next != nullptr) {
                        cout << " | ";
                    }
                    r = r->next;
                }
                cout << endl;
                cout << "Masukkan ID resep yang ingin ditempa (0 kembali): ";
                int id;
                cin >> id;

                if (id == 0) {
                    diForge = false;
                } else {
                    r = searchResep(LR, id);
                    int kode = cekBahan(Inv, r, rootPerk);
                    if (kode == FORGE_RESEP_TIDAK_ADA) {
                        cout << "[FORGE GAGAL] Resep tidak ditemukan." << endl;
                    } else if (kode == FORGE_PERK_KURANG) {
                        adrPerk syarat = searchPerk(rootPerk, r->info.reqPerk);
                        cout << "[FORGE GAGAL] Perk \"" << syarat->info.namaPerk << "\" belum terbuka!" << endl;
                    } else if (kode == FORGE_STOK_KURANG) {
                        cout << "[FORGE GAGAL] Bahan tidak mencukupi untuk " << r->info.namaHasil << "." << endl;
                    } else if (buatSenjata(Inv, r, katalog)) {
                        tambahXP(P.smithing, XP_CRAFT, P);
                    }
                }
            }
        }

        else if (menu == 5) {
            bool diPerk = true;
            while (diPerk) {
                cout << "\n--- MENU PERK TREE ---" << endl;
                cout << "Perk Point: " << P.perkPoint
                     << " | Alchemy Lv." << P.alchemy.level
                     << " | Smithing Lv." << P.smithing.level << endl << endl;
                printInfoPerk(rootPerk, 0);
                cout << "\nMasukkan ID perk yang ingin dibuka (0 kembali): ";
                int id;
                cin >> id;

                if (id == 0) {
                    diPerk = false;
                } else {
                    int kode = bukaPerk(rootPerk, true, id, P);
                    if (kode == PERK_SUKSES) {
                        adrPerk p = searchPerk(rootPerk, id);
                        cout << "[PERK TERBUKA] \"" << p->info.namaPerk << "\" berhasil dibuka! Sisa Perk Point: "
                             << P.perkPoint << endl;
                    } else if (kode == PERK_TIDAK_ADA) {
                        cout << "[PERK GAGAL] Perk dengan ID " << id << " tidak ditemukan." << endl;
                    } else if (kode == PERK_SUDAH_TERBUKA) {
                        cout << "[PERK GAGAL] Perk sudah terbuka." << endl;
                    } else if (kode == PERK_INDUK_TERKUNCI) {
                        cout << "[PERK GAGAL] Perk induknya harus dibuka terlebih dahulu." << endl;
                    } else if (kode == PERK_LEVEL_KURANG) {
                        adrPerk p = searchPerk(rootPerk, id);
                        cout << "[PERK GAGAL] Level skill " << p->info.cabang << " minimal "
                             << p->info.reqLevel << "." << endl;
                    } else if (kode == PERK_POINT_KURANG) {
                        cout << "[PERK GAGAL] Perk Point tidak mencukupi (butuh 1)." << endl;
                    }
                }
            }
        }

        else if (menu == 6) {
            skipKeLevel5(P, Inv, katalog, rootPerk);
        } else if (menu == 7) {
            running = false;
            cout << "Terima kasih telah bermain!" << endl;
        } else {
            cout << "Pilihan tidak valid. Silakan pilih 1-7." << endl;
        }
    }

    return 0;
}

