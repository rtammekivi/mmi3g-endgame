/* asmtree-cflags: -gcc=3.4 -O0 */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o52_l { char p[52]; int f; };
int FUN_080bf914();
struct o56_l { char p[56]; int f; };
struct o60_l { char p[60]; int f; };

void Srec_090(int v0) __asm__("FUN_080bf988");

void Srec_090(int v0)
{
    int v4;
    v4 = ((struct o40_l *)((struct o248_l *)v0)->f)->f;
    FUN_080bf914(v4, 0, ((struct o52_l *)v4)->f);
}

void Srec_091(int v0) __asm__("FUN_080bf9c4");

void Srec_091(int v0)
{
    int v4;
    int v8;
    v4 = ((struct o40_l *)((struct o248_l *)v0)->f)->f;
    v8 = ((struct o52_l *)v4)->f;
    FUN_080bf914(v4, v8, ((((struct o56_l *)v4)->f + v8) + ((struct o60_l *)v4)->f));
}
