#include<stdio.h>

int graph[10][10];
int visited[10];
int n;

void dfs(int current_node){
    int i;
    printf("%d ",current_node);
    visited[current_node]=1;
    for(i=0;i<n;i++){
        if(graph[current_node][i]==1 && visited[i]==0){
            dfs(i);
        }
    }
}

int queue[20],front=0,rear=-1;

void bfs(int v){
    int i;
    visited[v]=1;
    queue[++rear]=v;
    while(front<=rear){
        v=queue[front++];
        for(i=0;i<n;i++){
            if(graph[v][i] && !visited[i]){
                visited[i]=1;
                queue[++rear]=i;
            }
        }
    }
}

int main(){
    int i,j,start_node,choice;
    printf("1. dfs\n");
    printf("2. bfs\n");
    printf("enter choice: ");
    scanf("%d",&choice);
    printf("enter number of nodes: ");
    scanf("%d",&n);
    printf("enter adjacency matrix:\n");
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            scanf("%d",&graph[i][j]);
        }
    }
    for(i=0;i<n;i++){
        visited[i]=0;
    }
    printf("enter starting node: ");
    scanf("%d",&start_node);
    if(choice==1){
        printf("dfs traversal:\n");
        dfs(start_node);
    }
    else if(choice==2){
        printf("bfs traversal:\n");
        bfs(start_node);
        for(i=0;i<n;i++){
            if(visited[i]){
                printf("%d ",i);
            }
        }
    }
    else{
        printf("invalid choice\n");
    }
    printf("\n");
    return 0;
}