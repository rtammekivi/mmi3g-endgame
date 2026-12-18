/* asmtree-cflags: -gcc=3.4 -O0 */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_081040ec();

int Srec_099(int v0) __asm__("FUN_080bffb8");

int Srec_099(int v0)
{
    return (v0 + 824);
}

int Srec_100(int v0, int v4) __asm__("FUN_080bffd8");

int Srec_100(int v0, int v4)
{
    int v8;
    v8 = FUN_081040ec(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
    if (v8 <= 0) {
        return -1;
    }
    if (v8 <= 2) {
        return 1;
    }
    return 0;
}

void Srec_101(int v0, int v4) __asm__("FUN_080c0034");

void Srec_101(int v0, int v4)
{
    FUN_081040ec(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
}
