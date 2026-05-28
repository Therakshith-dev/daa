#include<stdio.h>

int cost[10][10],visited[10];
int i,j,n,min,mincost=0;
int a,b,u,v,ne=1;

void main()
{
printf("enter number of nodes : ");
scanf("%d",&n);

printf("enter adjacency matrix : \n");

for(i=1;i<=n;i++)
{
for(j=1;j<=n;j++)
{
scanf("%d",&cost[i][j]);

if(cost[i][j]==0)
cost[i][j]=999;
}
}

visited[1]=1;

while(ne<n)
{
min=999;

for(i=1;i<=n;i++)
{
for(j=1;j<=n;j++)
{
if(cost[i][j]<min)
{
if(visited[i]!=0)
{
min=cost[i][j];

a=u=i;
b=v=j;
}
}
}
}

if(visited[u]==0 || visited[v]==0)
{
printf("\nedge %d : (%d %d) cost = %d",ne++,a,b,min);

mincost=mincost+min;

visited[b]=1;
}

cost[a][b]=999;
cost[b][a]=999;
}

printf("\nminimum cost = %d",mincost);
}
// prog8.c prim's algorithm 
