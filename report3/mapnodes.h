#pragma once
#define MaxSize 1000
#define INF 32767

typedef struct Anode//边节点
{
    int adjvex;
    int weight;
    struct Anode *nextarc = nullptr;
}ArcNode, *pArcNode;

typedef struct Vnode//头节点
{
    int data;
    pArcNode first_arc = nullptr;
}VNode;

typedef struct //图的邻接表
{
    VNode nodes[MaxSize];
    int n = 0,e = 0;
}adjgraph, *padjgraph;

void create_adjGraph(padjgraph &g,int *adj_arr,int n,int e);
void output_graph(padjgraph g);
void DFS(const padjgraph &g,int start);
void BFS(const padjgraph &g,int start);

typedef struct 
{
    int u;//起点
    int v;//终点
    int w;//权值
}edge;
void quik_sort(edge E[],int n);
void kruskal(int *adj_arr,int n);
void outputpath(padjgraph &g,int dist[], int path[],int start);
void dijkstra(padjgraph &g,int start);