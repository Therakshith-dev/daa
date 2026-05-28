#include<stdio.h>

int graph[10][10];
int visited[10];
int number_of_nodes;

void dfs(int current_node)
{
int i;

printf("%d ",current_node);

visited[current_node]=1;

for(i=0;i<number_of_nodes;i++)
{
if(graph[current_node][i]==1 && visited[i]==0)
{
dfs(i);
}
}
}

int main()
{
int i,j,start_node;

printf("enter number of nodes : ");
scanf("%d",&number_of_nodes);

printf("enter adjacency matrix : \n");

for(i=0;i<number_of_nodes;i++)
{
for(j=0;j<number_of_nodes;j++)
{
scanf("%d",&graph[i][j]);
}
}

for(i=0;i<number_of_nodes;i++)
{
visited[i]=0;
}

printf("enter starting node : ");
scanf("%d",&start_node);

printf("dfs traversal : ");

dfs(start_node);

return 0;
}