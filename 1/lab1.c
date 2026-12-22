#include <stdio.h>

int main()
{
    int num=0;
    int total =0;
    char name[100];

    printf("Enter your name: ");
    scanf("%99s", name);

    printf("Enter a number: ");
    scanf("%d", &num);

    for(int i=0; i<num+1; i++)
    {
        total= total+i;
    }

    FILE *file = fopen("log", "w");
    fprintf(file, "%s\n", name);
    fprintf(file, "%d\n", total);
    fclose(file);

    return 0;
}
