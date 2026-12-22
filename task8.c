#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum DataType { INT, FLOAT, STRING };
union Data 
{
    int i;
    float f;
    char s[50];
};
struct Entry 
{
    enum DataType type;
    union Data value;
};

void print_entry(struct Entry *e) 
{
    switch (e->type) 
    {
        case INT:
            printf("int = %d\n", e->value.i);
            break;
        case FLOAT:
            printf("float = %f\n", e->value.f);
            break;
        case STRING:
            printf("string = %s\n", e->value.s);
            break;
    }
}
int main(void) 
{
    struct Entry e;
    int type;
    printf("Choose type (0=int, 1=float, 2=string): ");
    scanf("%d", &type);
    getchar();

    if (type < 0 || type > 2) 
    {
        printf("Invalid type\n");
        return 1;
    }

    e.type = (enum DataType)type;

    if (type == INT)
    {
        printf("Enter int value: ");
        scanf("%d", &e.value.i);
    } 
    else if (type == FLOAT) 
    {
        printf("Enter float value: ");
        scanf("%f", &e.value.f);
    } 
    else 
    {
        printf("Enter string value: ");
        fgets(e.value.s, 50, stdin);
        e.value.s[strcspn(e.value.s, "\n")] = 0;
    }
    printf("Stored value: ");
    print_entry(&e);
    return 0;
}