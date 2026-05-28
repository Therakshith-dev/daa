#include<stdio.h>
#include<limits.h>

int matrixchain(int p[],int n)
{
int m[20][20];
int i,j,k,L,q;

for(i=1;i<n;i++)
{
m[i][i]=0;
}

for(L=2;L<n;L++)
{
for(i=1;i<=n-L+1;i++)
{
j=i+L-1;

m[i][j]=INT_MAX;

for(k=i;k<=j-1;k++)
{
q=m[i][k]+m[k+1][j]+p[i-1]*p[k]*p[j];

if(q<m[i][j])
{
m[i][j]=q;
}
}
}
}

return m[1][n-1];
}

void main()
{
int arr[20],n,i;

printf("enter number of matrices : ");
scanf("%d",&n);

printf("enter dimensions array : ");

for(i=0;i<=n;i++)
{
scanf("%d",&arr[i]);
}

printf("\nminimum number of multiplications is %d\n",matrixchain(arr,n+1));
 
}

// prog6-matrixchain.c
