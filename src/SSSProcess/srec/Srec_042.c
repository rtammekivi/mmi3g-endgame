/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1188_l { char p[1188]; int f; };
struct o244_l { char p[244]; int f; };
struct o88_l { char p[88]; int f; };
struct o580_l { char p[580]; int f; };
struct o592_l { char p[592]; int f; };
int FUN_080cc120();
int FUN_0810b530();
int FUN_0810b954();
int FUN_0810b9ac();
struct o584_l { char p[584]; int f; };
int FUN_080b8854();
int FUN_080cbb78();
int FUN_080cc048();
int FUN_080cc0cc();
int FUN_080cc0ee();
int FUN_0810b4dc();
int FUN_0810bd30();
int FUN_0810c528();

int Srec_042(int v0) __asm__("FUN_080b8d28");

int Srec_042(int v0)
{
    if ((((struct o88_l *)((struct o244_l *)v0)->f)->f != 0) && (((struct o1188_l *)v0)->f == 0)) {
        return 1;
    }
    return 0;
}

int Srec_043(int v0) __asm__("FUN_080b8d6c");

int Srec_043(int v0)
{
    if ((((struct o592_l *)v0)->f != 0) && (((struct o580_l *)v0)->f < 0)) {
        return 1;
    }
    return 0;
}

int Srec_044(int v0) __asm__("FUN_080b8daa");

int Srec_044(int v0)
{
    if ((((struct o592_l *)v0)->f != 0) && (((struct o580_l *)v0)->f >= 0)) {
        return 1;
    }
    return 0;
}

int Srec_045(int v0) __asm__("FUN_080b8de8");

int Srec_045(int v0)
{
    int v4;
    v4 = FUN_080cc120(((struct o244_l *)v0)->f, ((struct o580_l *)v0)->f);
    if (v4 == 0) {
        v4 = FUN_0810b530(((struct o592_l *)v0)->f, 0);
    }
    if (v4 == 0) {
        v4 = FUN_0810b954(((struct o592_l *)v0)->f, 0);
    }
    if (v4 == 0) {
        FUN_0810b9ac(((struct o592_l *)v0)->f, 0);
    }
    if (v4 == 0) {
        v4 = 0;
    } else {
        if (v4 == 43536) {
            v4 = 1;
            goto L80b8e7c;
        }
        v4 = 2;
    }
L80b8e7c:
    return v4;
}

int Srec_046(int v0) __asm__("FUN_080b8ea4");

int Srec_046(int v0)
{
    int v4;
    int v8;
    if (FUN_080b8854(v0) == 0) {
        return 1;
    }
    if (((struct o88_l *)((struct o244_l *)v0)->f)->f == 0) {
        return 2;
    }
    v4 = FUN_080cc0cc(((struct o244_l *)v0)->f, ((struct o580_l *)v0)->f);
    if (v4 == 0) {
        v4 = FUN_080cc048(((struct o244_l *)v0)->f, ((struct o580_l *)v0)->f);
        if (v4 == 0) {
            FUN_0810b4dc((v0 + 592));
            FUN_0810c528((v0 + 588));
            return 3;
        }
    }
    v8 = FUN_0810bd30(((struct o592_l *)v0)->f, v4);
    if (v8 != 0) {
        if (((struct o584_l *)v0)->f == 0) {
            FUN_080cbb78((int)&v4);
        }
        if (v8 == 43536) {
            v8 = 3;
            goto L80b8f8e;
        }
        return 2;
    }
L80b8f8e:
    if (v8 == 0) {
        FUN_080cc0ee(((struct o244_l *)v0)->f, v4);
    }
    return v8;
}
