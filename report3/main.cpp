#include "mapnodes.h"
#include <stdio.h>
#include <windows.h>
#define INF 32767

int adj_arr[7][7] = 
{{0,28,INF,INF,INF,10,INF},
 {28,0,16,INF,INF,INF,14},
 {INF,16,0,12,INF,INF,INF},
 {INF,INF,12,0,22,INF,18},
 {INF,INF,INF,22,0,25,24},
 {10,INF,INF,INF,25,0,INF},
 {INF,14,INF,18,24,INF,0}};
int main(){
    adjgraph g;padjgraph p = &g;
    create_adjGraph(p,adj_arr[0],7,9);
    output_graph(p);
    DFS(p,0);
    BFS(p,0);
    kruskal(adj_arr[0],7);
    dijkstra(p,0);
    system("pause");
    return 0;
}