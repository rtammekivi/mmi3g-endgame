/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void init089251cc(int *, char *) __asm__("FUN_08921ab0");
char *at089251cc(char *, int) __asm__("FUN_08921984");
int use089251cc(char *, int, int, int *) __asm__("FUN_08925154");

void f089251cc(char *self, int a) __asm__("FUN_089251cc");
void f089251cc(char *self, int a)
{
    int loc;
    init089251cc(&loc, self + 36);
    int n = *(int *)self;
    char *p = 0;
    if (n > 0)
        p = at089251cc(self, 0);
    use089251cc(p, n, a, &loc);
}
