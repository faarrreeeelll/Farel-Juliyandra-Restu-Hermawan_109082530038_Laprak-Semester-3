#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);

    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);

    insertLastAnak(P1->lanak, alokasiAnak(101));
    insertLastAnak(P1->lanak, alokasiAnak(102));
    insertFirstAnak(P1->lanak, alokasiAnak(100));

    insertLastAnak(P2->lanak, alokasiAnak(201));

    insertLastAnak(P3->lanak, alokasiAnak(301));
    insertLastAnak(P3->lanak, alokasiAnak(302));

    cout << "=== DATA AWAL MULTI LIST ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl;
    cout << "Jumlah Anak Induk 10: " << nbListAnak(P1->lanak) << endl << endl;

    address cariInduk = findElm(L, 20);
    if (cariInduk != Nil) {
        cout << "Induk 20 ditemukan." << endl;
    }

    address_anak cariAnak = findElm(P1->lanak, 101);
    if (cariAnak != Nil) {
        cout << "Anak 101 ditemukan pada Induk 10." << endl << endl;
    }

    delPAnak(P1->lanak, 101);
    cout << "=== SETELAH HAPUS ANAK 101 ===" << endl;
    printInfo(L);
    cout << endl;

    delp(L, 30);
    cout << "=== SETELAH HAPUS INDUK 30 ===" << endl;
    printInfo(L);
    cout << endl;

    delAll(L);
    cout << "=== SETELAH DELALL ===" << endl;
    printInfo(L);

    return 0;
}