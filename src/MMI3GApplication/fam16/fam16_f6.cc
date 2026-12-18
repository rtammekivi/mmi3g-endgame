/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void callee08938358(char *a, char *b) __asm__("FUN_091d2cbc");
void fwd08938358(char *self) __asm__("FUN_08938358");
void fwd08938358(char *self)
{
    char *s = self + 64;
    callee08938358(*(char **)(s + 52), s + 36);
}

void callee0893bf70(char *a, char *b) __asm__("FUN_08719618");
void fwd0893bf70(char *self) __asm__("FUN_0893bf70");
void fwd0893bf70(char *self)
{
    char *s = self + 64;
    callee0893bf70(*(char **)(s + 52), s + 36);
}

void callee08945270(char *a, char *b) __asm__("FUN_091c0fbc");
void fwd08945270(char *self) __asm__("FUN_08945270");
void fwd08945270(char *self)
{
    char *s = self + 64;
    callee08945270(*(char **)(s + 52), s + 36);
}
