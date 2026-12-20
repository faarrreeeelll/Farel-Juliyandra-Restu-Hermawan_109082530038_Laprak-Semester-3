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