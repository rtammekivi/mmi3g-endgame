/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
int flagTest(char *a, int k) __asm__("FUN_0809b520");
void flagSet(char *a, int k) __asm__("FUN_0809b566");

int attrSet0835d1d4(char *a, int v) __asm__("FUN_0809e690");
int f0835d1d4(char *self, int v) __asm__("FUN_0835d1d4");

int f0835d1d4(char *self, int v)
{
    int r = attrSet0835d1d4(self + 424, v);
    if (!flagTest(self + 376, 0) && r)
        flagSet(self + 376, 0);
    return r;
}

int attrSet0835d868(char *a, int v) __asm__("FUN_0809e690");
int f0835d868(char *self, int v) __asm__("FUN_0835d868");

int f0835d868(char *self, int v)
{
    int r = attrSet0835d868(self + 424, v);
    if (!flagTest(self + 376, 0) && r)
        flagSet(self + 376, 0);
    return r;
}

int attrSet0835e048(char *a, int v) __asm__("FUN_0809d2f4");
int f0835e048(char *self, int v) __asm__("FUN_0835e048");

int f0835e048(char *self, int v)
{
    int r = attrSet0835e048(self + 424, v);
    if (!flagTest(self + 376, 0) && r)
        flagSet(self + 376, 0);
    return r;
}

int attrSet0835e19c(char *a, int v) __asm__("FUN_0809e690");
int f0835e19c(char *self, int v) __asm__("FUN_0835e19c");

int f0835e19c(char *self, int v)
{
    int r = attrSet0835e19c(self + 424, v);
    if (!flagTest(self + 376, 0) && r)
        flagSet(self + 376, 0);
    return r;
}
