#include "mapnodes.h"
#include <stdio.h>
#include <algorithm>

void create_adjGraph(padjgraph &g,int *adj_arr,int n,int e){
    for (int i = 0; i < n; i++)
    {
        g->nodes[i].data = i; 
        for (int j = 0; j < n; j++)
        {
            if (adj_arr[i*n+j] == 0 || adj_arr[i*n+j] == INF) continue;//值为0或INF则不创建边
            pArcNode tmp = new ArcNode;
            tmp->weight = adj_arr[i*n+j];//新建边的权值为邻接矩阵的数值
            tmp->adjvex = j;//相接的节点为j
            tmp->nextarc = g->nodes[i].first_arc;
            g->nodes[i].first_arc = tmp;   //头插法
        }
    }
    g->n = n;g->e = e;
}

void output_graph(padjgraph g){
    for (int i = 0; i < g->n; i++)//遍历邻接表数组（图的每个节点）
    {
        printf("%3d:  ",i);
        pArcNode p = g->nodes[i].first_arc;
        while (p)//遍历节点下和他邻接的节点
        {
            printf("%3d[%d]-> ",p->adjvex,p->weight);
            p = p->nextarc;
        }
        printf("\n");
    }
    
}

int visited[MaxSize] = {0};
void DFS(const padjgraph &g,int start){
    pArcNode p = g->nodes[start].first_arc;//p作为start节点邻接的节点
    visited[start] = 1;
    printf("%d",g->nodes[start].data);//访问start节点
    while (p)
    {
        if (visited[p->adjvex] == 0) DFS(g,p->adjvex);//如果邻接的节点未被访问，则访问，深搜；如果p节点周围没有可走的节点，那么在下一个循环中执行else
        else p = p->nextarc;//如果已被访问，则切换下一个节点
    }
}

void BFS(const padjgraph &g,int start){
    printf("\n");//输出与前面的分隔开
    for (int i = 0; i < g->n * g->n; i++)
    {
        visited[i] = 0;//初始化visited数组，防止数组被污染
    }
    int arr[MaxSize];//模拟队列
    pArcNode p = nullptr;
    int f = 0,r = 0;//队列的头、尾指针
    arr[r++] = start;
    printf("%d",start);//初始节点入队列并访问
    visited[start] = 1;
    if (!g->nodes[start].first_arc) {printf("this node does not adjective to others");return;}//判断初始节点是否有邻接节点
    while (f != r)
    {
        int f_val = arr[f++];//出队列
        p = g->nodes[f_val].first_arc;
        while (p)//遍历出队节点的邻接节点
        {
            if (visited[p->adjvex] == 0){
                arr[r++] = p->adjvex;//未访问的节点入队
                printf("%d",p->adjvex);
                visited[p->adjvex] = 1;//入队同时直接访问
            } 
            p = p->nextarc;
        }
    }
}

void quik_sort(edge E[],int n){
    int flag = rand()%(n-1);
    int i = 0,j = 0,k = n-1;
    while (true)
    {
        if (E[i].w <= E[flag].w)
        {
            edge tmp = E[j];  E[j++] = E[i];  E[i] = tmp;//swap(E[j++],E[i])
        }
        else {
            edge tmp = E[k]; 
        }
    }
    
}

void kruskal(int *adj_arr){

}