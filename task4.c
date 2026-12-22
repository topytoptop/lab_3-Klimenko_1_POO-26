#include <stdio.h>
#include <stdlib.h>

enum DataType { INT, FLOAT, CHAR};

union DataValue 
{
    int i;
    float f;
    char c;
};

struct TaggedData 
{
    enum DataType type;
    union DataValue value;
};

void print_data(struct TaggedData *arr, int n) 
{
    for (int i = 0; i < n; i++) 
    {
        printf("Element %d: ", i);
        switch (arr[i].type) 
        {
            case INT:
                printf("int = %d\n", arr[i].value.i);
                break;
            case FLOAT:
                printf("float = %f\n", arr[i].value.f);
                break;
            case CHAR:
                printf("char = %c\n", arr[i].value.c);
                break;
        }
    }
}

int main(void) 
{
    int n;
    printf("How many elements? ");
    scanf("%d", &n);

    struct TaggedData *arr = malloc(n * sizeof(struct TaggedData));

    for (int i = 0; i < n; i++) 
    {
        int type;
        printf("Element %d type (0=int, 1=float, 2=char): ", i);
        scanf("%d", &type);
        arr[i].type = type;

        if (type == INT) 
        {
            printf("Value (int): ");
            scanf("%d", &arr[i].value.i);
        }
         else if (type == FLOAT) 
        {
            printf("Value (float): ");
            scanf("%f", &arr[i].value.f);
        } 
        else if (type == CHAR) {
            printf("Value (char): ");
            scanf(" %c", &arr[i].value.c);
        }
    }
    printf("\nData:\n");
    print_data(arr, n);

    free(arr);
    return 0;
}