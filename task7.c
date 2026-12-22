#include <stdio.h>

struct Weather 
{
    int temperature : 7;
    unsigned int humidity : 7;
};

int main(void) 
{
    struct Weather w;
    int t;
    unsigned int h;

    printf("Temperature (-50 to 50): ");
    scanf("%d", &t);
    if (t < -50 || t > 50) 
    {
        printf("Out of range\n");
        return 1;
    }
    w.temperature = t;

    printf("Humidity (0 to 100): ");
    scanf("%u", &h);
    if (h > 100) 
    {
        printf("Out of range\n");
        return 1;
    }
    w.humidity = h;

    printf("Stored temperature: %d\n", w.temperature);
    printf("Stored humidity: %u\n", w.humidity);
    printf("sizeof(struct Weather) = %lu\n", sizeof(struct Weather));

    return 0;
}