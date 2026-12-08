/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int flagTest(char *a, int k) __asm__("FUN_0809b520");
void flagSet(char *a, int k) __asm__("FUN_0809b566");

int f084eb254(char *self, int i) __asm__("FUN_084eb254");
int f084eb254(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 1)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 1);
            r = 1;
        }
    }
    return r;
}

int f084eb2d0(char *self, int i) __asm__("FUN_084eb2d0");
int f084eb2d0(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 2)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 2);
            r = 1;
        }
    }
    return r;
}

int f084eb34c(char *self, int i) __asm__("FUN_084eb34c");
int f084eb34c(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 3)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 3);
            r = 1;
        }
    }
    return r;
}

int f084eb3c8(char *self, int i) __asm__("FUN_084eb3c8");
int f084eb3c8(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 4)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 4);
            r = 1;
        }
    }
    return r;
}

int f084eb444(char *self, int i) __asm__("FUN_084eb444");
int f084eb444(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 5)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 5);
            r = 1;
        }
    }
    return r;
}

int f084eb4c0(char *self, int i) __asm__("FUN_084eb4c0");
int f084eb4c0(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 6)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 6);
            r = 1;
        }
    }
    return r;
}

int f084eb53c(char *self, int i) __asm__("FUN_084eb53c");
int f084eb53c(char *self, int i)
{
    int r = 0;
    if (i < (unsigned char)self[0x1a8]) {
        (*(void (**)(char *, unsigned char))(*(char **)self + 64 + 40))(self, i + 1);
        if (!flagTest(self + 0x184, i * (unsigned char)self[0x1a9] + 7)) {
            flagSet(self + 0x184, i * (unsigned char)self[0x1a9] + 7);
            r = 1;
        }
    }
    return r;
}
