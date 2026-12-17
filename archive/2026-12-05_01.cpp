#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int compare(const void*a,const void*b) {
    return strcmp((char*)a,(char*)b);
}

void mysort(void *arr,int n,size_t size,int (*compare)(const void*,const void*)) {
    if (n < 2 || size == 0) return;
    char* temp=(char*)malloc(size);
    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-i-1;j++) {
            char* a=(char*)arr+j*size;
            char* b=(char*)arr+(j+1)*size;
            if (compare(a,b)>0) {
                memcpy(temp,a,size);
                memcpy(a,b,size);
                memcpy(b,temp,size);

            }
        }
    }
    free(temp);
}

int main() {
    int n;
    if (scanf("%d",&n)!=1)
        return 0;
    char (*arr)[1000]=(char (*)[1000])malloc(sizeof(*arr)*n);
    for (int i=0;i<n;i++) {
        scanf("%s",arr[i]);
    }
    mysort(arr,n,sizeof(arr[0]),compare);
    for (int i=0;i<n;i++) {
        printf("%s\n",arr[i]);
    }
    free(arr);
    return 0;
}
