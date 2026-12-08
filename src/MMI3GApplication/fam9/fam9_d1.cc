/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char va084f8ad8[] __asm__("d_09544b30");
extern char vb084f8ad8[] __asm__("d_09544bb4");
void sub084f8ad8(char *) __asm__("FUN_0809cfb4");
void base084f8ad8(char *) __asm__("FUN_080ab768");
void d084f8ad8(char *self) __asm__("FUN_084f8ad8");
void d084f8ad8(char *self)
{
    *(char **)self = va084f8ad8;
    register int k __asm__("r0") = 0x8c;
    *(char **)(self + k) = vb084f8ad8;
    sub084f8ad8(self + 0x164);
    base084f8ad8(self);
}

extern char va084f8d0c[] __asm__("d_09544bc8");
extern char vb084f8d0c[] __asm__("d_09544c4c");
void sub084f8d0c(char *) __asm__("FUN_0809cfb4");
void base084f8d0c(char *) __asm__("FUN_080ab768");
void d084f8d0c(char *self) __asm__("FUN_084f8d0c");
void d084f8d0c(char *self)
{
    *(char **)self = va084f8d0c;
    register int k __asm__("r0") = 0x8c;
    *(char **)(self + k) = vb084f8d0c;
    sub084f8d0c(self + 0x164);
    base084f8d0c(self);
}

extern char va084f8f40[] __asm__("d_09544c60");
extern char vb084f8f40[] __asm__("d_09544ce4");
void sub084f8f40(char *) __asm__("FUN_0809cfb4");
void base084f8f40(char *) __asm__("FUN_080ab768");
void d084f8f40(char *self) __asm__("FUN_084f8f40");
void d084f8f40(char *self)
{
    *(char **)self = va084f8f40;
    register int k __asm__("r0") = 0x8c;
    *(char **)(self + k) = vb084f8f40;
    sub084f8f40(self + 0x164);
    base084f8f40(self);
}
