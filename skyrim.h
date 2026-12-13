#ifndef SKYRIM_H_INCLUDED
#define SKYRIM_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

const int MAX_EFEK  = 4;
const int MIN_BAHAN = 2;
const int MAX_BAHAN = 3;
const int XP_AMBANG = 100;
const int XP_CRAFT  = 50;

const string KAT_WEAPONS     = "Weapons";
const string KAT_POTIONS     = "Potions";
const string KAT_INGREDIENTS = "Ingredients";
const string KAT_MISC        = "Misc";

const string CABANG_ALCHEMY  = "Alchemy";
const string CABANG_SMITHING = "Smithing";

const int ID_PERK_ALCHEMIST  = 2;
const int ID_PERK_PHYSICIAN  = 3;
const int ID_PERK_BENEFACTOR = 4;

const int FORGE_OK              = 0;
const int FORGE_RESEP_TIDAK_ADA = 1;
const int FORGE_PERK_KURANG     = 2;
const int FORGE_STOK_KURANG     = 3;

const int PERK_SUKSES         = 0;
const int PERK_TIDAK_ADA      = 1;
const int PERK_SUDAH_TERBUKA  = 2;
const int PERK_INDUK_TERKUNCI = 3;
const int PERK_LEVEL_KURANG   = 4;
const int PERK_POINT_KURANG   = 5;

struct Item {
    int    idItem;
    string namaItem;
    string kategori;
    double berat;
    int    jumlah;
    int    kekuatan;
    int    damage;
    bool   equipStatus;
    string efek[MAX_EFEK];
};

struct EfekHasil {
    string efek[MAX_EFEK];
    int    jumlahEfek;
};

struct Kategori {
    string namaKategori;
};

struct Bahan {
    string namaBahan;
    int    jumlah;
};

struct Resep {
    int    idResep;
    string namaHasil;
    int    reqPerk;
};

struct Musuh {
    string nama;
    int    hp;
    int    serangan;
    int    minLevel;
    int    maxLevel;
};

struct Perk {
    int    idPerk;
    string namaPerk;
    string cabang;
    int    reqLevel;
    bool   unlocked;
};

struct Skill {
    string namaSkill;
    int    xp;
    int    level;
};

typedef struct elmItem     *adrItem;
typedef struct elmKategori *adrKategori;
typedef struct elmBahan    *adrBahan;
typedef struct elmResep    *adrResep;
typedef struct elmMusuh    *adrMusuh;
typedef struct NodeBST     *adrBST;
typedef struct NodePerk    *adrPerk;

struct elmItem {
    Item    info;
    adrItem next;
};

struct ListItem {
    adrItem first;
};

struct elmKategori {
    Kategori    info;
    ListItem    item;
    adrKategori next;
};

struct ListKategori {
    adrKategori first;
};

struct elmBahan {
    Bahan    info;
    adrBahan next;
};

struct ListBahan {
    adrBahan first;
};

struct elmResep {
    Resep     info;
    ListBahan bahan;
    adrResep  next;
};

struct ListResep {
    adrResep first;
};

struct elmMusuh {
    Musuh     info;
    ListBahan drop;
    adrMusuh  next;
};

struct ListMusuh {
    adrMusuh first;
};

struct NodeBST {
    Item   info;
    adrBST left;
    adrBST right;
};

struct NodePerk {
    Perk    info;
    adrPerk left;
    adrPerk right;
};

struct Pemain {
    int     baseHP;
    int     hp;
    int     baseAttack;
    adrItem senjata;
    int     perkPoint;
    Skill   alchemy;
    Skill   smithing;
};

void    createListItem(ListItem &L);
adrItem allocateItem(Item x);
void    deallocateItem(adrItem &p);
void    insertLastItem(ListItem &L, adrItem p);
void    deleteFirstItem(ListItem &L, adrItem &p);
void    deleteAfterItem(adrItem prec, adrItem &p);
adrItem searchItem(ListItem L, string namaItem);
void    printInfoItem(ListItem L);

void        createListKategori(ListKategori &L);
adrKategori allocateKategori(Kategori x);
void        insertLastKategori(ListKategori &L, adrKategori p);
adrKategori searchKategori(ListKategori L, string namaKategori);
void        printInfoKategori(ListKategori L);

bool tambahItem(ListKategori &Inv, Item x);
bool hapusItem(ListKategori &Inv, string namaItem, int jumlah);
bool equipItem(ListKategori &Inv, Pemain &P, string namaSenjata);
void unequipItem(Pemain &P);

void     createListMusuh(ListMusuh &L);
adrMusuh allocateMusuh(Musuh x);
void     insertLastMusuh(ListMusuh &L, adrMusuh p);
adrMusuh searchMusuh(ListMusuh L, string namaMusuh);
void     printInfoMusuh(ListMusuh L);

int hitungDrop(adrMusuh m, adrBST katalog, ListKategori &Inv);

void     createListBahan(ListBahan &L);
adrBahan allocateBahan(Bahan x);
void     deallocateBahan(adrBahan &p);
void     insertLastBahan(ListBahan &L, adrBahan p);
void     deleteFirstBahan(ListBahan &L, adrBahan &p);
adrBahan searchBahan(ListBahan L, string namaBahan);
void     printInfoBahan(ListBahan L);

bool pilihBahan(ListKategori Inv, ListBahan &LB, string namaBahan);
void cocokkanEfek(ListBahan LB, adrBST katalog, EfekHasil &hasil);
bool buatPotion(ListKategori &Inv, ListBahan LB, adrBST katalog, adrPerk rootPerk);

void     createListResep(ListResep &L);
adrResep allocateResep(Resep x);
void     insertLastResep(ListResep &L, adrResep p);
adrResep searchResep(ListResep L, int idResep);
void     printInfoResep(ListResep L);

int  cekBahan(ListKategori Inv, adrResep r, adrPerk rootPerk);
void kurangiBahan(ListKategori &Inv, adrResep r);
bool buatSenjata(ListKategori &Inv, adrResep r, adrBST katalog);

void   createTreeBST(adrBST &root);
adrBST createNodeBST(Item x);
void   insertNodeBST(adrBST &root, adrBST p);
adrBST searchNodeBST(adrBST root, string namaItem);
void   displayTreeBST(adrBST root);

void createSkill(Skill &S, string namaSkill);
void createPemain(Pemain &P, int baseHP, int baseAttack);

void    createTreePerk(adrPerk &root);
adrPerk createNodePerk(Perk x);
void    insertChildPerk(adrPerk induk, adrPerk p);
adrPerk searchPerk(adrPerk root, int idPerk);
void    printInfoPerk(adrPerk root, int kedalaman);

bool naikLevel(Skill &S, Pemain &P);
int  tambahXP(Skill &S, int xp, Pemain &P);
int  bukaPerk(adrPerk root, bool indukTerbuka, int idPerk, Pemain &P);
void skipKeLevel5(Pemain &P, ListKategori &Inv, adrBST katalog, adrPerk rootPerk);

int  serang(Pemain P);
bool pakaiPotion(Pemain &P, ListKategori &Inv, string namaPotion,
                 bool dalamPertarungan, int &hpMusuh, bool &musuhLumpuh);

#endif

