/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Tab {
    int v0, v1, v2, v3, v4, z;
    const char *p;
    const char *q;
};

extern int flag090850ec __asm__("d_09a5cdd4");
extern const char *ptrA090850ec __asm__("d_09a5cdd8");
extern const char *ptrB090850ec __asm__("d_09a5cddc");
extern Tab tab090850ec __asm__("d_09d7e4d0");
extern const char strA090850ec[] __asm__("d_0998ec9c");
extern const char strB090850ec[] __asm__("d_0998ecc8");

Tab *get090850ec() __asm__("FUN_090850ec");

Tab *get090850ec()
{
    if (flag090850ec == 0) {
        ptrA090850ec = strA090850ec;
        ptrB090850ec = strB090850ec;
        tab090850ec.v0 = 8;
        tab090850ec.v1 = 7;
        tab090850ec.v2 = 13;
        tab090850ec.v3 = 11;
        tab090850ec.v4 = 4;
        tab090850ec.p = strA090850ec;
        tab090850ec.q = strB090850ec;
        tab090850ec.z = 0;
        flag090850ec = 1;
    }
    return &tab090850ec;
}

extern int flag091261dc __asm__("d_09a5ce04");
extern const char *ptrA091261dc __asm__("d_09a5ce08");
extern const char *ptrB091261dc __asm__("d_09a5ce0c");
extern Tab tab091261dc __asm__("d_09d80238");
extern const char strA091261dc[] __asm__("d_099d1b5c");
extern const char strB091261dc[] __asm__("d_099d1c68");

Tab *get091261dc() __asm__("FUN_091261dc");

Tab *get091261dc()
{
    if (flag091261dc == 0) {
        ptrA091261dc = strA091261dc;
        ptrB091261dc = strB091261dc;
        tab091261dc.v0 = 29;
        tab091261dc.v1 = 23;
        tab091261dc.v2 = 5;
        tab091261dc.v3 = 67;
        tab091261dc.v4 = 14;
        tab091261dc.p = strA091261dc;
        tab091261dc.q = strB091261dc;
        tab091261dc.z = 0;
        flag091261dc = 1;
    }
    return &tab091261dc;
}

extern int flag09136490 __asm__("d_09a5ce40");
extern const char *ptrA09136490 __asm__("d_09a5ce44");
extern const char *ptrB09136490 __asm__("d_09a5ce48");
extern Tab tab09136490 __asm__("d_09d803c8");
extern const char strA09136490[] __asm__("d_099d2a74");
extern const char strB09136490[] __asm__("d_099d2b10");

Tab *get09136490() __asm__("FUN_09136490");

Tab *get09136490()
{
    if (flag09136490 == 0) {
        ptrA09136490 = strA09136490;
        ptrB09136490 = strB09136490;
        tab09136490.v0 = 16;
        tab09136490.v1 = 14;
        tab09136490.v2 = 13;
        tab09136490.v3 = 39;
        tab09136490.v4 = 6;
        tab09136490.p = strA09136490;
        tab09136490.q = strB09136490;
        tab09136490.z = 0;
        flag09136490 = 1;
    }
    return &tab09136490;
}

extern int flag09139b78 __asm__("d_09a5ce4c");
extern const char *ptrA09139b78 __asm__("d_09a5ce50");
extern const char *ptrB09139b78 __asm__("d_09a5ce54");
extern Tab tab09139b78 __asm__("d_09d80418");
extern const char strA09139b78[] __asm__("d_099d2e10");
extern const char strB09139b78[] __asm__("d_099d2e4c");

Tab *get09139b78() __asm__("FUN_09139b78");

Tab *get09139b78()
{
    if (flag09139b78 == 0) {
        ptrA09139b78 = strA09139b78;
        ptrB09139b78 = strB09139b78;
        tab09139b78.v0 = 11;
        tab09139b78.v1 = 8;
        tab09139b78.v2 = 3;
        tab09139b78.v3 = 15;
        tab09139b78.v4 = 9;
        tab09139b78.p = strA09139b78;
        tab09139b78.q = strB09139b78;
        tab09139b78.z = 0;
        flag09139b78 = 1;
    }
    return &tab09139b78;
}

extern int flag0913e47c __asm__("d_09a5ce64");
extern const char *ptrA0913e47c __asm__("d_09a5ce68");
extern const char *ptrB0913e47c __asm__("d_09a5ce6c");
extern Tab tab0913e47c __asm__("d_09d804b8");
extern const char strA0913e47c[] __asm__("d_099d3354");
extern const char strB0913e47c[] __asm__("d_099d3380");

Tab *get0913e47c() __asm__("FUN_0913e47c");

Tab *get0913e47c()
{
    if (flag0913e47c == 0) {
        ptrA0913e47c = strA0913e47c;
        ptrB0913e47c = strB0913e47c;
        tab0913e47c.v0 = 20;
        tab0913e47c.v1 = 4;
        tab0913e47c.v2 = 6;
        tab0913e47c.v3 = 11;
        tab0913e47c.v4 = 7;
        tab0913e47c.p = strA0913e47c;
        tab0913e47c.q = strB0913e47c;
        tab0913e47c.z = 0;
        flag0913e47c = 1;
    }
    return &tab0913e47c;
}

extern int flag09148bec __asm__("d_09a5ce88");
extern const char *ptrA09148bec __asm__("d_09a5ce8c");
extern const char *ptrB09148bec __asm__("d_09a5ce90");
extern Tab tab09148bec __asm__("d_09d805a8");
extern const char strA09148bec[] __asm__("d_099d3b38");
extern const char strB09148bec[] __asm__("d_099d3b78");

Tab *get09148bec() __asm__("FUN_09148bec");

Tab *get09148bec()
{
    if (flag09148bec == 0) {
        ptrA09148bec = strA09148bec;
        ptrB09148bec = strB09148bec;
        tab09148bec.v0 = 42;
        tab09148bec.v1 = 3;
        tab09148bec.v2 = 45;
        tab09148bec.v3 = 16;
        tab09148bec.v4 = 6;
        tab09148bec.p = strA09148bec;
        tab09148bec.q = strB09148bec;
        tab09148bec.z = 0;
        flag09148bec = 1;
    }
    return &tab09148bec;
}

extern int flag09185c94 __asm__("d_09a5cf78");
extern const char *ptrA09185c94 __asm__("d_09a5cf7c");
extern const char *ptrB09185c94 __asm__("d_09a5cf80");
extern Tab tab09185c94 __asm__("d_09d80c10");
extern const char strA09185c94[] __asm__("d_099d6fd4");
extern const char strB09185c94[] __asm__("d_099d7024");

Tab *get09185c94() __asm__("FUN_09185c94");

Tab *get09185c94()
{
    if (flag09185c94 == 0) {
        ptrA09185c94 = strA09185c94;
        ptrB09185c94 = strB09185c94;
        tab09185c94.v0 = 30;
        tab09185c94.v1 = 8;
        tab09185c94.v2 = 26;
        tab09185c94.v3 = 20;
        tab09185c94.v4 = 11;
        tab09185c94.p = strA09185c94;
        tab09185c94.q = strB09185c94;
        tab09185c94.z = 0;
        flag09185c94 = 1;
    }
    return &tab09185c94;
}

extern int flag09191428 __asm__("d_09a5cfb4");
extern const char *ptrA09191428 __asm__("d_09a5cfb8");
extern const char *ptrB09191428 __asm__("d_09a5cfbc");
extern Tab tab09191428 __asm__("d_09d80da0");
extern const char strA09191428[] __asm__("d_099d7a58");
extern const char strB09191428[] __asm__("d_099d7a7c");

Tab *get09191428() __asm__("FUN_09191428");

Tab *get09191428()
{
    if (flag09191428 == 0) {
        ptrA09191428 = strA09191428;
        ptrB09191428 = strB09191428;
        tab09191428.v0 = 17;
        tab09191428.v1 = 2;
        tab09191428.v2 = 18;
        tab09191428.v3 = 9;
        tab09191428.v4 = 5;
        tab09191428.p = strA09191428;
        tab09191428.q = strB09191428;
        tab09191428.z = 0;
        flag09191428 = 1;
    }
    return &tab09191428;
}
