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