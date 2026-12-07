/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void notify09161548(char *self, unsigned mask) __asm__("FUN_09160c30");
void set09161548(char *self, int v) __asm__("FUN_09161548");

void set09161548(char *self, int v)
{
    *(int *)(self + 272) = v;
    notify09161548(self, 0xc0000013);
}

void notify0918d114(char *self, unsigned mask) __asm__("FUN_0918cf44");
void set0918d114(char *self, int v) __asm__("FUN_0918d114");

void set0918d114(char *self, int v)
{
    *(int *)(self + 220) = v;
    notify0918d114(self, 0xc0000003);
}

void notify091ac154(char *self, unsigned mask) __asm__("FUN_091ab950");
void set091ac154(char *self, const int * v) __asm__("FUN_091ac154");

void set091ac154(char *self, const int * v)
{
    *(int *)(self + 320) = *v;
    notify091ac154(self, 0xc0000017);
}

void notify091ac1d8(char *self, unsigned mask) __asm__("FUN_091ab950");
void set091ac1d8(char *self, int v) __asm__("FUN_091ac1d8");

void set091ac1d8(char *self, int v)
{
    *(int *)(self + 240) = v;
    notify091ac1d8(self, 0xc0000014);
}

void notify091c027c(char *self, unsigned mask) __asm__("FUN_091bf7d4");
void set091c027c(char *self, const int * v) __asm__("FUN_091c027c");

void set091c027c(char *self, const int * v)
{
    *(int *)(self + 292) = *v;
    notify091c027c(self, 0xc000000b);
}

void notify091c02a0(char *self, unsigned mask) __asm__("FUN_091bf7d4");
void set091c02a0(char *self, const int * v) __asm__("FUN_091c02a0");

void set091c02a0(char *self, const int * v)
{
    *(int *)(self + 288) = *v;
    notify091c02a0(self, 0xc000000a);
}

void notify091c04c4(char *self, unsigned mask) __asm__("FUN_091bf7d4");
void set091c04c4(char *self, const int * v) __asm__("FUN_091c04c4");

void set091c04c4(char *self, const int * v)
{
    *(int *)(self + 232) = *v;
    notify091c04c4(self, 0xc0000013);
}
