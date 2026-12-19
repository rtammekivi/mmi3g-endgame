/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void *build081b1388(char *self, char *sub, int n, int c) __asm__("FUN_08c62534");
int grow081b1388(char *buf, int n) __asm__("FUN_0809b520");
void shrink081b1388(char *buf, int n) __asm__("FUN_0809b566");
void *f081b1388(char *self, int n, int c) __asm__("FUN_081b1388");

void *f081b1388(char *self, int n, int c)
{
    void *r = build081b1388(self, self + 456, n, c);
    if (grow081b1388(self + 376, n * *(unsigned char *)(self + 425) + 1) == 0 && r)
        shrink081b1388(self + 376, n * *(unsigned char *)(self + 425) + 1);
    return r;
}

void *build081b1404(char *self, char *sub, int n, int c) __asm__("FUN_08c6228c");
int grow081b1404(char *buf, int n) __asm__("FUN_0809b520");
void shrink081b1404(char *buf, int n) __asm__("FUN_0809b566");
void *f081b1404(char *self, int n, int c) __asm__("FUN_081b1404");

void *f081b1404(char *self, int n, int c)
{
    void *r = build081b1404(self, self + 472, n, c);
    if (grow081b1404(self + 376, n * *(unsigned char *)(self + 425) + 2) == 0 && r)
        shrink081b1404(self + 376, n * *(unsigned char *)(self + 425) + 2);
    return r;
}


void *build089a3a30(char *self, char *sub, int n, int c) __asm__("FUN_08c62604");
int grow089a3a30(char *buf, int n) __asm__("FUN_0809b520");
void shrink089a3a30(char *buf, int n) __asm__("FUN_0809b566");
void *f089a3a30(char *self, int n, int c) __asm__("FUN_089a3a30");

void *f089a3a30(char *self, int n, int c)
{
    void *r = build089a3a30(self, self + 456, n, c);
    if (grow089a3a30(self + 376, n * *(unsigned char *)(self + 425) + 1) == 0 && r)
        shrink089a3a30(self + 376, n * *(unsigned char *)(self + 425) + 1);
    return r;
}
