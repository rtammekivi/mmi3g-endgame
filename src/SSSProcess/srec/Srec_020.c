/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1188_l { char p[1188]; int f; };
struct o1220_l { char p[1220]; int f; };
struct o16_l { char p[16]; int f; };
struct o184_l { char p[184]; int f; };
struct o196_l { char p[196]; int f; };
struct o216_l { char p[216]; int f; };
struct o220_l { char p[220]; int f; };
struct o228_l { char p[228]; int f; };
struct o236_l { char p[236]; int f; };
struct o244_l { char p[244]; int f; };
struct o248_l { char p[248]; int f; };
struct o24_l { char p[24]; int f; };
struct o268_l { char p[268]; int f; };
struct o32_l { char p[32]; int f; };
struct o40_l { char p[40]; int f; };
struct o4_l { char p[4]; int f; };
struct o52_l { char p[52]; int f; };
struct o568_l { char p[568]; int f; };
struct o612_l { char p[612]; int f; };
struct o616_l { char p[616]; int f; };
struct o64_l { char p[64]; int f; };
struct o692_l { char p[692]; int f; };
struct o824_b { char p[824]; char f; };
int FUN_0804868c();
int FUN_080b27d4();
int FUN_080b33a8();
int FUN_08103440();
int FUN_08103ccc();
int FUN_0810b438();
int FUN_0810c8a4();
int FUN_0810ce14();
int FUN_0810d060();
int FUN_0810d674();

int Srec_020(int v0, int v4, int v8, int v12, int v44, int v48, int v52, int v56, int v60) __asm__("FUN_080b5d18");

int Srec_020(int v0, int v4, int v8, int v12, int v44, int v48, int v52, int v56, int v60)
{
    int v16;
    int v20;
    int v24;
    v20 = (v0 + 20);
    ((struct o824_b *)v0)->f = 0;
    ((struct o4_l *)v20)->f = v4;
    FUN_0810ce14(((struct o64_l *)v20)->f);
    v24 = 0;
    ((struct o16_l *)v20)->f = 0;
    ((struct o32_l *)v20)->f = 0;
    ((struct o24_l *)v20)->f = v24;
    ((struct o40_l *)v20)->f = ((struct o4_l *)v20)->f != 0 ? v24 : 0;
    ((struct o52_l *)v20)->f = 0;
    ((struct o1188_l *)v0)->f = v56;
    FUN_0810b438(((struct o220_l *)v0)->f);
    FUN_0810c8a4(((struct o228_l *)v0)->f);
    FUN_0810d674(((struct o236_l *)v0)->f);
    ((struct o24_l *)((struct o244_l *)v0)->f)->f = ((struct o32_l *)((struct o248_l *)v0)->f)->f;
    if (v48 == 0) {
        FUN_08103ccc(((struct o40_l *)((struct o248_l *)v0)->f)->f, 0);
        FUN_08103440(((struct o40_l *)((struct o248_l *)v0)->f)->f, 0);
        ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 2);
    }
    if (v52 == 0) {
        FUN_08103ccc(((struct o40_l *)((struct o248_l *)v0)->f)->f, 1);
        FUN_08103440(((struct o40_l *)((struct o248_l *)v0)->f)->f, 1);
        ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 4);
    }
    FUN_080b27d4(((struct o216_l *)v0)->f);
    ((struct o616_l *)v0)->f = 0;
    ((struct o692_l *)v0)->f = 0;
    ((struct o568_l *)v0)->f = 0;
    FUN_0804868c(((struct o184_l *)v0)->f);
    FUN_0810d060(((struct o196_l *)v0)->f);
    ((struct o612_l *)v0)->f = 0;
    ((struct o1220_l *)v0)->f = v60;
    v16 = FUN_080b33a8(v0, v8, (v0 + 708));
    if (v16 == 0) {
        v16 = FUN_080b33a8(v0, v12, (v0 + 712));
    }
    if (v16 == 0) {
        v16 = FUN_080b33a8(v0, v44, (v0 + 716));
    }
    return v16;
}
