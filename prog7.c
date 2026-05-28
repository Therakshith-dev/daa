#include<stdio.h>
#include<string.h>

int max(int a,int b)
{
if(a>b)
{
return a;
}
else
{
return b;
}
}

int lcs(char X[],char Y[],int m,int n)
{
if(m==0 || n==0)
{
return 0;
}

if(X[m-1]==Y[n-1])
{
return 1+lcs(X,Y,m-1,n-1);
}
else
{
return max(lcs(X,Y,m,n-1),lcs(X,Y,m-1,n));
}
}

void main()
{
char X[100],Y[100];
int m,n;

printf("enter first string : ");
scanf("%s",X);

printf("enter second string : ");
scanf("%s",Y);

m=strlen(X);
n=strlen(Y);

printf("\nlength of lcs = %d\n",lcs(X,Y,m,n));
}

// prog7-lcs.c
