/* asmtree-cflags: -gcc=3.4 -O0 */
struct o244_l { char p[244]; int f; };
struct o580_l { char p[580]; int f; };
struct o584_l { char p[584]; int f; };
struct o592_l { char p[592]; int f; };
struct o632_l { char p[632]; int f; };
int FUN_080b8854();
int FUN_080cbb78();
int FUN_080cc048();
int FUN_080cc0cc();
int FUN_080cc0ee();
int FUN_0810b4dc();
int FUN_0810ba90();
int FUN_0810c528();

int Srec_041(int v0) __asm__("FUN_080b8bd4");

int Srec_041(int v0)
{
    int v4;
    int v8;
    if (FUN_080b8854(v0) == 0) {
        return 1;
    }
    ((struct o632_l *)v0)->f = (((struct o632_l *)v0)->f & -177);
    v4 = (((struct o584_l *)v0)->f = FUN_080cc0cc(((struct o244_l *)v0)->f, ((struct o580_l *)v0)->f));
    if (v4 == 0) {
        v4 = FUN_080cc048(((struct o244_l *)v0)->f, ((struct o580_l *)v0)->f);
        if (v4 == 0) {
            FUN_0810b4dc((v0 + 592));
            FUN_0810c528((v0 + 588));
            return 2;
        }
    }
    v8 = FUN_0810ba90(((struct o592_l *)v0)->f, v4);
    FUN_0810b4dc((v0 + 592));
    FUN_0810c528((v0 + 588));
    if (v8 != 0) {
        if (((struct o584_l *)v0)->f == 0) {
            FUN_080cbb78((int)&v4);
        }
        return 2;
    }
    FUN_080cc0ee(((struct o244_l *)v0)->f, v4);
    return 0;
}
