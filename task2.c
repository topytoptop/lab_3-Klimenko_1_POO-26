#include <stdio.h>

union Bytes 
{
    unsigned long value;
    unsigned char bytes[sizeof(unsigned long)];
};
int main(void) 
{
    union Bytes b;
    b.value = 0x12345678;

    printf("Value: 0x%lX\n", b.value);
    printf("Bytes:\n");
    for (int i = 0; i < sizeof(unsigned long); i++) 
    {
        printf("Byte %d: 0x%02X\n", i, b.bytes[i]);
    }

    return 0;
}