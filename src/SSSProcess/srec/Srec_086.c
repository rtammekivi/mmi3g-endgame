/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1180_l { char p[1180]; int f; };
struct o208_l { char p[208]; int f; };
struct o248_l { char p[248]; int f; };
struct o44_l { char p[44]; int f; };
int FUN_080bf600();
int FUN_080bf6dc();
struct o204_l { char p[204]; int f; };

int Srec_086(int v0) __asm__("FUN_080bf708");

int Srec_086(int v0)
{
    int v4;
    int v8;
    v4 = (((struct o1180_l *)v0)->f + 4);
    v8 = FUN_080bf600(((struct o208_l *)((struct o44_l *)((struct o248_l *)v0)->f)->f)->f, FUN_080bf6dc(v0), v4);
    if (v8 == 0) {
        return *(int *)v4;
    }
    return 0;
}

int Srec_087(int v0) __asm__("FUN_080bf778");

int Srec_087(int v0)
{
    return *(int *)((struct o204_l *)v0)->f;
}
