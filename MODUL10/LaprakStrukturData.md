# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA)</h1>

<p align="center">Farel Juliyandra Restu Hermawan - 109082530038</p>

## Dasar Teori

Rekursif merupakan suatu teknik pemrograman di mana sebuah subprogram (fungsi atau prosedur) memanggil dirinya sendiri secara berulang hingga mencapai kondisi berhenti tertentu. Subprogram rekursif wajib memiliki dua komponen utama, yaitu kondisi khusus (base case) yang menghentikan proses pemanggilan diri sendiri serta langkah rekursif (recursive step) yang memecah masalah menjadi upamasalah yang lebih kecil. Pendekatan ini sangat efektif untuk menyederhanakan logika pada struktur data bercabang dan berpola, meskipun membutuhkan alokasi memori tambahan pada call stack untuk menyimpan activation record setiap pemanggilan fungsi.

Tree (pohon) adalah struktur data non-linear yang merepresentasikan hubungan hierarkis antar-elemen dalam bentuk graf tak berarah yang terhubung dan tidak mengandung sirkuit. Karakteristik utama sebuah tree adalah hanya memiliki satu simpul paling atas tanpa pendahulu yang disebut akar (root), sedangkan setiap simpul lainnya hanya memiliki tepat satu simpul pendahulu (parent). Beberapa terminologi penting dalam struktur data tree meliputi:
1. Parent dan Child: Simpul pendahulu disebut parent, sedangkan simpul-simpul yang berada tepat di bawahnya disebut child (children).
2. Sibling: Simpul-simpul yang memiliki parent yang sama.
3. Leaf (Daun) dan Internal Node: Simpul yang tidak memiliki anak (berderajat nol) disebut leaf, sedangkan simpul yang memiliki minimal satu anak disebut internal node.
4. Path, Degree, dan Height/Depth: Lintasan yang menghubungkan antar-simpul disebut path, jumlah anak pada suatu simpul disebut derajat (degree), dan jumlah maksimum tingkatan simpul dari root hingga leaf terdalam disebut tinggi (height) atau kedalaman (depth).

Binary Tree adalah jenis tree di mana setiap simpulnya hanya diperbolehkan memiliki maksimal dua anak, yaitu anak kiri (left child) dan anak kanan (right child). Pengembangan dari binary tree mencakup Complete Binary Tree, Extended Binary Tree, AVL Tree, Heap Tree, serta Binary Search Tree (BST). Binary Search Tree memiliki aturan pengurutan khusus: seluruh nilai pada left subtree harus lebih kecil daripada nilai parent-nya, dan seluruh nilai pada right subtree harus lebih besar daripada nilai parent-nya.

Operasi-operasi dalam Binary Search Tree:
1. Insert: Menyisipkan simpul baru secara rekursif ke arah kiri jika nilainya lebih kecil dari simpul saat ini, atau ke arah kanan jika nilainya lebih besar.
2. Search: Menelusuri pohon mulai dari root dengan membandingkan nilai yang dicari terhadap nilai simpul saat ini hingga ditemukan atau mencapai pointer NULL.
3. Delete: Menghapus simpul berdasarkan tiga kondisi, yaitu menghapus langsung jika simpul berupa leaf, menggantikan posisi simpul dengan anaknya jika memiliki 1 child, atau menggantikannya dengan nilai terkecil dari right subtree (in-order successor) maupun nilai terbesar dari left subtree jika memiliki 2 child.
4. Most-Left dan Most-Right: Menelusuri cabang kiri terdalam untuk memperoleh nilai terkecil (most-left) serta cabang kanan terdalam untuk memperoleh nilai terbesar (most-right).
5. Traversal: Proses mengunjungi seluruh simpul pada pohon melalui tiga metode utama, yaitu Pre-Order (Root – Left – Right), In-Order (Left – Root – Right), dan Post-Order (Left – Right – Root).

## Guided

1. ### Implementasi Binary Search Tree (BST) Menggunakan Linked List
### A. File Header (bst.h)

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST {
    int angka;
    node left, right; 
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int sizeTree(BinTree tree);
int heightTree(BinTree tree);
#endif
```
File header ini berfungsi sebagai definisi Struktur Data Abstrak (ADT) untuk Binary Search Tree menggunakan representasi pointer dinamis. Di dalamnya dideklarasikan struct BST yang menyimpan data bertipe integer (angka) beserta dua pointer anak (left dan right), tipe pointer node dan BinTree, serta prototipe seluruh primitif dasar BST mulai dari pembuatan pohon, manajemen memori, penyisipan, pencarian, penghapusan, traversal, hingga perhitungan ukuran dan tinggi pohon.

### B. File Implementasi (bst.cpp)

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int sizeTree(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + sizeTree(tree->left) + sizeTree(tree->right);
    }
}

int heightTree(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = heightTree(tree->left);
        int hr = heightTree(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
}
```
File implementasi ini merealisasikan seluruh primitif operasi pada Binary Search Tree menggunakan pendekatan rekursif dan iteratif. Fungsi insertNode menyisipkan simpul baru secara rekursif ke cabang kiri atau kanan sesuai perbandingan nilai, sedangkan searchByData melacak keberadaan suatu data secara iteratif sekaligus menampilkan informasi parent, sibling, serta left/right child. Operasi deleteNode menangani keempat skenario penghapusan simpul (simpul leaf, satu anak kanan, satu anak kiri, serta dua anak dengan menggantikan nilai menggunakan mostLeft dari subtree kanan). Selain itu, tersedia fungsi rekursif preOrder, inOrder, postOrder, deleteTree, sizeTree, dan heightTree.

### C. File Driver (main.cpp)

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << sizeTree(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << heightTree(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
File driver utama Guided menyediakan antarmuka menu interaktif berbasis perulangan do-while dan switch-case untuk menguji seluruh operasi pada Binary Search Tree, meliputi penambahan simpul, penghapusan simpul tertentu, pencarian detail silsilah simpul, penelusuran Pre-Order, In-Order, dan Post-Order, pengecekan jumlah serta tinggi simpul, hingga penghapusan seluruh isi pohon dari memori.

Penjelasan Keseluruhan Program Guided :
Program ini mendemonstrasikan implementasi lengkap Struktur Data Abstrak (ADT) Binary Search Tree menggunakan alokasi memori dinamis di C++. Seluruh operasi pengurutan, penelusuran cabang, hingga penanganan penghapusan simpul dengan dua anak bekerja secara otomatis mempertahankan properti dasar BST di mana cabang kiri selalu menyimpan nilai lebih kecil dan cabang kanan menyimpan nilai lebih besar.

## Unguided

1. ### Implementasi ADT Binary Search Tree dan Operasi Rekursif (Latihan 1, 2, dan 3)
### A. File Header (bstree.h)

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
#define Nil NULL

using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start = 0);

void printPreorder(address root);
void printPostorder(address root);

void InOrder(address root);
void PreOrder(address root);
void PostOrder(address root);
int hitungNode(address root);
int hitungTotal(address root);

#endif
```
File header ini mendefinisikan ADT Binary Search Tree berbasis linked list sesuai spesifikasi Latihan 1, 2, dan 3 pada Modul 10. Di dalamnya ditetapkan tipe data infotype sebagai int, tipe address sebagai pointer ke struct Node, serta seluruh deklarasi fungsi dan prosedur mulai dari alokasi, insertNode, findNode, dan printInorder pada Latihan 1, fungsi rekursif hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman pada Latihan 2, hingga printPreorder dan printPostorder pada Latihan 3.

### B. File Implementasi (bstree.cpp)

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

void InOrder(address root) {
    printInorder(root);
}

void PreOrder(address root) {
    printPreorder(root);
}

void PostOrder(address root) {
    printPostorder(root);
}

int hitungNode(address root) {
    return hitungJumlahNode(root);
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}
```
File implementasi ini merealisasikan seluruh fungsi dan prosedur rekursif pada bstree.h. Pada prosedur insertNode, data baru dialokasikan ketika menemukan pointer kosong (Nil), diarahkan ke subtree kiri jika lebih kecil, diarahkan ke subtree kanan jika lebih besar, dan diabaikan apabila nilainya duplikat sehingga tidak ada simpul kembar di dalam pohon. Fungsi hitungJumlahNode menghitung banyaknya simpul dengan menjumlahkan 1 pada setiap simpul yang dikunjungi, hitungTotalInfo mengakumulasikan seluruh nilai info simpul ke dalam akumulator start, dan hitungKedalaman membandingkan kedalaman cabang kiri serta kanan untuk mengembalikan tingkat kedalaman maksimal dari tree.

### C. File Driver (main.cpp)

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    cout << "InOrder    : ";
    printInorder(root);
    cout << endl;

    cout << "PreOrder   : ";
    printPreorder(root);
    cout << endl;

    cout << "PostOrder  : ";
    printPostorder(root);
    cout << endl;

    cout << "kedalaman  : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node: " << hitungJumlahNode(root) << endl;
    cout << "total      : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```
File driver utama Unguided menguji seluruh rangkaian fungsi Latihan 1, 2, dan 3 secara berurutan dengan menyisipkan deretan nilai 1, 2, 6, 4, 5, 3, 6, 7 ke dalam pohon yang awalnya kosong. Setelah pohon terbentuk (dengan nilai duplikat 6 diabaikan sehingga tersisa 7 simpul unik), program menampilkan hasil penelusuran In-Order, Pre-Order, dan Post-Order, lalu mencetak nilai kedalaman maksimum (5), jumlah seluruh simpul (7), serta total penjumlahan seluruh nilai simpul (28).

Penjelasan Keseluruhan Program Unguided :
Program ini mengimplementasikan ADT Binary Search Tree secara modular menggunakan pemisahan file bstree.h, bstree.cpp, dan main.cpp untuk menyelesaikan seluruh kasus pada Latihan 1 hingga Latihan 3 Modul 10. Penerapan fungsi rekursif terbukti mempermudah proses penelusuran pohon dari berbagai urutan (In-Order menghasilkan urutan menaik 1 - 2 - 3 - 4 - 5 - 6 - 7, Pre-Order menampilkan struktur root terlebih dahulu, dan Post-Order menampilkan leaf terlebih dahulu) sekaligus menghitung properti struktural pohon secara ringkas dan akurat.

### Output Unguided  :

##### Output 1

![Screenshot Output Unguided 1](https://github.com/faarrreeeelll/Farel-Juliyandra-Restu-Hermawan_109082530038_Laprak-Semester-3/blob/main/MODUL10/output.png)

## Kesimpulan

Praktikum Modul 10 mengenai Tree (Bagian Pertama) memberikan pemahaman menyeluruh mengenai penerapan fungsi rekursif dan struktur data non-linear hierarkis dalam bahasa C++. Melalui implementasi Binary Search Tree (BST) berbasis pointer dinamis, setiap simpul terorganisasi secara otomatis berdasarkan aturan perbandingan nilai sehingga operasi pencarian, penyisipan, penghapusan, penelusuran (Pre-Order, In-Order, dan Post-Order), serta perhitungan kedalaman dan jumlah simpul dapat dilakukan secara terstruktur dan efisien.

## Referensi

[1] Tim Asisten Praktikum Struktur Data. (2024). Modul 10: Tree (Bagian Pertama). Bandung: Fakultas Informatika, Telkom University.
<br>[2] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[3] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.