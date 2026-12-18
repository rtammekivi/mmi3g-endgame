/* asmtree-cflags: -gcc=3.4 -O0 */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_08103eb8();

int Srec_019(int v0, int v4, int v8) __asm__("FUN_080b5cc4");

int Srec_019(int v0, int v4, int v8)
{
    int v12;
    FUN_08103eb8(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4, v8, (int)&v12);
    if (*(int *)v8 != -1) {
        return v12;
    }
    return -1;
}
