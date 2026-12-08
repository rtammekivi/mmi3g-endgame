/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct A66 {
    int w[24];
};
void base669a4(void *dst, const void *src) __asm__("FUN_08f669a4");
A66 *f08f66ad4(char *t, const char *o) __asm__("FUN_08f66ad4");
A66 *f08f66ad4(char *t, const char *o)
{
    if (o != t) {
        base669a4(t, o);
        base669a4(t + 0x84, o + 0x84);
        *(int *)(t + 0xfc + 12) = *(const int *)(o + 0xfc + 12);
    }
    return (A66 *)t;
}

int base667fe(void *dst, const void *src) __asm__("FUN_08f667fe");
A66 *f08f6686c(A66 *t, const A66 *o) __asm__("FUN_08f6686c");
A66 *f08f6686c(A66 *t, const A66 *o)
{
    if (o != t) {
        base667fe(t, o);
        t->w[9] = o->w[9];
        t->w[10] = o->w[10];
        t->w[11] = o->w[11];
        t->w[12] = o->w[12];
        t->w[13] = o->w[13];
        t->w[14] = o->w[14];
        t->w[15] = o->w[15];
        t->w[16] = o->w[16];
        t->w[17] = o->w[17];
    }
    return t;
}
