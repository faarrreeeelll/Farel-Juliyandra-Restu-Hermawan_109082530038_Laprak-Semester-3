# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>

<p align="center">Farel Juliyandra Restu Hermawan - 109082530038</p>

## Dasar Teori

Graph merupakan struktur data non-linear yang didefinisikan sebagai himpunan tidak kosong dari simpul (*node* atau *vertex*) dan garis penghubung (*edge*). Contoh sederhana penerapan graph adalah hubungan antara lokasi kost dengan Common Lab sebagai *vertex*, sedangkan jalan yang menghubungkan keduanya merupakan *edge*. Berdasarkan arah hubungannya, graph terbagi menjadi dua jenis utama, yaitu *Directed Graph* (graph berarah) dan *Undirected Graph* (graph tidak berarah). Pada graph berarah, keterhubungan dari simpul A ke simpul B tidak otomatis membentuk hubungan dari B ke A; struktur ini sering diterapkan pada persoalan *Topological Sort* untuk mengubah keterurutan parsial menjadi keterurutan linear, misalnya melalui representasi list *Leader* dan *Trailer*. Sebaliknya, pada graph tidak berarah, dua simpul yang dihubungkan oleh sebuah *edge* otomatis saling bertetangga secara bolak-balik, dan setiap *edge* juga dapat diberi nilai beban (*weight*) seperti jarak atau biaya.

Secara implementasi, graph dapat direpresentasikan menggunakan Matriks Ketetanggaan (*Adjacency Matrix*) maupun *Multi Linked List* (*Adjacency List*). Representasi *Adjacency Matrix* memanfaatkan array 2 dimensi berukuran $n \times n$ yang bersifat statis, dengan nilai 1 untuk simpul bertetangga dan 0 untuk tidak bertetangga. Sementara itu, representasi *Multi Linked List* bersifat dinamis berbasis pointer sehingga lebih fleksibel terhadap penambahan maupun penghapusan data. Pada struktur multilist, list induk (`ElmNode`) menyimpan informasi simpul, penanda kunjungan (`visited`), pointer menuju daftar sisi (`firstEdge`), dan pointer ke simpul berikutnya (`Next`), sedangkan list anak (`ElmEdge`) menyimpan alamat simpul tujuan (`Node`) dan pointer ke *edge* berikutnya (`Next`).

Operasi-operasi dasar dan metode penelusuran pada Graph meliputi:
1. Create Graph, Alokasi, dan Insert Node: Menginisialisasi pointer awal (`First`/`first`) menjadi `NULL`, mengalokasikan memori dinamis untuk elemen simpul (`ElmNode`) maupun sisi (`ElmEdge`), serta menambahkan simpul baru ke dalam list induk.
2. Connect Node, Disconnect Node, dan Delete Node: Menghubungkan dua simpul dengan menambahkan elemen *edge* (satu arah untuk graph berarah, atau bolak-balik dua arah untuk graph tidak berarah), memutus tautan *edge* antar simpul, serta menghapus sebuah simpul beserta seluruh *edge* yang terkait dengannya agar tidak terjadi kebocoran memori (*memory leak*).
3. Penelusuran *Breadth First Search* (BFS): Metode penelusuran melebar yang dimulai dari simpul awal (*root*), lalu mengunjungi seluruh simpul tetangga pada kedalaman (*depth*) yang sama dari kiri ke kanan sebelum turun ke kedalaman berikutnya dengan memanfaatkan struktur data *Queue* (FIFO) dan status `visited`.
4. Penelusuran *Depth First Search* (DFS): Metode penelusuran mendalam yang mengunjungi simpul awal lalu terus masuk ke cabang atau tetangga yang belum dikunjungi hingga tidak ada lagi jalur baru sebelum melakukan *backtrack*, dengan memanfaatkan struktur data *Stack* (LIFO) maupun rekursi.

## Guided

1. ### Implementasi Graph Tidak Berarah Menggunakan Multi Linked List (Operasi Delete, BFS, dan DFS)
### A. File Header (graph.h)

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```
File header ini mendefinisikan Struktur Data Abstrak (ADT) *Graph* tidak berarah menggunakan representasi *Multi Linked List*. Di dalamnya dideklarasikan tipe data `infoGraph` bertipe `char`, struktur simpul induk `ElmNode` yang menyimpan atribut `info`, `visited`, `firstEdge`, dan `Next`, struktur sisi `ElmEdge` yang menyimpan pointer `Node` tujuan dan `Next`, struktur `Graph` dengan pointer awal `First`, serta prototipe seluruh primitif mulai dari pembentukan graf, penyisipan, penghubungan, penghapusan, hingga penelusuran BFS dan DFS.

### B. File Implementasi (graph.cpp)

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}


void PrintInfoGraph(Graph G)
{
    adrNode bantuNode = G.First;
    
    while (bantuNode != NULL)
    {
        cout << bantuNode->info << " : ";

        adrEdge bantuEdge = bantuNode->firstEdge;
        
        if (bantuEdge == NULL)
        {
            cout << "Tidak memiliki hubungan";
        }

        while (bantuEdge != NULL)
        {
            cout << bantuEdge->Node->info;

            if (bantuEdge->Next != NULL)
            {
                cout << " -> ";
            }

            bantuEdge = bantuEdge->Next;
        }
        
        cout << endl;

        bantuNode = bantuNode->Next;
    }
}
    void DisconnectNode(adrNode node1, adrNode node2)
    {
        if (node1 != NULL && node2 != NULL)
        {
            // Hapus edge dari node1 ke node2
            adrEdge edgeBantu = node1->firstEdge;
            adrEdge PrevE = NULL;
            while (edgeBantu != NULL && edgeBantu->Node != node2)
            {
                PrevE = edgeBantu;
                edgeBantu = edgeBantu->Next;
            }
            {
                if (edgeBantu->Node != NULL)
                {
                    if (PrevE == NULL)
                    {
                        node1->firstEdge = edgeBantu->Next; // Hapus first edge
                    }
                    else
                    {
                        PrevE->Next = edgeBantu->Next; // Hapus edge di tengah
                    }
                    delete edgeBantu; // Dealokasi edge
                }
            }
        }    
    }
    
    void DeleteNode(Graph &G, infoGraph X)
    {
        adrNode nodeHapus = FindNode(G, X);
        if (nodeHapus == NULL)
        {
            cout << "Node tidak ditemukan!" << endl;
            return;
        }
    
        adrNode nodeLainnya = G.First;
        while (nodeLainnya != NULL)
        {
            DisconnectNode(nodeLainnya, nodeHapus);
            nodeLainnya = nodeLainnya->Next;
        }
        
        adrEdge edgeBantu = nodeHapus->firstEdge;
        while (edgeBantu != NULL)
        {
            adrEdge tempE = edgeBantu;
            edgeBantu = edgeBantu->Next;
            delete tempE; // Dealokasi semua edge dari node yang dihapus
        }
        nodeHapus->firstEdge = NULL;
    
        if (G.First == nodeHapus)
        {
            G.First = nodeHapus->Next; // Hapus first node
        }
        else
        {
            adrNode nodeBantu = G.First;
            while (nodeBantu->Next != NULL && nodeBantu->Next != nodeHapus)
            {
                nodeBantu = nodeBantu->Next;
            }
            nodeBantu->Next = nodeHapus->Next; // Hapus node di tengah
        }
    
        delete nodeHapus; // Dealokasi node
    }
    
    // Reset status visited sebelum traversal
    void ResetVisited(Graph &G)
    {
        adrNode nodeReset = G.First;
        while (nodeReset != NULL)
        {
            nodeReset->visited = 0;
            nodeReset = nodeReset->Next;
        }
    }
    
    // traversal Breadth First Search / BFS (Menggunakan Queue)
    void PrintBFS(Graph G, infoGraph StartInfo)
    {
        ResetVisited(G);
        adrNode StartNode = FindNode(G, StartInfo);
    
        if (StartNode == NULL)
            return;
    
        queue<adrNode> Qyu;
    
        // Enqueue start
        Qyu.push(StartNode);
        StartNode->visited = 1;
    
        cout << "BFS Traversal: ";
        while (!Qyu.empty())
        {
            adrNode nodeBantu = Qyu.front();
            Qyu.pop();
            cout << nodeBantu->info << " ";
    
            // Cek semua tetangga atau edge nya
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    edgeBantu->Node->visited = 1;
                    Qyu.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
        cout << endl;
    }
    
    // Traversal Depth First Search / DFS (Menggunakan Stack)
    void PrintDFS(Graph G, infoGraph StartInfo)
    {
        ResetVisited(G);
        adrNode StartNode = FindNode(G, StartInfo);
    
        if (StartNode == NULL)
            return;
    
        stack<adrNode> Stak;
    
        Stak.push(StartNode);
    
        cout << "DFS Traversal: ";
        while (!Stak.empty())
        {
            adrNode nodeBantu = Stak.top();
            Stak.pop();
    
            if (nodeBantu->visited == 0)
            {
                nodeBantu->visited = 1;
                cout << nodeBantu->info << " - ";
                // masukkan tetangga ke stack
                adrEdge edgeBantu = nodeBantu->firstEdge;
                while (edgeBantu != NULL)
                {
                    if (edgeBantu->Node->visited == 0)
                    {
                        Stak.push(edgeBantu->Node);
                    }
                    edgeBantu = edgeBantu->Next;
                }
            }
        }
        cout << endl;
    }
```
File implementasi ini merealisasikan seluruh primitif ADT *Graph* pada `graph.h`. Penyisipan simpul (`InsertNode`) menggunakan konsep *insert last*, sedangkan `ConnectNode` menambahkan sisi dua arah menggunakan *insert first* sehingga urutan tetangga pada `PrintInfoGraph` tampil berlawanan dari urutan pemanggilan. Pada prosedur `DisconnectNode`, program menelusuri daftar sisi `node1` untuk mencari *edge* yang mengarah ke `node2`, lalu memeriksa kondisi `if (edgeBantu->Node != NULL)` sebelum memutus tautan dan mendealokasikan *edge*. Pada `DeleteNode`, seluruh tautan dari node lain ke node target diputus terlebih dahulu melalui `DisconnectNode`, diikuti dealokasi seluruh *edge* milik node target, baru node tersebut dilepas dari list induk. Adapun `PrintBFS` memanfaatkan `std::queue` dan menandai `visited = 1` saat simpul dimasukkan ke antrean, sedangkan `PrintDFS` memanfaatkan `std::stack` secara iteratif.

### C. File Driver (main.cpp)

```C++
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    
    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
File driver utama Guided menyimulasikan pembentukan *graph* tidak berarah dengan enam simpul (`A` hingga `F`) dan delapan *edge*. Program mencetak representasi *adjacency list* beserta hasil penelusuran BFS dan DFS dari simpul `A`, kemudian menghapus simpul `E` menggunakan `DeleteNode`, memverifikasi penghapusan melalui `FindNode`, serta mencetak ulang *adjacency list* dan hasil traversal terbaru setelah simpul `E` dihapus.

Penjelasan Keseluruhan Program Guided :
Program Guided mendemonstrasikan implementasi lengkap *Graph* tidak berarah berbasis *Multi Linked List* secara modular di C++. Selain mengelola penyisipan dan penelusuran simpul menggunakan *Queue* (BFS) dan *Stack* (DFS) dengan bantuan `ResetVisited`, program ini juga menyertakan prosedur pemutusan *edge* dan penghapusan simpul beserta seluruh *edge* terkait sebelum membebaskan memori simpul target.

## Unguided

1. ### Latihan 1, 2, dan 3 (ADT Graph Tidak Berarah, Penelusuran DFS, dan Penelusuran BFS)
### A. File Header (graph.h)

```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

// Fungsi & prosedur pendukung
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph &G);

// Primitif ADT Graph sesuai modul (Latihan 1-3)
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif // GRAPH_H_INCLUDED
```
File header ini mendefinisikan ADT *Graph* tidak berarah sesuai spesifikasi Latihan 1, 2, dan 3 pada Modul 14. Penyesuaian dilakukan pada beberapa salah ketik di modul, yaitu tipe `adrEdge` diubah menjadi pointer ke `ElmEdge` (bukan `ElmNode`) dan parameter `InsertNode` menggunakan tipe `infoGraph` (bukan `infotype`). Selain primitif inti (`CreateGraph`, `InsertNode`, `ConnectNode`, `PrintInfoGraph`, `PrintDFS`, dan `PrintBFS`), ditambahkan fungsi pendukung `AllocateNode`, `AllocateEdge`, `FindNode`, dan `ResetVisited`.

### B. File Implementasi (graph.cpp)

```C++
#include "graph.h"
#include <queue>

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge P = new ElmEdge;
    P->Node = N;
    P->Next = NULL;
    return P;
}

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

// Menambahkan edge satu arah di akhir daftar (insert last)
static void addEdge(adrNode from, adrNode to) {
    if (from == NULL || to == NULL) return;

    // Cegah duplikasi edge
    adrEdge cek = from->firstEdge;
    while (cek != NULL) {
        if (cek->Node == to) return;
        cek = cek->Next;
    }

    adrEdge E = AllocateEdge(to);
    if (from->firstEdge == NULL) {
        from->firstEdge = E;
    } else {
        adrEdge Q = from->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        // Graph tidak berarah: hubungkan dua arah (N1 <-> N2)
        addEdge(N1, N2);
        addEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " -> ";
        adrEdge E = P->firstEdge;
        if (E == NULL) {
            cout << "(tidak ada edge)";
        } else {
            while (E != NULL) {
                cout << E->Node->info;
                if (E->Next != NULL) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// Helper rekursif untuk Latihan 2 (DFS)
static void DFSHelper(adrNode N) {
    if (N == NULL || N->visited == 1) return;

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFSHelper(E->Node);
        }
        E = E->Next;
    }
}

// Latihan 2: Penelusuran Depth First Search (DFS)
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    DFSHelper(N);
    cout << endl;
}

// Latihan 3: Penelusuran Breadth First Search (BFS)
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);

    queue<adrNode> Q;
    Q.push(N);

    while (!Q.empty()) {
        adrNode x = Q.front();
        Q.pop();

        if (x->visited == 0) {
            x->visited = 1;
            cout << x->info << " ";

            adrEdge E = x->firstEdge;
            while (E != NULL) {
                if (E->Node->visited == 0) {
                    Q.push(E->Node);
                }
                E = E->Next;
            }
        }
    }
    cout << endl;
}
```
File implementasi ini merealisasikan seluruh fungsi dan prosedur pada `graph.h`. Fungsi bantu internal `addEdge` menyisipkan *edge* dengan konsep *insert last* disertai pengecekan duplikasi agar urutan ketetanggaan sesuai dengan urutan pemanggilan pada `main.cpp`. Karena graph bersifat tidak berarah, `ConnectNode` memanggil `addEdge` secara dua arah (`N1 -> N2` dan `N2 -> N1`). Pada Latihan 2, `PrintDFS` memanggil fungsi rekursif `DFSHelper` setelah mereset seluruh atribut `visited`, sedangkan pada Latihan 3 (yang pada teks perintah modul tertulis "DFS" tetapi deklarasi prosedurnya adalah `PrintBFS`), `PrintBFS` menggunakan `std::queue` untuk menelusuri graf secara melebar per kedalaman.

### C. File Driver (main.cpp)

```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    // Menyisipkan node A sampai H sesuai Gambar 14-14
    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    // Mengambil alamat masing-masing node (node 'G' dinamai Gnode agar tidak bentrok dengan Graph G)
    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    // Menghubungkan node sesuai Gambar 14-14 (Graph tidak berarah)
    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    // Menampilkan representasi multilist (adjacency list) Graph
    cout << "=== Representasi Graph (Adjacency List) ===" << endl;
    PrintInfoGraph(G);

    // Latihan 2: Penelusuran DFS mulai dari node A
    cout << "\n=== Hasil Penelusuran DFS (start A) ===" << endl;
    PrintDFS(G, A);

    // Latihan 3: Penelusuran BFS mulai dari node A
    cout << "\n=== Hasil Penelusuran BFS (start A) ===" << endl;
    PrintBFS(G, A);

    return 0;
}
```
File driver utama Unguided membangun graf delapan simpul (`A` hingga `H`) dengan sepuluh *edge* tidak berarah sesuai ilustrasi **Gambar 14-14** pada modul (variabel pointer simpul `'G'` dinamai `Gnode` agar tidak bentrok dengan variabel `Graph G`). Program menampilkan representasi *adjacency list* melalui `PrintInfoGraph(G)`, dilanjutkan pengujian penelusuran DFS mulai dari simpul `A` (`PrintDFS(G, A)`) dan penelusuran BFS mulai dari simpul `A` (`PrintBFS(G, A)`).

Penjelasan Keseluruhan Program Unguided :
Program Unguided Modul 14 menyatukan penyelesaian Latihan 1, Latihan 2, dan Latihan 3 ke dalam satu ADT *Graph* tidak berarah berbasis *Multi Linked List* yang modular (`graph.h`, `graph.cpp`, dan `main.cpp`). Penggunaan *insert last* pada daftar sisi dan pemanggilan `ResetVisited` di awal setiap traversal menghasilkan representasi ketetanggaan yang rapi serta urutan kunjungan DFS `A B D H E F C G` (sesuai Gambar 14-13) dan BFS `A B C D E F G H` (sesuai Gambar 14-12) tanpa ada konflik antar penelusuran.

### Output Unguided  :

##### Output 1

![Screenshot Output Unguided 1](https://github.com/faarrreeeelll/Farel-Juliyandra-Restu-Hermawan_109082530038_Laprak-Semester-3/blob/main/MODUL14/outputunguided.png)

## Kesimpulan

Praktikum Modul 14 mengenai Graph memberikan pemahaman mengenai pemodelan dan implementasi struktur data non-linear untuk merepresentasikan keterhubungan antar-simpul (*vertex*) dan sisi (*edge*) menggunakan *Multi Linked List* dalam bahasa C++. Melalui pengerjaan program Guided dan Unguided secara modular, operasi pembentukan graf, penyisipan simpul, penghubungan sisi dua arah, penghapusan simpul beserta *edge* terkait, serta metode penelusuran *Depth First Search* (DFS) dan *Breadth First Search* (BFS) dapat diimplementasikan dengan terstruktur.

## Referensi

[1] Tim Asisten Praktikum Struktur Data. (2024). Modul 14: Graph. Bandung: Fakultas Informatika, Telkom University.
<br>[2] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[3] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.