#include<stdio.h>
#include<stdlib.h>

#define MAX 100

int n;
int a[10][10],indegree[10];

void find_indegree(){
    int i,j,sum;
    for(j=0;j<n;j++){
        sum=0;
        for(i=0;i<n;i++){
            sum+=a[i][j];
        }
        indegree[j]=sum;
    }
}

void topology_dfs(){
    int i,u,v,t[10],s[10],top=-1,k=0;
    find_indegree();
    for(i=0;i<n;i++){
        if(indegree[i]==0){
            s[++top]=i;
        }
    }
    while(top!=-1){
        u=s[top--];
        t[k++]=u;
        for(v=0;v<n;v++){
            if(a[u][v]==1){
                indegree[v]--;
                if(indegree[v]==0){
                    s[++top]=v;
                }
            }
        }
    }
    if(k!=n){
        printf("no topological ordering possible, graph contains cycle\n");
        return;
    }
    printf("topological sequence (dfs):\n");
    for(i=0;i<k;i++){
        printf("%d ",t[i]);
    }
    printf("\n");
}

int adj[MAX][MAX];
int queue[MAX],front=-1,rear=-1;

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

void topology_source_removal(){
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
    printf("topological order (source removal):\n");
    for(i=1;i<=count;i++){
        printf("%d ",topo_order[i]);
    }
    printf("\n");
}

int main(){
    int i,j,choice;
    printf("1. topological sort dfs\n");
    printf("2. topological sort source removal\n");
    printf("enter choice: ");
    scanf("%d",&choice);
    printf("enter number of nodes: ");
    scanf("%d",&n);
    if(choice==1){
        printf("enter the adjacency matrix:\n");
        for(i=0;i<n;i++){
            for(j=0;j<n;j++){
                scanf("%d",&a[i][j]);
            }
        }
        topology_dfs();
    }
    else if(choice==2){
        topology_source_removal();
    }
    else{
        printf("invalid choice\n");
    }
    return 0;
}