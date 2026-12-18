/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_080beca8();
int FUN_080c120c();
struct o1144_l { char p[1144]; int f; };
int FUN_080b5230();
int FUN_080c12e0();
struct o1192_l { char p[1192]; int f; };
struct o248_l { char p[248]; int f; };
struct o268_l { char p[268]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_08104204();

int Srec_121(int v0, int v4) __asm__("FUN_080c11ac");

int Srec_121(int v0, int v4)
{
    int v8;
    int v12;
    v8 = 0;
    if (v8 != 0) {
        v12 = *(int *)(FUN_080beca8(v0));
        if (v12 != 1) {
            if (v12 != 5) goto L80c11ee;
        }
        FUN_080c120c(v0, v4);
    } else {
L80c11ee:
        v4 = -1;
    }
    return v4;
}

void Srec_122(int v0, int v4) __asm__("FUN_080c120c");

void Srec_122(int v0, int v4)
{
    if (v4 != -1) {
        FUN_080b5230(((struct o1144_l *)v0)->f, v4, 0);
    }
}

void Srec_123(int v0, int v4) __asm__("FUN_080c1248");

void Srec_123(int v0, int v4)
{
    if (v4 != -1) {
        FUN_080b5230(((struct o1144_l *)v0)->f, v4, 0);
    }
}

void Srec_124(int v0) __asm__("FUN_080c1284");

void Srec_124(int v0)
{
    FUN_080b5230(((struct o1144_l *)v0)->f, 42, 0);
}

void Srec_125(int v0) __asm__("FUN_080c12b4");

void Srec_125(int v0)
{
    FUN_080c12e0(((struct o1144_l *)v0)->f);
}

int Srec_126(int v0) __asm__("FUN_080c12e0");

int Srec_126(int v0)
{
    return 0;
}

int Srec_127(int v0, int v4) __asm__("FUN_080c12f8");

int Srec_127(int v0, int v4)
{
    int v8;
    if (((struct o1192_l *)v0)->f != v4) {
        v8 = 0;
        if (v4 != 0) {
            if ((v4 & -4) == 0) goto L80c1332;
        }
        return 0;
L80c1332:
        if ((v4 & 2) != 0) {
            v8 = (v8 | 2);
        }
        if ((v4 & 1) != 0) {
            v8 = (v8 | 1);
        }
        FUN_08104204(((struct o40_l *)((struct o248_l *)v0)->f)->f, v8);
        ((struct o1192_l *)v0)->f = v4;
        ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 1);
    }
    return 1;
}
