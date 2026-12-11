#include "skyrim.h"

/* =====================================================================
 *  PRIMITIF SLL ITEM
 * ===================================================================== */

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
