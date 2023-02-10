#include<stdio.h>

int main()
{
    int ii = 10;
    int *ptr = (int*)ii;
    long  jj = (long long)ptr;
    printf("%d",ptr);
    return 0;
}