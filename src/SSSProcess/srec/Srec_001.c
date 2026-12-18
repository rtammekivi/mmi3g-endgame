/* asmtree-cflags: -gcc=3.4 -O0 -nopad */

int Srec_001(int v0) __asm__("FUN_080b3308");

int Srec_001(int v0)
{
    int v4;
    int v8;
    int v12;
    v8 = 0;
    v4 = 4;
L80b331a:
    if (v4 > 0) {
        v12 = *(unsigned char *)((char *)(v0 + v4) - 1);
        v8 = (v8 << 8);
        v8 = (v8 | v12);
        v4 = (v4 + -1);
        goto L80b331a;
    }
    return v8;
}
