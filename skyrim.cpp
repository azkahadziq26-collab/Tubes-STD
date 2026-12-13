#include "skyrim.h"

void createListItem(ListItem &L) {
    L.first = nullptr;
}

adrItem allocateItem(Item x) {
    adrItem p = new elmItem;
    p->info = x;
    p->next = nullptr;
    return p;
}

void deallocateItem(adrItem &p) {
    delete p;
    p = nullptr;
}

void insertLastItem(ListItem &L, adrItem p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrItem q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void deleteFirstItem(ListItem &L, adrItem &p) {
    p = L.first;
    if (p != nullptr) {
        L.first = p->next;
        p->next = nullptr;
    }
}

void deleteAfterItem(adrItem prec, adrItem &p) {
    p = nullptr;
    if (prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrItem searchItem(ListItem L, string namaItem) {
    adrItem p = L.first;
    while (p != nullptr) {
        if (p->info.namaItem == namaItem) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printInfoItem(ListItem L) {
    if (L.first == nullptr) {
        cout << "    (Kosong)" << endl;
        return;
    }
    int nomor = 1;
    adrItem p = L.first;
    while (p != nullptr) {
        cout << "    " << nomor << ". " << p->info.namaItem << " (x" << p->info.jumlah << ")";
        if (p->info.kategori == KAT_WEAPONS) {
            cout << " | DMG: " << p->info.damage;
            if (p->info.equipStatus) {
                cout << " [TERPASANG]";
            }
        } else if (p->info.kategori == KAT_POTIONS) {
            cout << " | Kekuatan: " << p->info.kekuatan;
        }
        if (p->info.kategori == KAT_POTIONS || p->info.kategori == KAT_INGREDIENTS) {
            cout << " | Efek: ";
            bool pertama = true;
            for (int i = 0; i < MAX_EFEK; i++) {
                if (p->info.efek[i] != "") {
                    if (!pertama) {
                        cout << ", ";
                    }
                    cout << p->info.efek[i];
                    pertama = false;
                }
            }
        }
        cout << " | Berat: " << p->info.berat << endl;
        nomor++;
        p = p->next;
    }
}

void createListKategori(ListKategori &L) {
    L.first = nullptr;
}

adrKategori allocateKategori(Kategori x) {
    adrKategori p = new elmKategori;
    p->info = x;
    createListItem(p->item);
    p->next = nullptr;
    return p;
}

void insertLastKategori(ListKategori &L, adrKategori p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrKategori q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrKategori searchKategori(ListKategori L, string namaKategori) {
    adrKategori p = L.first;
    while (p != nullptr) {
        if (p->info.namaKategori == namaKategori) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printInfoKategori(ListKategori L) {
    cout << "\n================ INVENTORY ================" << endl;
    adrKategori p = L.first;
    while (p != nullptr) {
        cout << "[" << p->info.namaKategori << "]" << endl;
        printInfoItem(p->item);
        p = p->next;
    }
    cout << "===========================================" << endl;
}

bool tambahItem(ListKategori &Inv, Item x) {
    adrKategori k = searchKategori(Inv, x.kategori);
    if (k == nullptr) {
        k = searchKategori(Inv, KAT_MISC);
    }
    if (k == nullptr) {
        return false;
    }
    if (x.jumlah <= 0) {
        x.jumlah = 1;
    }

    adrItem p = searchItem(k->item, x.namaItem);
    if (p != nullptr) {
        p->info.jumlah = p->info.jumlah + x.jumlah;
    } else {
        x.equipStatus = false;
        insertLastItem(k->item, allocateItem(x));
    }
    return true;
}

bool hapusItem(ListKategori &Inv, string namaItem, int jumlah) {
    if (jumlah <= 0) {
        return false;
    }
    adrKategori k = Inv.first;
    while (k != nullptr) {
        adrItem p = searchItem(k->item, namaItem);
        if (p != nullptr) {
            if (p->info.jumlah < jumlah) {
                return false;
            }
            if (p->info.jumlah == jumlah && p->info.equipStatus) {
                return false;
            }
            p->info.jumlah = p->info.jumlah - jumlah;
            if (p->info.jumlah == 0) {
                adrItem hapus;
                if (k->item.first == p) {
                    deleteFirstItem(k->item, hapus);
                } else {
                    adrItem prec = k->item.first;
                    while (prec->next != p) {
                        prec = prec->next;
                    }
                    deleteAfterItem(prec, hapus);
                }
                deallocateItem(hapus);
            }
            return true;
        }
        k = k->next;
    }
    return false;
}

bool equipItem(ListKategori &Inv, Pemain &P, string namaSenjata) {
    adrKategori k = searchKategori(Inv, KAT_WEAPONS);
    if (k == nullptr) {
        return false;
    }
    adrItem p = searchItem(k->item, namaSenjata);
    if (p == nullptr) {
        return false;
    }
    unequipItem(P);
    p->info.equipStatus = true;
    P.senjata = p;
    return true;
}

void unequipItem(Pemain &P) {
    if (P.senjata != nullptr) {
        P.senjata->info.equipStatus = false;
        P.senjata = nullptr;
    }
}

void createListMusuh(ListMusuh &L) {
    L.first = nullptr;
}

adrMusuh allocateMusuh(Musuh x) {
    adrMusuh p = new elmMusuh;
    p->info = x;
    createListBahan(p->drop);
    p->next = nullptr;
    return p;
}

void insertLastMusuh(ListMusuh &L, adrMusuh p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrMusuh q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrMusuh searchMusuh(ListMusuh L, string namaMusuh) {
    adrMusuh p = L.first;
    while (p != nullptr) {
        if (p->info.nama == namaMusuh) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printInfoMusuh(ListMusuh L) {
    int nomor = 1;
    adrMusuh p = L.first;
    while (p != nullptr) {
        cout << nomor << ". " << p->info.nama
             << " | HP: " << p->info.hp
             << " | ATK: " << p->info.serangan
             << " | Level: " << p->info.minLevel << "-" << p->info.maxLevel << endl;
        cout << "   Drop pasti: ";
        printInfoBahan(p->drop);
        cout << endl;
        nomor++;
        p = p->next;
    }
}

int hitungDrop(adrMusuh m, adrBST katalog, ListKategori &Inv) {
    if (m == nullptr) {
        return 0;
    }
    cout << "\nItem drop dari " << m->info.nama << ":" << endl;
    int banyak = 0;
    adrBahan d = m->drop.first;
    while (d != nullptr) {
        adrBST node = searchNodeBST(katalog, d->info.namaBahan);
        if (node == nullptr) {
            cout << "  [!] " << d->info.namaBahan << " tidak ada di katalog." << endl;
        } else {
            Item data = node->info;
            data.jumlah = d->info.jumlah;
            if (tambahItem(Inv, data)) {
                cout << "  + Dapat: " << data.namaItem << " x" << data.jumlah
                     << " [" << data.kategori << "]" << endl;
                banyak++;
            }
        }
        d = d->next;
    }
    if (banyak == 0) {
        cout << "  (Tidak ada item)" << endl;
    }
    return banyak;
}

void createListBahan(ListBahan &L) {
    L.first = nullptr;
}

adrBahan allocateBahan(Bahan x) {
    adrBahan p = new elmBahan;
    p->info = x;
    p->next = nullptr;
    return p;
}

void deallocateBahan(adrBahan &p) {
    delete p;
    p = nullptr;
}

void insertLastBahan(ListBahan &L, adrBahan p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrBahan q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void deleteFirstBahan(ListBahan &L, adrBahan &p) {
    p = L.first;
    if (p != nullptr) {
        L.first = p->next;
        p->next = nullptr;
    }
}

adrBahan searchBahan(ListBahan L, string namaBahan) {
    adrBahan p = L.first;
    while (p != nullptr) {
        if (p->info.namaBahan == namaBahan) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printInfoBahan(ListBahan L) {
    adrBahan p = L.first;
    if (p == nullptr) {
        cout << "-";
    }
    while (p != nullptr) {
        cout << p->info.namaBahan << " x" << p->info.jumlah;
        if (p->next != nullptr) {
            cout << ", ";
        }
        p = p->next;
    }
}

bool pilihBahan(ListKategori Inv, ListBahan &LB, string namaBahan) {
    adrKategori k = searchKategori(Inv, KAT_INGREDIENTS);
    if (k == nullptr || searchItem(k->item, namaBahan) == nullptr) {
        cout << "Bahan \"" << namaBahan << "\" tidak ada di inventory." << endl;
        return false;
    }
    if (searchBahan(LB, namaBahan) != nullptr) {
        cout << "Bahan \"" << namaBahan << "\" sudah dipilih. Pilih bahan lain." << endl;
        return false;
    }
    int banyak = 0;
    adrBahan q = LB.first;
    while (q != nullptr) {
        banyak++;
        q = q->next;
    }
    if (banyak >= MAX_BAHAN) {
        cout << "Maksimal " << MAX_BAHAN << " bahan." << endl;
        return false;
    }
    Bahan b = {namaBahan, 1};
    insertLastBahan(LB, allocateBahan(b));
    return true;
}

void cocokkanEfek(ListBahan LB, adrBST katalog, EfekHasil &hasil) {
    hasil.jumlahEfek = 0;
    for (int i = 0; i < MAX_EFEK; i++) {
        hasil.efek[i] = "";
    }

    adrBahan a = LB.first;
    while (a != nullptr) {
        adrBST nodeA = searchNodeBST(katalog, a->info.namaBahan);
        adrBahan b = a->next;
        while (b != nullptr && nodeA != nullptr) {
            adrBST nodeB = searchNodeBST(katalog, b->info.namaBahan);
            if (nodeB != nullptr) {
                for (int ea = 0; ea < MAX_EFEK; ea++) {
                    string e = nodeA->info.efek[ea];
                    if (e == "") {
                        continue;
                    }
                    for (int eb = 0; eb < MAX_EFEK; eb++) {
                        if (e == nodeB->info.efek[eb]) {
                            bool sudahAda = false;
                            for (int k = 0; k < hasil.jumlahEfek; k++) {
                                if (hasil.efek[k] == e) {
                                    sudahAda = true;
                                }
                            }
                            if (!sudahAda && hasil.jumlahEfek < MAX_EFEK) {
                                hasil.efek[hasil.jumlahEfek] = e;
                                hasil.jumlahEfek++;
                            }
                        }
                    }
                }
            }
            b = b->next;
        }
        a = a->next;
    }
}

bool buatPotion(ListKategori &Inv, ListBahan LB, adrBST katalog, adrPerk rootPerk) {
    EfekHasil hasil;
    cocokkanEfek(LB, katalog, hasil);

    if (hasil.jumlahEfek == 0) {
        cout << "\n[ALCHEMY GAGAL] Tidak ada efek yang cocok di antara bahan terpilih." << endl;
        cout << "Tidak ada bahan yang terpakai." << endl;
        return false;
    }

    adrBahan b = LB.first;
    while (b != nullptr) {
        hapusItem(Inv, b->info.namaBahan, 1);
        b = b->next;
    }

    int kekuatan = 30 + (hasil.jumlahEfek - 1) * 15;
    adrPerk perk = searchPerk(rootPerk, ID_PERK_ALCHEMIST);
    if (perk != nullptr && perk->info.unlocked) {
        kekuatan = (kekuatan * 150) / 100;
    }
    bool adaPemulih = false;
    for (int i = 0; i < hasil.jumlahEfek; i++) {
        if (hasil.efek[i] == "Restore Health" || hasil.efek[i] == "Fortify Health") {
            adaPemulih = true;
        }
    }
    perk = searchPerk(rootPerk, ID_PERK_PHYSICIAN);
    if (adaPemulih && perk != nullptr && perk->info.unlocked) {
        kekuatan = kekuatan + 25;
    }
    perk = searchPerk(rootPerk, ID_PERK_BENEFACTOR);
    if (perk != nullptr && perk->info.unlocked) {
        kekuatan = (kekuatan * 125) / 100;
    }

    string angka = "";
    int sisa = kekuatan;
    while (sisa > 0) {
        angka = char('0' + sisa % 10) + angka;
        sisa = sisa / 10;
    }
    string namaPotion = "Potion of " + hasil.efek[0];
    if (hasil.jumlahEfek > 1) {
        namaPotion = namaPotion + " & " + hasil.efek[1];
    }
    namaPotion = namaPotion + " [" + angka + "]";

    Item potion = {0, namaPotion, KAT_POTIONS, 0.5, 1, kekuatan, 0, false, {"", "", "", ""}};
    for (int i = 0; i < MAX_EFEK; i++) {
        potion.efek[i] = hasil.efek[i];
    }
    tambahItem(Inv, potion);

    cout << "\n[ALCHEMY BERHASIL] Tercipta: " << potion.namaItem
         << " (Kekuatan: " << kekuatan << ")" << endl;
    cout << "Efek aktif: ";
    for (int i = 0; i < hasil.jumlahEfek; i++) {
        if (i > 0) {
            cout << ", ";
        }
        cout << hasil.efek[i];
    }
    cout << endl;
    return true;
}

void createListResep(ListResep &L) {
    L.first = nullptr;
}

adrResep allocateResep(Resep x) {
    adrResep p = new elmResep;
    p->info = x;
    createListBahan(p->bahan);
    p->next = nullptr;
    return p;
}

void insertLastResep(ListResep &L, adrResep p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrResep q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrResep searchResep(ListResep L, int idResep) {
    adrResep p = L.first;
    while (p != nullptr) {
        if (p->info.idResep == idResep) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printInfoResep(ListResep L) {
    adrResep p = L.first;
    while (p != nullptr) {
        cout << "[" << p->info.idResep << "] " << p->info.namaHasil
             << " | Syarat perk ID: ";
        if (p->info.reqPerk == 0) {
            cout << "-";
        } else {
            cout << p->info.reqPerk;
        }
        cout << endl << "    Bahan: ";
        printInfoBahan(p->bahan);
        cout << endl;
        p = p->next;
    }
}

int cekBahan(ListKategori Inv, adrResep r, adrPerk rootPerk) {
    if (r == nullptr) {
        return FORGE_RESEP_TIDAK_ADA;
    }
    if (r->info.reqPerk != 0) {
        adrPerk perk = searchPerk(rootPerk, r->info.reqPerk);
        if (perk == nullptr || !perk->info.unlocked) {
            return FORGE_PERK_KURANG;
        }
    }
    adrBahan b = r->bahan.first;
    while (b != nullptr) {
        adrItem stok = nullptr;
        adrKategori k = Inv.first;
        while (k != nullptr && stok == nullptr) {
            stok = searchItem(k->item, b->info.namaBahan);
            k = k->next;
        }
        if (stok == nullptr || stok->info.jumlah < b->info.jumlah) {
            return FORGE_STOK_KURANG;
        }
        b = b->next;
    }
    return FORGE_OK;
}

void kurangiBahan(ListKategori &Inv, adrResep r) {
    adrBahan b = r->bahan.first;
    while (b != nullptr) {
        hapusItem(Inv, b->info.namaBahan, b->info.jumlah);
        b = b->next;
    }
}

bool buatSenjata(ListKategori &Inv, adrResep r, adrBST katalog) {
    adrBST node = searchNodeBST(katalog, r->info.namaHasil);
    if (node == nullptr) {
        cout << "[ERROR] \"" << r->info.namaHasil << "\" tidak ada di katalog." << endl;
        return false;
    }
    kurangiBahan(Inv, r);
    Item senjata = node->info;
    senjata.jumlah = 1;
    tambahItem(Inv, senjata);
    cout << "\n[FORGE BERHASIL] Kamu menempa \"" << senjata.namaItem
         << "\" (DMG: " << senjata.damage << ")" << endl;
    return true;
}

void createTreeBST(adrBST &root) {
    root = nullptr;
}

adrBST createNodeBST(Item x) {
    adrBST p = new NodeBST;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertNodeBST(adrBST &root, adrBST p) {
    if (root == nullptr) {
        root = p;
    } else if (p->info.namaItem < root->info.namaItem) {
        insertNodeBST(root->left, p);
    } else if (p->info.namaItem > root->info.namaItem) {
        insertNodeBST(root->right, p);
    } else {
        cout << "[!] Nama ganda di katalog: " << p->info.namaItem << endl;
        delete p;
    }
}

adrBST searchNodeBST(adrBST root, string namaItem) {
    if (root == nullptr || root->info.namaItem == namaItem) {
        return root;
    } else if (namaItem < root->info.namaItem) {
        return searchNodeBST(root->left, namaItem);
    } else {
        return searchNodeBST(root->right, namaItem);
    }
}

void displayTreeBST(adrBST root) {
    if (root != nullptr) {
        displayTreeBST(root->left);
        cout << "  [" << root->info.idItem << "] " << root->info.namaItem
             << " | " << root->info.kategori
             << " | Berat: " << root->info.berat;
        if (root->info.damage > 0) {
            cout << " | DMG: " << root->info.damage;
        }
        if (root->info.efek[0] != "") {
            cout << " | Efek: ";
            for (int i = 0; i < MAX_EFEK; i++) {
                if (root->info.efek[i] != "") {
                    if (i > 0) {
                        cout << ", ";
                    }
                    cout << root->info.efek[i];
                }
            }
        }
        cout << endl;
        displayTreeBST(root->right);
    }
}

void createSkill(Skill &S, string namaSkill) {
    S.namaSkill = namaSkill;
    S.xp = 0;
    S.level = 1;
}

void createPemain(Pemain &P, int baseHP, int baseAttack) {
    P.baseHP = baseHP;
    P.hp = baseHP;
    P.baseAttack = baseAttack;
    P.senjata = nullptr;
    P.perkPoint = 0;
    createSkill(P.alchemy, CABANG_ALCHEMY);
    createSkill(P.smithing, CABANG_SMITHING);
}

void createTreePerk(adrPerk &root) {
    root = nullptr;
}

adrPerk createNodePerk(Perk x) {
    adrPerk p = new NodePerk;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertChildPerk(adrPerk induk, adrPerk p) {
    if (induk == nullptr || p == nullptr) {
        return;
    }
    if (induk->left == nullptr) {
        induk->left = p;
    } else if (induk->right == nullptr) {
        induk->right = p;
    } else {
        cout << "[!] Perk " << induk->info.namaPerk << " sudah punya 2 anak." << endl;
    }
}

adrPerk searchPerk(adrPerk root, int idPerk) {
    if (root == nullptr || root->info.idPerk == idPerk) {
        return root;
    }
    adrPerk hasil = searchPerk(root->left, idPerk);
    if (hasil != nullptr) {
        return hasil;
    }
    return searchPerk(root->right, idPerk);
}

void printInfoPerk(adrPerk root, int kedalaman) {
    if (root != nullptr) {
        for (int i = 0; i < kedalaman; i++) {
            cout << "    ";
        }
        cout << "[" << root->info.idPerk << "] " << root->info.namaPerk;
        if (root->info.idPerk != 0) {
            cout << " (Cabang: " << root->info.cabang
                 << ", Min Skill Lv: " << root->info.reqLevel << ")";
        }
        if (root->info.unlocked) {
            cout << " - [TERBUKA]" << endl;
        } else {
            cout << " - [TERKUNCI]" << endl;
        }
        printInfoPerk(root->left, kedalaman + 1);
        printInfoPerk(root->right, kedalaman + 1);
    }
}

bool naikLevel(Skill &S, Pemain &P) {
    if (S.xp < XP_AMBANG) {
        return false;
    }
    S.xp = S.xp - XP_AMBANG;
    S.level++;
    P.perkPoint++;
    P.baseHP = P.baseHP + 10;
    P.hp = P.hp + 10;
    if (P.hp > P.baseHP) {
        P.hp = P.baseHP;
    }
    cout << "\n*** LEVEL UP! Skill " << S.namaSkill << " naik ke Level " << S.level << "! ***" << endl;
    cout << "    Base HP -> " << P.baseHP << " | +1 Perk Point (Total: " << P.perkPoint << ")" << endl;
    return true;
}

int tambahXP(Skill &S, int xp, Pemain &P) {
    S.xp = S.xp + xp;
    cout << "+" << xp << " XP " << S.namaSkill << " (XP sekarang: " << S.xp << "/" << XP_AMBANG << ")" << endl;
    int naik = 0;
    while (naikLevel(S, P)) {
        naik++;
    }
    return naik;
}

int bukaPerk(adrPerk root, bool indukTerbuka, int idPerk, Pemain &P) {
    if (root == nullptr) {
        return PERK_TIDAK_ADA;
    }
    if (root->info.idPerk == idPerk) {
        if (root->info.unlocked) {
            return PERK_SUDAH_TERBUKA;
        }
        if (!indukTerbuka) {
            return PERK_INDUK_TERKUNCI;
        }
        int levelSkill = P.smithing.level;
        if (root->info.cabang == CABANG_ALCHEMY) {
            levelSkill = P.alchemy.level;
        }
        if (levelSkill < root->info.reqLevel) {
            return PERK_LEVEL_KURANG;
        }
        if (P.perkPoint < 1) {
            return PERK_POINT_KURANG;
        }
        root->info.unlocked = true;
        P.perkPoint--;
        return PERK_SUKSES;
    }
    int hasil = bukaPerk(root->left, root->info.unlocked, idPerk, P);
    if (hasil != PERK_TIDAK_ADA) {
        return hasil;
    }
    return bukaPerk(root->right, root->info.unlocked, idPerk, P);
}

void skipKeLevel5(Pemain &P, ListKategori &Inv, adrBST katalog, adrPerk rootPerk) {
    int kurangAlchemy = 5 - P.alchemy.level;
    if (kurangAlchemy > 0) {
        tambahXP(P.alchemy, kurangAlchemy * XP_AMBANG, P);
    }

    int kurangSmithing = 5 - P.smithing.level;
    if (kurangSmithing > 0) {
        tambahXP(P.smithing, kurangSmithing * XP_AMBANG, P);
    }

    int daftarPerk[6] = {2, 3, 4, 6, 7, 8};
    for (int i = 0; i < 6; i++) {
        bukaPerk(rootPerk, true, daftarPerk[i], P);
    }

    string daftarItem[10] = {
        "Steel Sword",
        "Iron Ingot",
        "Steel Ingot",
        "Moonstone",
        "Leather Strip",
        "Blue Mountain Flower",
        "Wheat",
        "Imp Stool",
        "Swamp Fungal Pod",
        "Giant's Toe"
    };
    int jumlahItem[10] = {1, 5, 5, 5, 5, 3, 3, 3, 3, 3};

    for (int i = 0; i < 10; i++) {
        adrBST node = searchNodeBST(katalog, daftarItem[i]);
        if (node != nullptr) {
            Item barang = node->info;
            barang.jumlah = jumlahItem[i];
            tambahItem(Inv, barang);
        }
    }

    cout << "\n[MODE PRESENTASI AKTIF] Skill Alchemy dan Smithing Lv.5, semua Perk terbuka, dan stok item demo telah ditambahkan!" << endl;
}

int serang(Pemain P) {
    int damage = P.baseAttack;
    if (P.senjata != nullptr) {
        damage = damage + P.senjata->info.damage;
    }
    return damage;
}

bool pakaiPotion(Pemain &P, ListKategori &Inv, string namaPotion,
                 bool dalamPertarungan, int &hpMusuh, bool &musuhLumpuh) {
    adrKategori k = searchKategori(Inv, KAT_POTIONS);
    adrItem pot = nullptr;
    if (k != nullptr) {
        pot = searchItem(k->item, namaPotion);
    }
    if (pot == nullptr) {
        cout << "Potion \"" << namaPotion << "\" tidak ada di inventory." << endl;
        return false;
    }

    bool pulih = false;
    bool fortify = false;
    bool racun = false;
    bool lumpuh = false;
    for (int i = 0; i < MAX_EFEK; i++) {
        string e = pot->info.efek[i];
        if (e == "Restore Health") {
            pulih = true;
        } else if (e == "Fortify Health") {
            fortify = true;
        } else if (e == "Damage Health" || e == "Lingering Damage Health") {
            racun = true;
        } else if (e == "Paralysis") {
            lumpuh = true;
        }
    }
    if (!pulih && !fortify && !racun && !lumpuh) {
        pulih = true;
    }

    bool menyerang = (racun || lumpuh) && dalamPertarungan;
    bool menyembuhkan = (pulih || fortify) && P.hp < P.baseHP;

    if ((racun || lumpuh) && !pulih && !fortify && !dalamPertarungan) {
        cout << "Potion ini hanya bisa dipakai saat bertarung." << endl;
        return false;
    }
    if (!menyerang && !menyembuhkan) {
        cout << "HP sudah penuh. Potion tidak dipakai." << endl;
        return false;
    }

    int kekuatan = pot->info.kekuatan;
    cout << "Kamu meminum " << pot->info.namaItem << "." << endl;
    if (menyembuhkan) {
        int batas = P.baseHP;
        if (fortify) {
            batas = P.baseHP + kekuatan / 2;
        }
        int hpAwal = P.hp;
        P.hp = P.hp + kekuatan;
        if (P.hp > batas) {
            P.hp = batas;
        }
        cout << "  HP +" << (P.hp - hpAwal) << " (HP: " << P.hp << "/" << P.baseHP << ")" << endl;
    }
    if (menyerang && racun) {
        hpMusuh = hpMusuh - kekuatan;
        if (hpMusuh < 0) {
            hpMusuh = 0;
        }
        cout << "  Racun melukai musuh " << kekuatan << " DMG (HP musuh: " << hpMusuh << ")" << endl;
    }
    if (menyerang && lumpuh) {
        musuhLumpuh = true;
        cout << "  Musuh lumpuh 1 giliran!" << endl;
    }

    hapusItem(Inv, namaPotion, 1);
    return true;
}
