/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void put082cd518(void *x, const char *s) __asm__("FUN_082cd150");
extern const char a082cd518[] __asm__("s_09468e28");
extern const char b082cd518[] __asm__("s_09468e30");
extern const char c082cd518[] __asm__("s_09468e38");
extern const char d082cd518[] __asm__("s_09468e40");
extern const char e082cd518[] __asm__("d_09468c70");
void f082cd518(char *self, void *x) __asm__("FUN_082cd518");
void f082cd518(char *self, void *x)
{
    switch (*(int *)(self + 196)) {
    case 1:
        put082cd518(x, *(int *)(self + 4) ? a082cd518 : b082cd518);
        return;
    case 2:
        put082cd518(x, *(int *)(self + 4) ? c082cd518 : d082cd518);
        return;
    }
    put082cd518(x, e082cd518);
}

void put082cd634(void *x, const char *s) __asm__("FUN_082cd150");
extern const char a082cd634[] __asm__("s_09468e74");
extern const char b082cd634[] __asm__("d_09468e7c");
extern const char c082cd634[] __asm__("s_09468e80");
extern const char d082cd634[] __asm__("s_09468e9c");
extern const char e082cd634[] __asm__("d_09468c70");
void f082cd634(char *self, void *x) __asm__("FUN_082cd634");
void f082cd634(char *self, void *x)
{
    switch (*(int *)(self + 204)) {
    case 1:
        put082cd634(x, *(int *)(self + 4) ? a082cd634 : b082cd634);
        return;
    case 2:
        put082cd634(x, *(int *)(self + 4) ? c082cd634 : d082cd634);
        return;
    }
    put082cd634(x, e082cd634);
}
