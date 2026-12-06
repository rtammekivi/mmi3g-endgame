/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int mapResult0849f924(char *self, int a, int b) __asm__("FUN_0849f924");
int mapResult084a7284(char *self, int a, int b) __asm__("FUN_084a7284");
int mapResult084bcea0(char *self, int a, int b) __asm__("FUN_084bcea0");
int mapResult084a0c5c(char *self, int a, int b) __asm__("FUN_084a0c5c");

int mapResult0849f924(char *self, int a, int b)
{
    if (b == 0)
        return a;
    if (b == 2)
        return 1;
    return 5;
}

int mapResult084a7284(char *self, int a, int b)
{
    if (b == 0)
        return a;
    if (b == 2)
        return 1;
    return 5;
}

int mapResult084bcea0(char *self, int a, int b)
{
    if (b == 0)
        return a;
    if (b == 2)
        return 1;
    return 5;
}

int mapResult084a0c5c(char *self, int a, int b)
{
    if (b == 0)
        return a;
    if (b == 2)
        return 3;
    return 1;
}

int mapResult08486f7c(char *self, const int *a, int b) __asm__("FUN_08486f7c");
int mapResult0849e4c8(char *self, int a, int b) __asm__("FUN_0849e4c8");

int mapResult08486f7c(char *self, const int *a, int b)
{
    int r;
    switch (b) {
    case 0:
        r = *a;
        break;
    case 2:
        r = 7;
        break;
    default:
        r = 8;
        break;
    }
    return r;
}

int mapResult0849e4c8(char *self, int a, int b)
{
    return b == 0 ? a : 5;
}
