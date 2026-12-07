/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void callA(char *o, int id, int start) __asm__("FUN_091419d0");
void callB(char *o, int id, int start) __asm__("FUN_09122a70");
void callC(char *o, int id, int start) __asm__("FUN_0919e278");
void callD(char *o, int id, int start) __asm__("FUN_091b52e8");

void f08836898(char *a) __asm__("FUN_08836898");
void f08836898(char *a)
{
    callA(a, 0xc0000001, 0);
    callA(a, 0xc0000002, 0);
    callA(a, 0xc0000003, 0);
    callA(a, 0xc0000004, 0);
    callA(a, 0xc0000006, 0);
    callA(a, 0xc0000005, 0);
    callB(a + 56, 0xc0000004, 0);
    callC(a + 84, 0xc0000002, 0);
    callC(a + 84, 0xc0000000, 0);
    callC(a + 84, 0xc0000001, 0);
    callB(a + 56, 0x80000007, 0);
    callD(a + 28, 0xc0000002, 0);
    callD(a + 28, 0xc0000003, 0);
    callB(a + 56, 0xc0000000, 0);
    register int off __asm__("r3") = 0xfc;
    off += (int)a;
    char *s = (char *)off;
    int x = 0;
    __asm__("" : "+r"(x));
    int z = 0;
    __asm__("" : "+r"(z));
    *(int *)(s + 20) = x;
    *(int *)(s + 24) = x;
    *(int *)(s + 32) = x;
    *(int *)(s + 36) = x;
    int y = 0;
    __asm__("" : "+r"(y));
    *(int *)(s + 44) = z;
    *(int *)(s + 40) = y;
    *(int *)(s + 28) = 50;
}
