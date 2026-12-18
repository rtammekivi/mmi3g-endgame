/* asmtree-cflags: -gcc=3.4 -O0 */
struct o244_l { char p[244]; int f; };
struct o580_l { char p[580]; int f; };
struct o584_l { char p[584]; int f; };
struct o588_l { char p[588]; int f; };
struct o592_l { char p[592]; int f; };
int FUN_080b8854();
int FUN_080b8a14();
int FUN_080cc0cc();
int FUN_0810b4dc();
int FUN_0810b858();
int FUN_0810c504();
int FUN_0810c528();

int Srec_035(int v0, int v4) __asm__("FUN_080b8890");

int Srec_035(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    v8 = 1;
    if (FUN_080b8854(v0) == 0) {
        v12 = ((struct o244_l *)v0)->f;
        v16 = (((struct o584_l *)v0)->f = FUN_080cc0cc(v12, v4));
        ((struct o580_l *)v0)->f = v4;
        ((struct o592_l *)v0)->f = FUN_0810b858(v12, v16);
        ((struct o588_l *)v0)->f = FUN_0810c504();
        v8 = FUN_080b8a14(v0);
        if (v8 != 0) {
            FUN_0810b4dc((v0 + 592));
            FUN_0810c528((v0 + 588));
            v8 = 2;
        }
    }
    return v8;
}
