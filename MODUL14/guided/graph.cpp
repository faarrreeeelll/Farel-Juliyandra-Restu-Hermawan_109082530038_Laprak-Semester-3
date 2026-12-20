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
