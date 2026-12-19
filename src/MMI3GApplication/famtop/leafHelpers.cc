/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
int readInt(void *s) __asm__("FUN_080b6138");
void baseCtor09255bb8(void *self) __asm__("FUN_092467d8");
extern char vt09255bb8[] __asm__("d_099f610c");
int f09251ce0(char *self) __asm__("FUN_09251ce0");
int f09251ce0(char *self)
{
    switch (*(unsigned *)(self + 124 + 8)) {
    case 1:
    case 5:
    case 6:
        return 1;
    case 2:
    case 8:
        return 2;
    case 3:
    case 4:
    case 9:
    case 10:
        return 3;
    default:
        return 0;
    }
}
void f092517d4(void *s, int *a, int *b) __asm__("FUN_092517d4");
void f092517d4(void *s, int *a, int *b)
{
    *a = readInt(s) << 8 >> 8;
    *b = readInt(s) << 8 >> 8;
}
struct C09255bb8 {
    char *vt;
    int m4;
    int b;
    int c;
    int d;
    int e;
};
void f09255bb8(C09255bb8 *self, int b, int c, int d, int e) __asm__("FUN_09255bb8");
void f09255bb8(C09255bb8 *self, int b, int c, int d, int e)
{
    baseCtor09255bb8(self);
    self->vt = vt09255bb8;
    self->b = b;
    self->c = c;
    self->d = d;
    self->e = e;
}
