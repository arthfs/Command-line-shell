#include<stdio.h>
#include<stdlib.h>
int main()
{
    int n = 10;
    int* numbers  = calloc(n,sizeof(int));

    for (int i = 0;i<n;i++)

    {
        scanf("%d",&numbers[i]);
        if (numbers[i]%2 == 0) fprintf(stdout, "%d\n",numbers[i]);
        else 
        {
            fprintf(stderr,"%d\n",numbers[i]);
        }
    }

    free(numbers);
}