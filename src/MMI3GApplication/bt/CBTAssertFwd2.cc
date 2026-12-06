/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char f089842f4[] __asm__("d_096f8d7c");
void g089842f4(char *p) __asm__("FUN_087320e0");
void fwd089842f4(char *self) __asm__("FUN_089842f4");

void fwd089842f4(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(1569, f089842f4);
    else
        g089842f4(p);
}

extern const char f08984328[] __asm__("d_096f8d7c");
void g08984328(char *p) __asm__("FUN_0919a714");
void fwd08984328(char *self) __asm__("FUN_08984328");

void fwd08984328(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(295, f08984328);
    else
        g08984328(p);
}

extern const char f0898435c[] __asm__("d_096f8d7c");
void g0898435c(char *p) __asm__("FUN_0919a73c");
void fwd0898435c(char *self) __asm__("FUN_0898435c");

void fwd0898435c(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(306, f0898435c);
    else
        g0898435c(p);
}

extern const char f089843c4[] __asm__("d_096f8d7c");
void g089843c4(char *p) __asm__("FUN_0919a798");
void fwd089843c4(char *self) __asm__("FUN_089843c4");

void fwd089843c4(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(328, f089843c4);
    else
        g089843c4(p);
}
