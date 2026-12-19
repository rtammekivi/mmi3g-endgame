/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *at082bc99c(char *p, unsigned i) __asm__("FUN_082bc89c");
void put082bc99c(void *p, int v) __asm__("FUN_082bd2e4");
unsigned cnt082bc99c(char *p) __asm__("FUN_082bc88c");
void f082bc99c(char *self, int v) __asm__("FUN_082bc99c");
void f082bc99c(char *self, int v)
{
    for (unsigned i = 0; i < cnt082bc99c(self + 4); i++)
        put082bc99c(at082bc99c(self + 4, i), v);
}

void *at082beefc(char *p, unsigned i) __asm__("FUN_082beee0");
void put082beefc(void *p, int v) __asm__("FUN_082bedf0");
unsigned cnt082beefc(char *p) __asm__("FUN_082beed0");
void f082beefc(char *self, int v) __asm__("FUN_082beefc");
void f082beefc(char *self, int v)
{
    for (unsigned i = 0; i < cnt082beefc(self + 8); i++)
        put082beefc(at082beefc(self + 8, i), v);
}
