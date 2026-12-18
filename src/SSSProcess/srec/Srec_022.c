/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1220_l { char p[1220]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_080c61a0();
int FUN_081026a8();
int FUN_081036d0();
struct o20_l { char p[20]; int f; };
struct o216_l { char p[216]; int f; };
struct o528_l { char p[528]; int f; };
struct o608_l { char p[608]; int f; };
struct o612_l { char p[612]; int f; };
struct o620_l { char p[620]; int f; };
struct o652_l { char p[652]; int f; };
struct o656_l { char p[656]; int f; };
struct o660_l { char p[660]; int f; };
int FUN_080b2742();
int FUN_080b688c();
int FUN_0810ee08();
int FUN_0810ef78();
int FUN_081101c8();
struct o16_l { char p[16]; int f; };
struct o628_l { char p[628]; int f; };
struct o64_l { char p[64]; int f; };
struct o708_l { char p[708]; int f; };
int FUN_080b2a00();
int FUN_080b3560();
int FUN_080b6b00();
struct o32_l { char p[32]; int f; };
struct o36_l { char p[36]; int f; };
struct o4_l { char p[4]; int f; };
struct o712_l { char p[712]; int f; };

void Srec_022(int v0) __asm__("FUN_080b688c");

void Srec_022(int v0)
{
    if (((struct o1220_l *)v0)->f != 0) {
        FUN_081036d0(((struct o40_l *)((struct o248_l *)v0)->f)->f);
        FUN_081026a8((((struct o40_l *)((struct o248_l *)v0)->f)->f + 4));
        FUN_080c61a0(((struct o248_l *)v0)->f);
    }
}

void Srec_023(int v0) __asm__("FUN_080b68f4");

void Srec_023(int v0)
{
    FUN_080b2742(((struct o216_l *)v0)->f);
    ((struct o20_l *)v0)->f = 0;
    ((struct o612_l *)v0)->f = 0;
    ((struct o608_l *)v0)->f = 0;
    if ((((struct o620_l *)v0)->f & 16) != 0) {
        ((struct o652_l *)v0)->f = FUN_0810ee08((v0 + 652));
    }
    if ((((struct o620_l *)v0)->f & 32) != 0) {
        ((struct o656_l *)v0)->f = FUN_0810ef78((v0 + 656));
    }
    if ((((struct o620_l *)v0)->f & 64) != 0) {
        ((struct o660_l *)v0)->f = FUN_0810ef78((v0 + 660));
    }
    if (((struct o528_l *)v0)->f != 0) {
        FUN_081101c8(((struct o528_l *)v0)->f);
    }
    FUN_080b688c(v0);
}

void Srec_024(int v0, int v4, int v8) __asm__("FUN_080b69f0");

void Srec_024(int v0, int v4, int v8)
{
    int v12;
    int v16;
    v12 = (v0 + 20);
    v16 = ((struct o216_l *)v0)->f;
    ((struct o16_l *)v12)->f = v8;
    if (v4 != 0) {
        ((struct o20_l *)v12)->f = v4;
    } else {
        FUN_080b2a00(0, v16);
        if (((struct o628_l *)v0)->f != 0) {
            FUN_080b6b00(v0, ((struct o64_l *)v12)->f, v16);
        }
    }
    if (((struct o708_l *)v0)->f != 0) {
        FUN_080b3560(((struct o708_l *)v0)->f, v4, v8);
    }
}

void Srec_025(int v0, int v4, int v8) __asm__("FUN_080b6a94");

void Srec_025(int v0, int v4, int v8)
{
    int v12;
    v12 = (v0 + 20);
    if (v4 == 0) return;
    if (((struct o4_l *)v12)->f == 0) return;
    ((struct o32_l *)v12)->f = v8;
    ((struct o36_l *)v12)->f = v4;
    if (((struct o712_l *)v0)->f != 0) {
        FUN_080b3560(((struct o712_l *)v0)->f, v4, v8);
    }
}
