/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void sub085d5ffc(int *d, const int *s) __asm__("FUN_085d5ffc");
void f085d60e8(int *d, const int *s) __asm__("FUN_085d60e8");

void f085d60e8(int *d, const int *s)
{
    *d = *s;
    sub085d5ffc(d + 1, s + 1);
}

void sub085d7574(int *d, const int *s) __asm__("FUN_085d7574");
void f085d761c(int *d, const int *s) __asm__("FUN_085d761c");

void f085d761c(int *d, const int *s)
{
    *d = *s;
    sub085d7574(d + 1, s + 1);
}

int sub085d977c(int *d, const int *s) __asm__("FUN_085d977c");
int *f085d97bc(int *d, const int *s) __asm__("FUN_085d97bc");

int *f085d97bc(int *d, const int *s)
{
    if (d != s) {
        *d = *s;
        sub085d977c(d + 1, s + 1);
    }
    return d;
}

int sub085da4e8(int *d, const int *s) __asm__("FUN_085da4e8");
int *f085da528(int *d, const int *s) __asm__("FUN_085da528");

int *f085da528(int *d, const int *s)
{
    if (d != s) {
        *d = *s;
        sub085da4e8(d + 1, s + 1);
    }
    return d;
}
