#include<stdio.h>
#include<time.h>
#include<stdlib.h>

int temp[50000];

void merge(int arr[],int low,int mid,int high){
    int i=low,j=mid+1,k=low;
    while(i<=mid && j<=high){
        if(arr[i]<=arr[j]){
            temp[k++]=arr[i++];
        }
        else{
            temp[k++]=arr[j++];
        }
    }
    while(i<=mid){
        temp[k++]=arr[i++];
    }
    while(j<=high){
        temp[k++]=arr[j++];
    }

    for(k=low;k<=high;k++){
        arr[k]=temp[k]; 
    }
}

void merge_sort(int arr[],int low,int high){
    if(low>=high){
        return;
    }
    int mid=(low+high)/2;
    merge_sort(arr,low,mid);
    merge_sort(arr,mid+1,high);
    merge(arr,low,mid,high);
}

int main(){
    int n,arr[50000],k;
    clock_t start_time,end_time;
    srand(time(NULL));
    double time_taken;
    printf("enter number of elements: ");
    scanf("%d",&n);
    for(k=0;k<n;k++){
        arr[k]=rand();
    }
    start_time=clock();
    merge_sort(arr,0,n-1);
    end_time=clock();
    time_taken=(double)(end_time-start_time)/CLOCKS_PER_SEC;
    for(k=0;k<n;k++){
        printf("%d\t",arr[k]);
    }
    printf("\ntime taken: %f seconds\n",time_taken);
    return 0;
}