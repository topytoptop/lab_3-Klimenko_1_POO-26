#include <stdio.h>

union Data 
{
    int i;
    float f;
    char c;
};
int main(void) 
{
    union Data data;
    union Data *ptr = &data;

    ptr->i = 42;
    printf("i = %d\n", ptr->i);

    ptr->f = 3.14f;
    printf("f = %f\n", ptr->f);

    ptr->c = 'A';
    printf("c = %c\n", ptr->c);

    printf("sizeof(union Data) = %lu\n", sizeof(union Data));

    return 0;
}