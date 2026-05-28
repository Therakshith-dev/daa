#include<stdio.h>
#include<stdlib.h>

#define MAX 100

int n;
int adj[MAX][MAX];
int queue[MAX],front=-1,rear=-1;

void insert_queue(int v);
int delete_queue();
int is_empty();
int get_indegree(int v);
void create_graph();

int main(){
    int i,v,count=0,topo_order[MAX],indeg[MAX];
    create_graph();
    for(i=0;i<n;i++){
        indeg[i]=get_indegree(i);
        if(indeg[i]==0){
            insert_queue(i);
        }
    }
    while(!is_empty() && count<n){
        v=delete_queue();
        topo_order[++count]=v;
        for(i=0;i<n;i++){
            if(adj[v][i]==1){
                adj[v][i]=0;
                indeg[i]--;
                if(indeg[i]==0){
                    insert_queue(i);
                }
            }
        }
    }
    if(count<n){
        printf("no topological ordering possible, graph contains cycle\n");
        exit(1);
    }
    printf("topological order:\n");
    for(i=1;i<=count;i++){
        printf("%d ",topo_order[i]);
    }
    printf("\n");
    return 0;
}

void insert_queue(int vertex){
    if(rear==MAX-1){
        printf("queue overflow\n");
    }
    else{
        if(front==-1){
            front=0;
        }
        rear++;
        queue[rear]=vertex;
    }
}

int is_empty(){
    if(front==-1 || front>rear){
        return 1;
    }
    return 0;
}

int delete_queue(){
    int del_item;
    if(front==-1 || front>rear){
        printf("queue underflow\n");
        exit(1);
    }
    else{
        del_item=queue[front];
        front++;
        return del_item;
    }
}

int get_indegree(int v){
    int i,in_deg=0;
    for(i=0;i<n;i++){
        if(adj[i][v]==1){
            in_deg++;
        }
    }
    return in_deg;
}

void create_graph(){
    int i,max_edges,origin,destin;
    printf("enter number of vertices: ");
    scanf("%d",&n);
    max_edges=n*(n-1);
    for(i=1;i<=max_edges;i++){
        printf("enter edge %d (-1 -1 to quit): ",i);
        scanf("%d %d",&origin,&destin);
        if(origin==-1 && destin==-1){
            break;
        }
        if(origin>=n || destin>=n || origin<0 || destin<0){
            printf("invalid edge\n");
            i--;
        }
        else{
            adj[origin][destin]=1;
        }
    }
}