#include <stdio.h>
#include <stdlib.h>
#include <string.h>

union Age 
{
    int years;
    char words[50];
};
struct Student 
{
    char name[50];
    int use_words;
    union Age age;
};

void print_data(struct Student *arr, int n) 
{
    int i;
    for (i = 0; i < n; i++) 
    {
        printf("Name: %s, ", arr[i].name);
        if (arr[i].use_words == 1) 
        {
            printf("Age: %d years\n", arr[i].age.years);
        } 
        else 
        {
            printf("Age: %s\n", arr[i].age.words);
        }
    }
}

int main(void) 
{
    int n, i, type;
    struct Student *arr;

    printf("How many students? ");
    scanf("%d", &n);
    getchar();

    arr = (struct Student *) malloc(n * sizeof(struct Student));

    for (i = 0; i < n; i++) 
    {
        printf("\nStudent %d:\n", i + 1);
        printf("Name: ");
        fgets(arr[i].name, 50, stdin);
        arr[i].name[strcspn(arr[i].name, "\n")] = 0;

        printf("Age type (1=number, 2=words): ");
        scanf("%d", &type);
        getchar();
        arr[i].use_words = type;

        if (type == 1) 
        {
            printf("Age (number): ");
            scanf("%d", &arr[i].age.years);
            getchar();
        } 
        else 
        {
            printf("Age (words): ");
            fgets(arr[i].age.words, 50, stdin);
            arr[i].age.words[strcspn(arr[i].age.words, "\n")] = 0;
        }
    }
    printf("\n--- Students ---\n");
    print_data(arr, n);

    free(arr);
    return 0;
}