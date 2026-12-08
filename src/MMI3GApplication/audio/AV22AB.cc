/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct P2 {
    short x, y;
};
void f0836ce48(char *self, const char *a, const P2 &b, int c) __asm__("FUN_0836ce48");
void f0836ce48(char *self, const char *a, const P2 &b, int c)
{
    if (*a == 0 && b.x == 0 && b.y == 0) {
        char *o = *(char **)(self + 24);
        if (o)
            (*(void (**)(char *))(*(char **)o + 64 + 20))(o);
    }
    char *o = *(char **)(self + 24);
    if (o)
        (*(void (**)(char *, const char *, const short *, int))(*(char **)o + 64 + 12))(o, a, (const short *)&b, c);
    if (*a == -1 && b.x == 0 && b.y == 0) {
        char *o2 = *(char **)(self + 24);
        if (o2)
            (*(void (**)(char *))(*(char **)o2 + 64 + 28))(o2);
    }
}
