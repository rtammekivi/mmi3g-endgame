/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1128_l { char p[1128]; int f; };
struct o1132_l { char p[1132]; int f; };
struct o1136_l { char p[1136]; int f; };
struct o1140_l { char p[1140]; int f; };
int FUN_08049454();
struct o228_l { char p[228]; int f; };
struct o248_l { char p[248]; int f; };
struct o24_l { char p[24]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o72_l { char p[72]; int f; };
struct s28 { char b[28]; };
int FUN_080b68f4();
int FUN_080bb1f4();
int FUN_08100e08();
int FUN_081102a8();

void Srec_059(int v0) __asm__("FUN_080bb1f4");

void Srec_059(int v0)
{
    FUN_08049454(((struct o1132_l *)v0)->f);
    ((struct o1132_l *)v0)->f = 0;
    FUN_08049454(((struct o1136_l *)v0)->f);
    ((struct o1136_l *)v0)->f = 0;
    FUN_08049454(((struct o1140_l *)v0)->f);
    ((struct o1140_l *)v0)->f = 0;
    ((struct o1128_l *)v0)->f = 0;
}

void Srec_060(int v0) __asm__("FUN_080bb268");

void Srec_060(int v0)
{
    int v4;
    FUN_080b68f4(v0);
    FUN_081102a8((v0 + 528));
    v4 = ((struct o228_l *)((struct o44_l *)((struct o248_l *)v0)->f)->f)->f;
    FUN_08100e08(((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f, v4);
    ((struct o24_l *)(int)((struct s28 *)((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v4))->f = 0;
    FUN_080bb1f4(v0);
}
