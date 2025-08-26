#include <stdio.h>

void print_bits(int a)
{
    int a_temp = a;
    for (int i = 0; i <= (sizeof(int) * 8); i++)
    {
        printf("%d", (a_temp & 1));
        a_temp = a_temp >> 1;
    }

    printf("\n");
    a_temp = a;
    for (int i = 0; i <= (sizeof(int) * 8 - 1); i++)
    {
        printf("%d", (a_temp >> i) & 1);
    }
}

int main()
{
    printf("sizeof %d\n", sizeof(int));
    printf("sizeof %d\n", sizeof(unsigned int));
    unsigned int a = 51;
    printf("a = %u -> ", a);
    print_bits(a);
    return 0;
}