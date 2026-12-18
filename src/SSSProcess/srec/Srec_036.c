/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_080b89c4();
int FUN_0810b4dc();
int FUN_0810c528();
struct o632_l { char p[632]; int f; };
int FUN_080b8854();
struct o592_l { char p[592]; int f; };
struct o652_l { char p[652]; int f; };
int FUN_0810b9bc();
struct o1144_l { char p[1144]; int f; };
struct o248_l { char p[248]; int f; };
struct o268_l { char p[268]; int f; };
struct o588_l { char p[588]; int f; };
struct o656_l { char p[656]; int f; };
struct o664_l { char p[664]; int f; };
int FUN_080b5230();
int FUN_080b8a60();
int FUN_080cb2a0();
int FUN_0810c554();

int Srec_036(int v0) __asm__("FUN_080b896c");

int Srec_036(int v0)
{
    int v4;
    v4 = FUN_080b89c4(v0);
    if (v4 == 0) {
        FUN_0810b4dc((v0 + 592));
        FUN_0810c528((v0 + 588));
    }
    return v4;
}

int Srec_037(int v0) __asm__("FUN_080b89c4");

int Srec_037(int v0)
{
    if (FUN_080b8854(v0) != 0) {
        ((struct o632_l *)v0)->f = (((struct o632_l *)v0)->f & -177);
        return 0;
    }
    return 1;
}

int Srec_038(int v0) __asm__("FUN_080b8a14");

int Srec_038(int v0)
{
    if (FUN_080b8854(v0) != 0) {
        ((struct o632_l *)v0)->f = (((struct o632_l *)v0)->f | 176);
        return 0;
    }
    return 1;
}

int Srec_039(int v0, int v4) __asm__("FUN_080b8a60");

int Srec_039(int v0, int v4)
{
    int v8;
    v8 = v0;
    FUN_0810b9bc(((struct o592_l *)v8)->f, v4, ((struct o652_l *)v8)->f);
    return 0;
}

int Srec_040(int v0, int v4) __asm__("FUN_080b8aa4");

int Srec_040(int v0, int v4)
{
    int v8;
    if (FUN_080b8854(v0) == 0) {
        v8 = -30;
    } else {
        if (((((struct o652_l *)v0)->f != 0) && (((struct o656_l *)v0)->f != 0)) && (((struct o664_l *)v0)->f != 0)) {
            if (*(int *)((struct o652_l *)v0)->f == *(int *)((struct o656_l *)v0)->f) goto L80b8b0c;
        }
        v8 = -31;
        goto L80b8ba6;
L80b8b0c:
        FUN_080cb2a0(((struct o248_l *)v0)->f, ((struct o664_l *)v0)->f, v4);
        FUN_080b5230(((struct o1144_l *)v0)->f, 1, 0);
        FUN_0810c554(((struct o588_l *)v0)->f, ((struct o248_l *)v0)->f, ((struct o656_l *)v0)->f, ((struct o664_l *)v0)->f, v0, FUN_080b8a60);
        FUN_080b5230(((struct o1144_l *)v0)->f, 1, 0);
        ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 8);
        v8 = 0;
    }
L80b8ba6:
    return v8;
}
