/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int callee08445d58(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq08445d58(const char *a, const char *b) __asm__("FUN_08445d58");

int eq08445d58(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = callee08445d58(a + 12, b + 12);
    return r;
}

int callee08445f70(const char *a, const char *b) __asm__("FUN_08f6ccd0");
int eq08445f70(const char *a, const char *b) __asm__("FUN_08445f70");

int eq08445f70(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = callee08445f70(a + 4, b + 4);
    return r;
}

int eq08445fda(const char *a, const char *b) __asm__("FUN_08445fda");

int eq08445fda(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq084572fe(const char *a, const char *b) __asm__("FUN_084572fe");

int eq084572fe(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq0845fbc2(const char *a, const char *b) __asm__("FUN_0845fbc2");

int eq0845fbc2(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq0846ba04(const char *a, const char *b) __asm__("FUN_0846ba04");

int eq0846ba04(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    return r;
}

int eq085393fe(const char *a, const char *b) __asm__("FUN_085393fe");

int eq085393fe(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq08539462(const char *a, const char *b) __asm__("FUN_08539462");

int eq08539462(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq085394cc(const char *a, const char *b) __asm__("FUN_085394cc");

int eq085394cc(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq08539a86(const char *a, const char *b) __asm__("FUN_08539a86");

int eq08539a86(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int callee085f71e0(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq085f71e0(const char *a, const char *b) __asm__("FUN_085f71e0");

int eq085f71e0(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = callee085f71e0(a + 4, b + 4);
    return r;
}

int callee085f7448(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq085f7448(const char *a, const char *b) __asm__("FUN_085f7448");

int eq085f7448(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = callee085f7448(a + 4, b + 4);
    return r;
}

int eq0873684a(const char *a, const char *b) __asm__("FUN_0873684a");

int eq0873684a(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq08f7bb40(const char *a, const char *b) __asm__("FUN_08f7bb40");

int eq08f7bb40(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq08f7c1b2(const char *a, const char *b) __asm__("FUN_08f7c1b2");

int eq08f7c1b2(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    return r;
}

int eq08fafe22(const char *a, const char *b) __asm__("FUN_08fafe22");

int eq08fafe22(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq09075024(const char *a, const char *b) __asm__("FUN_09075024");

int eq09075024(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq091441b8(const char *a, const char *b) __asm__("FUN_091441b8");

int eq091441b8(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    return r;
}

int eq091443fc(const char *a, const char *b) __asm__("FUN_091443fc");

int eq091443fc(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    return r;
}

int eq09144540(const char *a, const char *b) __asm__("FUN_09144540");

int eq09144540(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    return r;
}

int eq091445e2(const char *a, const char *b) __asm__("FUN_091445e2");

int eq091445e2(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    return r;
}

int eq0914469e(const char *a, const char *b) __asm__("FUN_0914469e");

int eq0914469e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq09144742(const char *a, const char *b) __asm__("FUN_09144742");

int eq09144742(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq091447c8(const char *a, const char *b) __asm__("FUN_091447c8");

int eq091447c8(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0914484c(const char *a, const char *b) __asm__("FUN_0914484c");

int eq0914484c(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0914b08e(const char *a, const char *b) __asm__("FUN_0914b08e");

int eq0914b08e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    return r;
}

int eq0914b152(const char *a, const char *b) __asm__("FUN_0914b152");

int eq0914b152(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    return r;
}

int eq0914b1f6(const char *a, const char *b) __asm__("FUN_0914b1f6");

int eq0914b1f6(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int callee0914b2ac(const char *a, const char *b) __asm__("FUN_0914b1f6");
int eq0914b2ac(const char *a, const char *b) __asm__("FUN_0914b2ac");

int eq0914b2ac(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = callee0914b2ac(a + 20, b + 20);
    return r;
}

int eq0914b356(const char *a, const char *b) __asm__("FUN_0914b356");

int eq0914b356(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq0914b3fa(const char *a, const char *b) __asm__("FUN_0914b3fa");

int eq0914b3fa(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq0914b49e(const char *a, const char *b) __asm__("FUN_0914b49e");

int eq0914b49e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq0914b53c(const char *a, const char *b) __asm__("FUN_0914b53c");

int eq0914b53c(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq0914b5d0(const char *a, const char *b) __asm__("FUN_0914b5d0");

int eq0914b5d0(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq0914b69a(const char *a, const char *b) __asm__("FUN_0914b69a");

int eq0914b69a(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    if (r)
        r = *(const int *)(a + 48) == *(const int *)(b + 48);
    if (r)
        r = *(const int *)(a + 52) == *(const int *)(b + 52);
    return r;
}

int eq0914b796(const char *a, const char *b) __asm__("FUN_0914b796");

int eq0914b796(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0914b822(const char *a, const char *b) __asm__("FUN_0914b822");

int eq0914b822(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq0914b89e(const char *a, const char *b) __asm__("FUN_0914b89e");

int eq0914b89e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq0915429e(const char *a, const char *b) __asm__("FUN_0915429e");

int eq0915429e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0915432e(const char *a, const char *b) __asm__("FUN_0915432e");

int eq0915432e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq091543c6(const char *a, const char *b) __asm__("FUN_091543c6");

int eq091543c6(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0915443e(const char *a, const char *b) __asm__("FUN_0915443e");

int eq0915443e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq09154894(const char *a, const char *b) __asm__("FUN_09154894");

int eq09154894(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq09154928(const char *a, const char *b) __asm__("FUN_09154928");

int eq09154928(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq09154bbe(const char *a, const char *b) __asm__("FUN_09154bbe");

int eq09154bbe(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    return r;
}

int eq09154cbe(const char *a, const char *b) __asm__("FUN_09154cbe");

int eq09154cbe(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    if (r)
        r = *(const int *)(a + 48) == *(const int *)(b + 48);
    if (r)
        r = *(const int *)(a + 52) == *(const int *)(b + 52);
    if (r)
        r = *(const int *)(a + 56) == *(const int *)(b + 56);
    if (r)
        r = *(const int *)(a + 60) == *(const int *)(b + 60);
    return r;
}

int eq09154ee4(const char *a, const char *b) __asm__("FUN_09154ee4");

int eq09154ee4(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq09154f74(const char *a, const char *b) __asm__("FUN_09154f74");

int eq09154f74(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq09155052(const char *a, const char *b) __asm__("FUN_09155052");

int eq09155052(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    return r;
}

int eq0915516e(const char *a, const char *b) __asm__("FUN_0915516e");

int eq0915516e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    if (r)
        r = *(const int *)(a + 48) == *(const int *)(b + 48);
    if (r)
        r = *(const int *)(a + 52) == *(const int *)(b + 52);
    if (r)
        r = *(const int *)(a + 56) == *(const int *)(b + 56);
    if (r)
        r = *(const int *)(a + 60) == *(const int *)(b + 60);
    return r;
}

int eq09159d8e(const char *a, const char *b) __asm__("FUN_09159d8e");

int eq09159d8e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    return r;
}

int eq09159e52(const char *a, const char *b) __asm__("FUN_09159e52");

int eq09159e52(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    return r;
}

int eq0915c884(const char *a, const char *b) __asm__("FUN_0915c884");

int eq0915c884(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    return r;
}

int eq0915c93e(const char *a, const char *b) __asm__("FUN_0915c93e");

int eq0915c93e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0915c9c2(const char *a, const char *b) __asm__("FUN_0915c9c2");

int eq0915c9c2(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0915ca40(const char *a, const char *b) __asm__("FUN_0915ca40");

int eq0915ca40(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    return r;
}

int eq0915fd3a(const char *a, const char *b) __asm__("FUN_0915fd3a");

int eq0915fd3a(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    return r;
}

int eq0915fe36(const char *a, const char *b) __asm__("FUN_0915fe36");

int eq0915fe36(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int eq0916685e(const char *a, const char *b) __asm__("FUN_0916685e");

int eq0916685e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    return r;
}

int eq09166974(const char *a, const char *b) __asm__("FUN_09166974");

int eq09166974(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    if (r)
        r = *(const int *)(a + 20) == *(const int *)(b + 20);
    if (r)
        r = *(const int *)(a + 24) == *(const int *)(b + 24);
    if (r)
        r = *(const int *)(a + 28) == *(const int *)(b + 28);
    if (r)
        r = *(const int *)(a + 32) == *(const int *)(b + 32);
    if (r)
        r = *(const int *)(a + 36) == *(const int *)(b + 36);
    if (r)
        r = *(const int *)(a + 40) == *(const int *)(b + 40);
    if (r)
        r = *(const int *)(a + 44) == *(const int *)(b + 44);
    if (r)
        r = *(const int *)(a + 48) == *(const int *)(b + 48);
    if (r)
        r = *(const int *)(a + 52) == *(const int *)(b + 52);
    if (r)
        r = *(const int *)(a + 56) == *(const int *)(b + 56);
    return r;
}

int eq0917116a(const char *a, const char *b) __asm__("FUN_0917116a");

int eq0917116a(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}

int eq0919971e(const char *a, const char *b) __asm__("FUN_0919971e");

int eq0919971e(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = *(const int *)(a + 8) == *(const int *)(b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}
