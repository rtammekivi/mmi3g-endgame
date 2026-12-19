/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08d0bab8 {
    int a, b, c;
};
S08d0bab8 g08d0bab8(char *, char *) __asm__("FUN_08d0ba98");
S08d0bab8 f08d0bab8(char *self) __asm__("FUN_08d0bab8");
S08d0bab8 f08d0bab8(char *self)
{
    return g08d0bab8(self + 8, self);
}

struct S092b00c4 {
    int a, b, c;
};
S092b00c4 g092b00c4(char *, char *) __asm__("FUN_092b009e");
S092b00c4 f092b00c4(char *self) __asm__("FUN_092b00c4");
S092b00c4 f092b00c4(char *self)
{
    return g092b00c4(self + 4, self);
}

struct S092e3c3c {
    int a, b, c;
};
S092e3c3c g092e3c3c(char *, char *) __asm__("FUN_09275ddc");
S092e3c3c f092e3c3c(char *self) __asm__("FUN_092e3c3c");
S092e3c3c f092e3c3c(char *self)
{
    return g092e3c3c(self + 8, self);
}

struct S093c6360 {
    int a, b, c;
};
S093c6360 g093c6360(char *, char *) __asm__("FUN_093c7390");
S093c6360 f093c6360(char *self) __asm__("FUN_093c6360");
S093c6360 f093c6360(char *self)
{
    return g093c6360(self + 12, self);
}
