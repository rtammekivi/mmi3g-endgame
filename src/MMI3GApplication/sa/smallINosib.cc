/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
extern char g09192eb0[] __asm__("d_09a31390");
void a09192eb0(char *) __asm__("FUN_08774414");
int b09192eb0(void *, char *) __asm__("FUN_09192db4");
void f09192eb0(char *self, void *p) __asm__("FUN_09192eb0");
void f09192eb0(char *self, void *p)
{
    a09192eb0(self + 36);
    char **p88 = (char **)(self + 88);
    *p88 = g09192eb0;
    b09192eb0(p, self);
}
