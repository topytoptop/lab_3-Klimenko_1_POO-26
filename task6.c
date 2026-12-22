#include <stdio.h>

enum State { STOP, START, PAUSE};

void print_state(enum State s) 
{
    switch (s) 
    {
        case STOP:
            printf("State: STOP\n");
            break;
        case START:
            printf("State: START\n");
            break;
        case PAUSE:
            printf("State: PAUSE\n");
            break;
    }
}
int main(void) 
{
    enum State current = STOP;
    int choice;

    printf("Initial state:\n");
    print_state(current);

    while (1) 
    {
        printf("\nChange state (0=STOP, 1=START, 2=PAUSE, 3=exit): ");
        scanf("%d", &choice);
        getchar();

        if (choice == 3) 
        {
            break;
        }

        if (choice == 0 || choice == 1 || choice == 2) 
        {
            current = (enum State)choice;
            print_state(current);
        } 
        else 
        {
            printf("Invalid choice\n");
        }
    }
    printf("\nFinal state:\n");
    print_state(current);
    return 0;
}