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
        printf("^\n");
    }
    
}

int visited[MaxSize] = {0};
void DFS(const padjgraph &g,int start){
    pArcNode p = g->nodes[start].first_arc;//p作为start节点邻接的节点
    visited[start] = 1;
    printf("%d ",g->nodes[start].data);//访问start节点
    while (p)
    {
        if (visited[p->adjvex] == 0) DFS(g,p->adjvex);//如果邻接的节点未被访问，则访问，深搜；如果p节点周围没有可走的节点，那么在下一个循环中执行else
        else p = p->nextarc;//如果已被访问，则切换下一个节点
    }
}

void BFS(const padjgraph &g,int start){
    for (int i = 0; i < g->n; i++)
    {
        visited[i] = 0;//初始化visited数组，防止数组被污染
    }
    int arr[MaxSize];//模拟队列
    pArcNode p = nullptr;
    int f = 0,r = 0;//队列的头、尾指针
    arr[r++] = start;
    printf("%d ",start);//初始节点入队列并访问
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
                printf("%d ",p->adjvex);
                visited[p->adjvex] = 1;//入队同时直接访问
            } 
            p = p->nextarc;
        }
    }
}

void quik_sort(edge E[],int n){//三路快排
    if (n <=1)
    {
        return;
    }
    edge pivot = E[rand()%(n-1)];
    int i = 0,j = 0,k = n;
    while (i < k)
    {
        if (E[i].w < pivot.w)
        {
            std::swap(E[i++],E[j++]);
        }
        else if (E[i].w > pivot.w){
            std::swap(E[i],E[--k]);
        }
        else i++;
    }
    quik_sort(E,j);
    quik_sort(E+k,n-k);
}

void kruskal(int *adj_arr,int n){
    edge E[MaxSize];
    int E_index = 0;
    for (int i = 0; i < n; i++)//遍历邻接矩阵数组，存入edge数组E
    {
        for (int j = i; j < n; j++)
        {
            if (adj_arr[i*n+j] != 0 && adj_arr[i*n+j] != INF)
            {
                E[E_index].w = adj_arr[i*n+j];
                E[E_index].u = i;
                E[E_index].v = j;E_index++;
            }
        }
    }
    quik_sort(E,E_index);//将E排序
    int vset[MaxSize] = {1};
    for (int i = 0; i < n; i++)
        vset[i] = i;//初始化辅助数组，记录顶点所在连通分量的编号
    int count_ = 1;//记录边数
    for (int i = 0;i < E_index && count_ < n; i++)//从数组E中寻找生成边
    {
        int u1 = E[i].u, v1 = E[i].v, sn1 = vset[u1], sn2 = vset[v1];
        if (sn1 != sn2)//如果起点和终点连通分量不同，则作为生成边
        {
            printf("(%d,%d):%d\n",u1,v1,E[i].w);//输出
            count_++;
            for (int j = 0; j < n; j++)//对vset数组进行更新
            {
                if (vset[j] == sn2) vset[j] = sn1;
            }
        }
    }
    
}

void outputpath(padjgraph &g,int dist[], int path[],int start){
    int out_path[MaxSize] = {0}, r = 0;//模拟栈
    for (int i = 0; i < g->n; i++)//输出start到所有点最短路径
    {
        r = 0;
        if (i == start) continue;//跳过自己
        printf("the shortest length of path from %d to %d:  %d\tpath:%d",start,i,dist[i],start);
        int front = path[i];
        out_path[r++] = i;
        while (front != start && front != -1)
        {
            out_path[r++] = front;//front不等于起点则入栈
            front = path[front];//更新front
        }
        for (int j = r; j > 0; j--)//输出栈中的内容
        {
            printf(",%d",out_path[--r]);
        }
        printf("\n");
    }
    
}

void dijkstra(padjgraph &g,int start){
    int dist[g->n],path[g->n] ,S[g->n] ;
    for (int i = 0; i < g->n; i++){ dist[i]=INF; path[i]=-1; S[i]=0; }
    pArcNode p = g->nodes[start].first_arc;//取起点的邻接点
    S[start] = 1;path[start] = start;//初始化三个数组
    while (p){
        dist[p->adjvex] = p->weight;
        path[p->adjvex] = start;
        p = p->nextarc;
    }
    for (int i = 0; i < g->n-1; i++)
    {
        int mini = INF, u = 0;
        for (int j = 0; j < g->n; j++)//找到不在S中距离最短的顶点
        {
            if (S[j] == 0 && dist[j] < mini)
            {
                u = j; mini = dist[j];
            }
        }
        S[u] = 1;//找到，将其放入S
        p = g->nodes[u].first_arc;
        while (p)
        {
            int new_w = dist[u]+p->weight;
            if (!S[p->adjvex] && new_w < dist[p->adjvex])
            {
                dist[p->adjvex] = new_w;
                path[p->adjvex] = u;
            }
            p = p->nextarc;
        }
        
    }
    outputpath(g,dist,path,start);
}