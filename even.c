#include<stdio.h>

int main()
{
    int a;
    scanf("%d",&a);
    int b = a%2 == 0? 4 : 3;
    fprintf(stdout,"%d\n",b);
    return 0;
}