/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_08047cb4();
int FUN_08049fec();

void Srec_066(int v0, int v4, int v8, int v12) __asm__("FUN_080bc34c");

void Srec_066(int v0, int v4, int v8, int v12)
{
    if (v12 != 0) {
        FUN_08049fec(v0, v8, (v4 - FUN_08047cb4(v0)));
        FUN_08049fec(v0, v12, (v4 - FUN_08047cb4(v0)));
        *(char *)((char *)(v0 + v4) - 1) = 0;
    }
}
