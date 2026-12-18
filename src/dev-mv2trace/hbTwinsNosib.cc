/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

void del0804435c(char *) __asm__("FUN_080458b0");

void edtor0804435c(char *) __asm__("FUN_080442f4");
void f0804435c(char *self) __asm__("FUN_0804435c");
void f0804435c(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 16 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 16;
            edtor0804435c(e);
        }
        del0804435c(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor0804435c(self + 12);
}

void edtor0804cfb8(char *) __asm__("FUN_0804cf64");
void f0804cfb8(char *self) __asm__("FUN_0804cfb8");
void f0804cfb8(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 12 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 12;
            edtor0804cfb8(e);
        }
        del0804435c(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor0804cfb8(self + 12);
}
