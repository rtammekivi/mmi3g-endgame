/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
void swapBytes(char *first, char *second, int size) __asm__("FUN_09388da4");
void swapShorts(char *first, char *second, int size) __asm__("FUN_09388dd8");
void swapWords(char *first, char *second, int size) __asm__("FUN_09388e0c");

void swapBytes(char *first, char *second, int size)
{
    do {
        size -= sizeof(char);
        char value = *(char *)(first + size);
        char other = *(char *)(second + size);
        *(char *)(second + size) = value;
        *(char *)(first + size) = other;
    } while (size > 0);
}

void swapShorts(char *first, char *second, int size)
{
    do {
        size -= sizeof(short);
        short value = *(short *)(first + size);
        short other = *(short *)(second + size);
        *(short *)(second + size) = value;
        *(short *)(first + size) = other;
    } while (size > 0);
}

void swapWords(char *first, char *second, int size)
{
    do {
        size -= sizeof(int);
        int value = *(int *)(first + size);
        int other = *(int *)(second + size);
        *(int *)(second + size) = value;
        *(int *)(first + size) = other;
    } while (size > 0);
}
